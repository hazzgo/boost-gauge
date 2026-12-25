#include <Arduino.h>
#include <TFT_eSPI.h>
#include <lvgl.h>
#include <math.h>
#include <stdio.h>

// set 1 to fake the gauge, handy for testing without a sensor
#define BOOST_DEMO_MODE 0

// sensor voltage at 0 psi
#define BOOST_ZERO_OFFSET 1.0f

// final psi trim, if the gauge needs a small adjustment
#define BOOST_OFFSET 0.0f

// roughly 14.5 psi per volt for this type of sensor
#define BOOST_PSI_PER_VOLT 14.5f

// smoothing amount for sensor readings
#define BOOST_FILTER_ALPHA 0.08f

// gauge limits
#define BOOST_MIN_PSI -5.0f
#define BOOST_MAX_PSI 16.0f

// how often to check the sensor
#define BOOST_UPDATE_PERIOD_MS 40

// average this many readings together
#define BOOST_FILTER_SAMPLES 8

// peak value settings
#define BOOST_PEAK_THRESHOLD_PSI 6.0f
#define BOOST_PEAK_HOLD_MS 6000

// sensor can go up to 5v, but this board maxes out around 3.3v
// the 1k/2.2k divider brings the voltage down
#define BOOST_DIVIDER_SCALE (2.2f / (1.0f + 2.2f))

// gpio2, also marked a0/d0
#define BOOST_ADC_PIN 2

#define ADC_RES_MAX 4095.0f
#define ADC_VREF 3.3f

static float boost_psi = 0.0f;
static float display_psi = 0.0f;

LV_FONT_DECLARE(lv_font_jetbrains_25);
LV_FONT_DECLARE(lv_font_jetbrains_18);
LV_FONT_DECLARE(lv_font_jetbrains_14);

// reads the sensor and turns it into psi
#if !BOOST_DEMO_MODE
static void boost_sensor_update(void) {
    uint32_t raw_sum = 0;
    for (int i = 0; i < BOOST_FILTER_SAMPLES; i++) {
        raw_sum += analogRead(BOOST_ADC_PIN);
    }

    float raw_avg = (float)raw_sum / BOOST_FILTER_SAMPLES;
    float voltage_boost = (raw_avg / ADC_RES_MAX) * ADC_VREF;
    float sensor_voltage = voltage_boost / BOOST_DIVIDER_SCALE;

    float kpa = 40.0f + (sensor_voltage - 0.65f) * 61.97f;
    float boost_kpa = kpa - 101.3f;

    float pressure_psi = boost_kpa * 0.145f;
    pressure_psi += BOOST_OFFSET;
    boost_psi = pressure_psi;
}

#else
// fake sensor sweep for demo mode
static float demo_step = 0.2f;

static void boost_demo_update(void) {
    boost_psi += demo_step;

    if (boost_psi >= BOOST_MAX_PSI) {
        boost_psi = BOOST_MAX_PSI;
        demo_step = -demo_step;
    } else if (boost_psi <= BOOST_MIN_PSI) {
        boost_psi = BOOST_MIN_PSI;
        demo_step = -demo_step;
    }
}
#endif

// screen drawing stuff
static TFT_eSPI tft = TFT_eSPI();

static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf1[TFT_WIDTH * TFT_HEIGHT];

// sends lvgl drawing updates to the screen
static void disp_flush_cb(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p) {
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);

    tft.startWrite();
    tft.setAddrWindow(area->x1, area->y1, w, h);
    tft.pushColors((uint16_t *)color_p, w * h, true);
    tft.endWrite();

    lv_disp_flush_ready(disp);
}

static lv_obj_t *boost_screen = nullptr;
static lv_obj_t *boost_arc = nullptr;
static lv_obj_t *boost_value_lbl = nullptr;
static lv_obj_t *boost_unit_lbl = nullptr;
static lv_obj_t *boost_peak_lbl = nullptr;
static lv_obj_t *boost_max_lbl = nullptr;
static lv_obj_t *zero_tick = nullptr;

#define BOOST_BAND_VACUUM_MAX 0.0f
#define BOOST_BAND_HIGH_PSI 15.0f

