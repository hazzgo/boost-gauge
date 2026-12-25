/*******************************************************************************
 * Size: 25 px
 * Bpp: 1
 * Opts: --bpp 1 --size 25 --no-compress --stride 1 --align 1 --font JetBrainsMono-Regular.ttf --symbols 123456789-0. --format lvgl -o lv_font_jetbrains_25.c
 ******************************************************************************/

#ifdef __has_include
    #if __has_include("lvgl.h")
        #ifndef LV_LVGL_H_INCLUDE_SIMPLE
            #define LV_LVGL_H_INCLUDE_SIMPLE
        #endif
    #endif
#endif

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif



#ifndef LV_FONT_JETBRAINS_25
#define LV_FONT_JETBRAINS_25 1
#endif

#if LV_FONT_JETBRAINS_25

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+002D "-" */
    0xff, 0xff,

    /* U+002E "." */
    0x6f, 0xf6,

    /* U+0030 "0" */
    0x1f, 0xf, 0xf9, 0xc7, 0x60, 0x3c, 0x7, 0x80,
    0xf0, 0x1e, 0x73, 0xce, 0x79, 0xcf, 0x1, 0xe0,
    0x3c, 0x7, 0x80, 0xf0, 0x1b, 0x8e, 0x7f, 0xc3,
    0xe0,

    /* U+0031 "1" */
    0x1e, 0x7, 0xc1, 0xd8, 0x73, 0x8, 0x60, 0xc,
    0x1, 0x80, 0x30, 0x6, 0x0, 0xc0, 0x18, 0x3,
    0x0, 0x60, 0xc, 0x1, 0x80, 0x30, 0xff, 0xff,
    0xfc,

    /* U+0032 "2" */
    0x1f, 0xf, 0xf9, 0xc3, 0x60, 0x3c, 0x6, 0x0,
    0xc0, 0x18, 0x6, 0x1, 0xc0, 0x30, 0xc, 0x7,
    0x1, 0xc0, 0x70, 0x1c, 0x7, 0x0, 0xff, 0xff,
    0xfc,

    /* U+0033 "3" */
    0x7f, 0xef, 0xfc, 0x3, 0x81, 0xc0, 0x70, 0x1c,
    0x7, 0xc0, 0xfe, 0x0, 0xc0, 0xc, 0x1, 0x80,
    0x30, 0x7, 0x80, 0xf0, 0x1b, 0x6, 0x7f, 0xc3,
    0xe0,

    /* U+0034 "4" */
    0x1, 0x80, 0xc0, 0x70, 0x18, 0xc, 0x7, 0x1,
    0x80, 0xc0, 0x70, 0xd8, 0x3c, 0xf, 0x3, 0xff,
    0xff, 0xf0, 0xc, 0x3, 0x0, 0xc0, 0x30,

    /* U+0035 "5" */
    0xff, 0xbf, 0xec, 0x3, 0x0, 0xc0, 0x30, 0xd,
    0xf3, 0xfe, 0xe1, 0xf0, 0x30, 0xc, 0x3, 0x0,
    0xc0, 0x3c, 0xf, 0x86, 0x7f, 0x8f, 0x80,

    /* U+0036 "6" */
    0x3, 0x0, 0xc0, 0x38, 0x6, 0x1, 0x80, 0x70,
    0xf, 0xc3, 0xfe, 0x71, 0xdc, 0x1f, 0x1, 0xe0,
    0x3c, 0x7, 0x80, 0xf8, 0x3b, 0x8e, 0x3f, 0x83,
    0xe0,

    /* U+0037 "7" */
    0xff, 0xff, 0xff, 0xc0, 0x6c, 0x6, 0xc0, 0xe0,
    0xc, 0x1, 0xc0, 0x18, 0x3, 0x80, 0x30, 0x3,
    0x0, 0x70, 0x6, 0x0, 0xe0, 0xc, 0x1, 0xc0,
    0x1c, 0x1, 0x80,

    /* U+0038 "8" */
    0x1f, 0xf, 0xfb, 0x83, 0xe0, 0x3c, 0x7, 0x80,
    0xd8, 0x31, 0x8c, 0x1f, 0x7, 0xf1, 0xc7, 0x70,
    0x7c, 0x7, 0x80, 0xf0, 0x1f, 0x7, 0x7f, 0xc3,
    0xe0,

    /* U+0039 "9" */
    0x1f, 0x7, 0xf1, 0xc7, 0x70, 0x7c, 0x7, 0x80,
    0xf0, 0x1f, 0x7, 0x71, 0xef, 0xf8, 0xff, 0x0,
    0xc0, 0x38, 0xe, 0x1, 0x80, 0x70, 0xc, 0x3,
    0x0
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 240, .box_w = 8, .box_h = 2, .ofs_x = 3, .ofs_y = 7},
    {.bitmap_index = 2, .adv_w = 240, .box_w = 4, .box_h = 4, .ofs_x = 5, .ofs_y = 0},
    {.bitmap_index = 4, .adv_w = 240, .box_w = 11, .box_h = 18, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 29, .adv_w = 240, .box_w = 11, .box_h = 18, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 54, .adv_w = 240, .box_w = 11, .box_h = 18, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 79, .adv_w = 240, .box_w = 11, .box_h = 18, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 104, .adv_w = 240, .box_w = 10, .box_h = 18, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 127, .adv_w = 240, .box_w = 10, .box_h = 18, .ofs_x = 3, .ofs_y = 0},
    {.bitmap_index = 150, .adv_w = 240, .box_w = 11, .box_h = 18, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 175, .adv_w = 240, .box_w = 12, .box_h = 18, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 202, .adv_w = 240, .box_w = 11, .box_h = 18, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 227, .adv_w = 240, .box_w = 11, .box_h = 18, .ofs_x = 2, .ofs_y = 0}
};

