/*
 * birb.chat card body: the drawing, text and pixel layer carried by one message.
 * Wire format: PROTOCOL.md section 1. Portable C, no platform dependencies.
 */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "studio.h"
#include "field.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PX_CARD_W        240   /* logical card width */
#define PX_CARD_H        120   /* logical card height */
#define PX_GRID_W        48    /* pixel layer columns */
#define PX_GRID_H        24    /* pixel layer rows */
#define PX_GRID_CELLS    (PX_GRID_W * PX_GRID_H)
#define PX_CELL          5     /* logical pixels per pixel-layer cell */
/* Fixed illustrations, never remote commands. Only direct chats show these extras. */
enum { PX_HELLO_NONE, PX_HELLO_KNOCK, PX_HELLO_VISIT, PX_HELLO_CRUMB, PX_HELLO_PLANE,
       PX_HELLO_SNOW, PX_HELLO_DUCK, PX_HELLO_COUNT };
const char *px_hello_text(unsigned kind);

#define PX_TEXT_MAX      160   /* UTF-8 bytes */
#define PX_SEG_MAX       255   /* stroke segments per card */
#define PX_SEG_DELTAS    128   /* deltas per segment written by the encoder */
#define PX_POINTS_MAX    4096  /* points held by one in-memory card */
/* A page: a drawing the size of the whole screen, sent as a card. Its points are kept on a grid of
 * 2 logical pixels, so they still fit a byte each way. */
#define PX_PAGE_W        240   /* logical page width */
#define PX_PAGE_H        320   /* logical page height: the screen under its top bar, less the row of pens and the row of buttons */
#define PX_PAGE_STEP     2     /* logical pixels per unit of a page's points */
/* A tune: up to 32 notes, one byte each. Bits 4 to 0 are the pitch: 0 a rest, 1 to 31 semitones
 * counted from A4 (1 = A4, 4 = C5). Bits 7 to 5 choose the length in steps. */
#define PX_TUNE_MAX      32
#define PX_NOTE(pitch, len_code) ((uint8_t)(((len_code) & 7) << 5 | ((pitch) & 31)))
#define PX_NOTE_PITCH(n) ((n) & 31)
#define PX_NOTE_STEPS(n) (px_note_steps[(n) >> 5])
extern const uint8_t px_note_steps[8];    /* 1, 2, 3, 4, 6, 8, 12, 16 */
#define PX_TEMPO_MIN     12    /* a step, in units of 5 ms: 60 ms */
#define PX_TEMPO_MAX     80    /* 400 ms */

/* Shades as sent on the wire. */
enum { PX_SHADE_ERASE = 0, PX_SHADE_LIGHT = 1, PX_SHADE_DARK = 2, PX_SHADE_BLACK = 3 };

typedef struct { uint8_t x, y; } px_point_t;

/* One stroke segment: `count` points starting at card->points[first]. */
typedef struct {
    uint8_t  shade;   /* 0..3 */
    uint8_t  width;   /* pen width, 1 = fine, 3 = bold */
    uint16_t first;
    uint16_t count;   /* >= 1; 1 is a dot */
} px_seg_t;

typedef struct {
    px_seg_t   segs[PX_SEG_MAX];
    uint16_t   seg_count;
    union {
        px_point_t points[PX_POINTS_MAX];
        uint8_t field[FIELD_MAX]; /* no stroke layer on a field card */
    };
    uint16_t field_len;
    uint16_t   point_count;
    char       text[PX_TEXT_MAX + 1];   /* NUL terminated */
    uint8_t    text_len;
    bool       has_pix;
    uint8_t    pix[PX_GRID_CELLS];      /* shade per cell, row order */
    bool       page;                    /* a full-screen drawing: points are in page units */
    uint8_t    tune[PX_TUNE_MAX];       /* notes, see PX_NOTE */
    uint8_t    tune_len;
    uint8_t    tune_tempo;              /* length of a step, in units of 5 ms */
    px_song_t  song;                    /* bpm 0 means an ordinary card */
    uint8_t    outfit[6];               /* feathers, hat, glasses, neck, coat, pack */
    bool       styled;                  /* optional full-body outfit, never an identity */
    uint8_t    robot;                   /* 1..10 for a Nest Bot, 0 for ordinary cards */
    uint8_t    hello;                   /* optional direct-chat illustration, zero for plain text */
} px_card_t;

/* Returns the clean caption only for a tagged bot whose fallback label matches its sender. */
const char *px_card_bot_reply(const px_card_t *card, const char *sender);

typedef enum {
    PX_OK = 0,
    PX_ERR_TRUNCATED,   /* body ends inside a field */
    PX_ERR_TOO_BIG,     /* does not fit the card or the output buffer */
    PX_ERR_BAD_LAYER,   /* pixel layer ends short */
} px_err_t;

void px_card_clear(px_card_t *card);
/* Empties the card and makes it a page. A card is one or the other from the start. */
void px_card_clear_page(px_card_t *card);
/* Size of the canvas in logical pixels, and what one unit of its points is worth. */
int px_card_width(const px_card_t *card);
int px_card_height(const px_card_t *card);
int px_card_step(const px_card_t *card);
/* A note's pitch in Hz, 0 for a rest. */
int px_note_hz(uint8_t note);
/* How long a tune plays, in milliseconds. */
int px_tune_ms(const uint8_t *notes, int count, int tempo);
bool px_card_is_empty(const px_card_t *card);

/* Starts a stroke at (x,y), in logical pixels of the canvas. Returns false when the card is full. */
bool px_card_begin_stroke(px_card_t *card, uint8_t shade, uint8_t width, int x, int y);
/* Adds a point to the last stroke. Long strokes continue in a new segment. */
bool px_card_add_point(px_card_t *card, int x, int y);
/* Sets the text, cutting at a code point boundary to fit PX_TEXT_MAX bytes. */
void px_card_set_text(px_card_t *card, const char *utf8);

/* Encodes into out[0..cap). On success *len is the body length. */
px_err_t px_card_encode(const px_card_t *card, uint8_t *out, size_t cap, size_t *len);
/* Decodes a body. Every length is checked and every point is clamped to the card. */
px_err_t px_card_decode(const uint8_t *body, size_t len, px_card_t *card);

/*
 * Paints the card into out[w*h], one byte per pixel holding a shade 0..3
 * (0 = paper). The card, or page, is scaled to w x h. Paint order follows PROTOCOL.md 1.5:
 * pixel layer, then strokes in order, with shade 0 erasing. Text is not drawn here.
 */
void px_card_render(const px_card_t *card, uint8_t *out, int w, int h);

/*
 * Adds to an existing picture only what the points from index `from_point` on contribute, so a
 * stroke can be shown as it grows without painting the whole card again. box receives the
 * changed rectangle (x0, y0, x1, y1; x1 < 0 if nothing was drawn). The result matches
 * px_card_render except where a stroke began as a dot, which is drawn a little fatter than the
 * line it becomes: by under one pixel, until the next whole render.
 */
void px_card_render_from(const px_card_t *card, uint8_t *out, int w, int h, int from_point, int box[4]);

#ifdef __cplusplus
}
#endif
