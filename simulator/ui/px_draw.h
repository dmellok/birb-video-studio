/* System 7 drawing primitives. Everything is hard-edged: rectangles and bitmaps only, no anti-aliasing. */
#pragma once
#include "lvgl.h"

extern int px_s;                       /* panel pixels per System 7 pixel */
#define U(n) ((n) * px_s)

#define PX_BLACK lv_color_make(0x00, 0x00, 0x00)
#define PX_DARK  lv_color_make(0x55, 0x55, 0x55)
#define PX_LIGHT lv_color_make(0xAA, 0xAA, 0xAA)
#define PX_WHITE lv_color_make(0xFF, 0xFF, 0xFF)

typedef enum {
    PX_IC_UP, PX_IC_DOWN, PX_IC_SHIFT, PX_IC_BACKSPACE,                  /* scroll arrows, keyboard keys */
    PX_IC_PLAYBACK, PX_IC_REST, PX_IC_NOTE1, PX_IC_NOTE2, PX_IC_NOTE4,   /* the tune composer: play, a rest, a note of 1, 2 or 4 steps */
    PX_IC_EXPAND,                                                        /* the drawing pad: open the whole-screen one */
    PX_IC_COUNT
} px_icon_t;

typedef enum { PX_PAT_DESKTOP, PX_PAT_TRACK, PX_PAT_LIGHT, PX_PAT_COUNT } px_pattern_t;

extern int px_greys;                   /* grey levels the panel shows: 2 or 4 */
#define PX_SHADOW (px_greys >= 4 ? PX_DARK : PX_BLACK)

const lv_font_t *px_font_reading(bool bold);            /* the viewer's large font; the text font on a handheld */
const lv_font_t *px_font(void);                       /* the text font for the current scale and weight */
const lv_font_t *px_font_strong(void);
const lv_font_t *px_heading(bool large);
void px_font_set_bold(bool bold);

/* x1..x2, y1..y2 inclusive, in panel pixels */
bool px_direct(lv_layer_t *l, const lv_area_t *a, lv_area_t *out);   /* may this part of the screen be written straight into the picture? */
uint8_t *px_direct_row(lv_layer_t *l, int x, int y);
void px_fill(lv_layer_t *l, int x1, int y1, int x2, int y2, lv_color_t c);
/* rounded rectangle with stepped corners; r is in System 7 pixels (0..5) */
void px_rrect(lv_layer_t *l, const lv_area_t *a, int r, lv_color_t c);
/* 1-pixel outline of colour `line` around a `fill` interior */
void px_frame(lv_layer_t *l, const lv_area_t *a, int r, lv_color_t line, lv_color_t fill);
/* a 2-pixel outline around `fill`, with a 2-pixel shadow down the right and bottom, all inside `a` */
void px_card(lv_layer_t *l, const lv_area_t *a, int r, lv_color_t line, lv_color_t fill);
/* the light background shade: flat grey where the panel has it, a dot pattern where it does not */
void px_tray_shade(lv_layer_t *l, const lv_area_t *a);
void px_shade(lv_layer_t *l, const lv_area_t *a);
void px_pattern(lv_layer_t *l, const lv_area_t *a, px_pattern_t p);

void px_icon_size(px_icon_t id, int mul, int *w, int *h);          /* size in panel pixels */
void px_icon_draw(lv_layer_t *l, px_icon_t id, int mul, int x, int y, lv_color_t c);
void px_bits_draw(lv_layer_t *l, const char *const *rows, int cell, int x, int y, lv_color_t c);

void px_wordmark(lv_layer_t *l, const lv_area_t *a);
void px_roofs(lv_layer_t *l, const lv_area_t *a);
void px_sky(lv_layer_t *l, const lv_area_t *a);
void px_speech(lv_layer_t *l, const lv_area_t *a, bool own);