// builds all the gauge labels and shapes
static void boost_screen_create(void) {
    boost_screen = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(boost_screen, lv_color_black(), 0);
    lv_obj_clear_flag(boost_screen, LV_OBJ_FLAG_SCROLLABLE);

    boost_arc = lv_arc_create(boost_screen);
    lv_obj_set_size(boost_arc, 220, 220);
    lv_obj_center(boost_arc);
    lv_arc_set_bg_angles(boost_arc, 135, 45);
    lv_arc_set_range(boost_arc, (int16_t)(BOOST_MIN_PSI * 10), (int16_t)(BOOST_MAX_PSI * 10));
    lv_arc_set_value(boost_arc, 0);

    lv_obj_set_style_arc_width(boost_arc, 40, LV_PART_MAIN);
    lv_obj_set_style_arc_color(boost_arc, lv_color_hex(0x333333), LV_PART_MAIN);
    lv_obj_set_style_arc_rounded(boost_arc, false, LV_PART_MAIN);

    lv_obj_set_style_arc_width(boost_arc, 40, LV_PART_INDICATOR);
    lv_obj_set_style_arc_color(boost_arc, lv_palette_main(LV_PALETTE_GREEN), LV_PART_INDICATOR);
    lv_obj_set_style_arc_rounded(boost_arc, false, LV_PART_INDICATOR);

    lv_obj_set_style_bg_opa(boost_arc, LV_OPA_TRANSP, LV_PART_KNOB);
    lv_obj_clear_flag(boost_arc, LV_OBJ_FLAG_CLICKABLE);

    // the small zero mark
    zero_tick = lv_obj_create(boost_screen);
    lv_obj_remove_style_all(zero_tick);
    lv_obj_set_size(zero_tick, 40, 4);

    lv_obj_set_style_bg_color(zero_tick, lv_color_white(), 0);
    lv_obj_set_style_bg_opa(zero_tick, LV_OPA_COVER, 0);

    float radius = 52.0f;
    float angle_rad = 199.28f * M_PI / 180.0f;

    int16_t x_offset = (int16_t)(radius * cosf(angle_rad));
    int16_t y_offset = (int16_t)(radius * sinf(angle_rad));

    lv_obj_align(zero_tick, LV_ALIGN_CENTER, x_offset, y_offset);
    lv_obj_set_style_transform_angle(zero_tick, 1993, 0);

    boost_value_lbl = lv_label_create(boost_screen);
    lv_obj_set_style_text_font(boost_value_lbl, &lv_font_jetbrains_25, LV_PART_MAIN);
    lv_obj_set_style_text_color(boost_value_lbl, lv_color_white(), LV_PART_MAIN);
    lv_label_set_text(boost_value_lbl, "0.0");
    lv_obj_align(boost_value_lbl, LV_ALIGN_CENTER, 0, -8);

    boost_unit_lbl = lv_label_create(boost_screen);
    lv_obj_set_style_text_font(boost_unit_lbl, &lv_font_jetbrains_14, LV_PART_MAIN);
    lv_obj_set_style_text_color(boost_unit_lbl, lv_palette_main(LV_PALETTE_GREY), LV_PART_MAIN);
    lv_label_set_text(boost_unit_lbl, "PSI");
    lv_obj_align_to(boost_unit_lbl, boost_value_lbl, LV_ALIGN_OUT_BOTTOM_MID, 0, 8);

    boost_peak_lbl = lv_label_create(boost_screen);
    lv_obj_set_style_text_font(boost_peak_lbl, &lv_font_jetbrains_18, LV_PART_MAIN);
    lv_obj_set_style_text_color(boost_peak_lbl, lv_color_white(), LV_PART_MAIN);
    lv_label_set_text(boost_peak_lbl, "");
    lv_obj_align_to(boost_peak_lbl, boost_unit_lbl, LV_ALIGN_OUT_BOTTOM_MID, 0, 40);

    boost_max_lbl = lv_label_create(boost_screen);
    lv_obj_set_style_text_font(boost_max_lbl, &lv_font_jetbrains_14, LV_PART_MAIN);
    lv_obj_set_style_text_color(boost_max_lbl, lv_palette_main(LV_PALETTE_GREY), LV_PART_MAIN);
    lv_label_set_text(boost_max_lbl, "MAX");
    lv_obj_align_to(boost_max_lbl, boost_peak_lbl, LV_ALIGN_OUT_BOTTOM_MID, 0, 8);
}

// blends blue to pink as boost goes up
static lv_color_t boost_gradient_color(float psi) {
    lv_color_t c_low = lv_palette_main(LV_PALETTE_BLUE);
    lv_color_t c_high = lv_palette_main(LV_PALETTE_PINK);

    if (psi <= BOOST_MIN_PSI) return c_low;
    if (psi >= BOOST_MAX_PSI) return c_high;

    float t = (psi - BOOST_MIN_PSI) / (BOOST_MAX_PSI - BOOST_MIN_PSI);
    uint8_t mix = (uint8_t)((1.0f - t) * 255.0f);

    return lv_color_mix(c_low, c_high, mix);
}

static float boost_peak_psi = 0.0f;
static uint32_t boost_peak_hold_until = 0;

