/* LVGL configuration shared by the simulator and the firmware. Anything not set here uses LVGL's default. */
#ifndef LV_CONF_H
#define LV_CONF_H

#define LV_COLOR_FORMAT_DEFAULT LV_COLOR_FORMAT_L8   /* 8-bit grey, reduced to the panel levels in the flush */
#define LV_USE_STDLIB_MALLOC  LV_STDLIB_CLIB
#define LV_USE_STDLIB_STRING  LV_STDLIB_CLIB
#define LV_USE_STDLIB_SPRINTF LV_STDLIB_CLIB
#define LV_DEF_REFR_PERIOD 30
#define LV_USE_OS LV_OS_NONE

#define LV_USE_DRAW_SW 1
#define LV_DRAW_SW_SUPPORT_RGB565 0
#define LV_DRAW_SW_SUPPORT_RGB565_SWAPPED 0
#define LV_DRAW_SW_SUPPORT_RGB565A8 0
#define LV_DRAW_SW_SUPPORT_RGB888 0
#define LV_DRAW_SW_SUPPORT_XRGB8888 0
#define LV_DRAW_SW_SUPPORT_ARGB8888 0
#define LV_DRAW_SW_SUPPORT_ARGB8888_PREMULTIPLIED 0
#define LV_DRAW_SW_SUPPORT_L8 1
#define LV_DRAW_SW_SUPPORT_AL88 1
#define LV_DRAW_SW_SUPPORT_A8 1
#define LV_DRAW_SW_SUPPORT_I1 0

/* The UI styles everything itself; no stock theme. */
#define LV_USE_THEME_DEFAULT 0
#define LV_USE_THEME_SIMPLE 0
#define LV_USE_THEME_MONO 0

/* Fonts: Atkinson Hyperlegible, regular and bold, for 2x and 1x panels. */
#define LV_FONT_MONTSERRAT_14 0
#define LV_FONT_CUSTOM_DECLARE LV_FONT_DECLARE(px_font_text_1x) LV_FONT_DECLARE(px_font_text_2x) \
                               LV_FONT_DECLARE(px_font_bold_1x) LV_FONT_DECLARE(px_font_bold_2x) \
                               LV_FONT_DECLARE(px_font_cjk_1x) LV_FONT_DECLARE(px_font_cjk_1x_more) \
                               LV_FONT_DECLARE(px_font_cjk_2x) LV_FONT_DECLARE(px_font_cjk_view) \
                               LV_FONT_DECLARE(px_viewer_regular) LV_FONT_DECLARE(px_viewer_bold)

/* Chinese fonts (ui/fonts/px_font_cjk_*.c), which the fonts above fall back to. They are
 * large, so a board carries only the sizes its panel uses; the simulator has them all. */
/* A handheld with a 2x panel never shows the viewer's screens. */
#if defined(PX_BOARD_STICKY) || defined(PX_BOARD_M5PAPER) || defined(PX_BOARD_PAPERMONO)
#define PX_HANDHELD_ONLY 1
#endif
#if defined(PX_HANDHELD_ONLY)
#define PX_VIEWER_REGULAR 0       /* the viewer's large fonts (ui/fonts/px_viewer_*.c) */
#define PX_VIEWER_BOLD 0
#define PX_FONT_CJK_1X 0
#define PX_FONT_CJK_1X_MORE 0
#define PX_FONT_CJK_VIEW 0
#elif defined(PX_BOARD_E1001)
#define PX_FONT_CJK_2X 0
#endif
#ifndef PX_FONT_CJK_1X
#define PX_FONT_CJK_1X 1
#endif
#ifndef PX_FONT_CJK_2X
#define PX_FONT_CJK_2X 1
#endif
#ifndef PX_FONT_CJK_VIEW
#define PX_FONT_CJK_VIEW 1
#endif
#define LV_FONT_DEFAULT &px_font_text_2x

#define LV_USE_IMGFONT 1          /* emoji inside text */

#ifndef PX_HANDHELD_ONLY
#define LV_USE_QRCODE 1           /* bundled encoder for viewer Wi-Fi set-up */
#endif

#define LV_USE_LOG 0
#define LV_USE_ASSERT_NULL 1
#define LV_USE_ASSERT_MALLOC 1

#define LV_BUILD_EXAMPLES 0
#define LV_BUILD_DEMOS 0

#endif