/*---------------------
 *  CHARACTER MAPPING
 *--------------------*/

static const uint8_t glyph_id_ofs_list_0[] = {
    0, 1, 0, 2, 3, 4, 5, 6,
    7, 8, 9, 10, 11
};

/*Collect the unicode lists and glyph_id offsets*/
static const lv_font_fmt_txt_cmap_t cmaps[] =
{
    {
        .range_start = 45, .range_length = 13, .glyph_id_start = 1,
        .unicode_list = NULL, .glyph_id_ofs_list = glyph_id_ofs_list_0, .list_length = 13, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_FULL
    }
};



/*--------------------
 *  ALL CUSTOM DATA
 *--------------------*/

#if LVGL_VERSION_MAJOR == 8
/*Store all the custom data of the font*/
static  lv_font_fmt_txt_glyph_cache_t cache;
#endif

#if LVGL_VERSION_MAJOR >= 8
static const lv_font_fmt_txt_dsc_t font_dsc = {
#else
static lv_font_fmt_txt_dsc_t font_dsc = {
#endif
    .glyph_bitmap = glyph_bitmap,
    .glyph_dsc = glyph_dsc,
    .cmaps = cmaps,
    .kern_dsc = NULL,
    .kern_scale = 0,
    .cmap_num = 1,
    .bpp = 1,
    .kern_classes = 0,
    .bitmap_format = 0,
#if LVGL_VERSION_MAJOR == 8
    .cache = &cache
#endif

};



/*-----------------
 *  PUBLIC FONT
 *----------------*/

/*Initialize a public general font descriptor*/
#if LVGL_VERSION_MAJOR >= 8
const lv_font_t lv_font_jetbrains_25 = {
#else
lv_font_t lv_font_jetbrains_25 = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 18,          /*The maximum line height required by the font*/
    .base_line = 0,             /*Baseline measured from the bottom of the line*/
#if !(LVGL_VERSION_MAJOR == 6 && LVGL_VERSION_MINOR == 0)
    .subpx = LV_FONT_SUBPX_NONE,
#endif
#if LV_VERSION_CHECK(7, 4, 0) || LVGL_VERSION_MAJOR >= 8
    .underline_position = -4,
    .underline_thickness = 1,
#endif
    .dsc = &font_dsc,          /*The custom font data. Will be accessed by `get_glyph_bitmap/dsc` */
#if LV_VERSION_CHECK(8, 2, 0) || LVGL_VERSION_MAJOR >= 9
    .fallback = NULL,
#endif
    .user_data = NULL,
};



#endif /*#if LV_FONT_JETBRAINS_25*/