// keeps the highest boost value on screen briefly
static void boost_peak_update(void) {
    uint32_t now = millis();

    if (now >= boost_peak_hold_until) {
        boost_peak_psi = 0.0f;
        lv_label_set_text(boost_peak_lbl, "");
        lv_obj_align_to(boost_peak_lbl, boost_unit_lbl, LV_ALIGN_OUT_BOTTOM_MID, 0, 35);
    }

    if (boost_psi > BOOST_PEAK_THRESHOLD_PSI && boost_psi > boost_peak_psi) {
        boost_peak_psi = boost_psi;
        boost_peak_hold_until = now + BOOST_PEAK_HOLD_MS;

        char peak_buf[16];
        snprintf(peak_buf, sizeof(peak_buf), "%.1f", boost_peak_psi);
        lv_label_set_text(boost_peak_lbl, peak_buf);
        lv_obj_align_to(boost_peak_lbl, boost_unit_lbl, LV_ALIGN_OUT_BOTTOM_MID, 0, 35);
    }
}

// moves the needle and text to the new reading
static void boost_gauge_refresh(void) {
    lv_arc_set_value(boost_arc, (int16_t)(boost_psi * 10));

    display_psi += (boost_psi - display_psi) * 0.2f;

    lv_arc_set_value(boost_arc, (int16_t)(display_psi * 10));

    char buf[8];
    snprintf(buf, sizeof(buf), "%.1f", boost_psi);
    lv_label_set_text(boost_value_lbl, buf);

    lv_obj_set_style_arc_color(boost_arc,
        boost_gradient_color(display_psi),
        LV_PART_INDICATOR);

    boost_peak_update();
}

// runs the sensor/demo update and refreshes the gauge
static void boost_timer_cb(lv_timer_t *timer) {
    LV_UNUSED(timer);
#if BOOST_DEMO_MODE
    boost_demo_update();
#else
    boost_sensor_update();
#endif
    boost_gauge_refresh();
}

static lv_obj_t *boot_overlay = nullptr;

// changes the opening ring size
static void boot_reveal_anim_cb(void *var, int32_t v) {
    lv_obj_set_style_arc_width((lv_obj_t *)var, (lv_coord_t)v, LV_PART_MAIN);
}

// removes the white opening overlay when its done
static void boot_reveal_anim_ready_cb(lv_anim_t *a) {
    LV_UNUSED(a);

    if (boot_overlay) {
        lv_obj_del(boot_overlay);
        boot_overlay = nullptr;
    }
}

// makes the white ring open up over the gauge
static void boot_reveal_start(void) {
    lv_coord_t outer_radius = (TFT_WIDTH < TFT_HEIGHT ? TFT_WIDTH : TFT_HEIGHT) / 2;
    lv_coord_t diameter = outer_radius * 2;

    boot_overlay = lv_arc_create(boost_screen);
    lv_obj_remove_style_all(boot_overlay);
    lv_obj_set_size(boot_overlay, diameter, diameter);
    lv_obj_center(boot_overlay);
    lv_obj_clear_flag(boot_overlay, LV_OBJ_FLAG_CLICKABLE);

    lv_arc_set_bg_angles(boot_overlay, 0, 360);
    lv_arc_set_range(boot_overlay, 0, 100);
    lv_arc_set_value(boot_overlay, 0);

    lv_obj_set_style_arc_color(boot_overlay, lv_color_white(), LV_PART_MAIN);
    lv_obj_set_style_arc_rounded(boot_overlay, false, LV_PART_MAIN);
    lv_obj_set_style_arc_width(boot_overlay, outer_radius, LV_PART_MAIN);

    static lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, boot_overlay);
    lv_anim_set_exec_cb(&a, boot_reveal_anim_cb);
    lv_anim_set_values(&a, outer_radius, 0);
    lv_anim_set_time(&a, 1400);
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
    lv_anim_set_ready_cb(&a, boot_reveal_anim_ready_cb);
    lv_anim_start(&a);
}

// starts up the hardware and gauge
void setup() {
    delay(1500);

    analogSetPinAttenuation(BOOST_ADC_PIN, ADC_11db);
    analogReadResolution(12);

    tft.begin();
    tft.setRotation(0);

    lv_init();

    lv_disp_draw_buf_init(&draw_buf, buf1, NULL, TFT_WIDTH * TFT_HEIGHT);

    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = TFT_WIDTH;
    disp_drv.ver_res = TFT_HEIGHT;
    disp_drv.flush_cb = disp_flush_cb;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);

    boost_screen_create();
    boost_gauge_refresh();
    lv_scr_load(boost_screen);

    boot_reveal_start();

    lv_timer_create(boost_timer_cb, BOOST_UPDATE_PERIOD_MS, NULL);
}

// keeps lvgl running
void loop() {
    lv_timer_handler();
    delay(1);
}