/*
 * birb.chat art: the pigeon emoji, icons, avatars and full-screen pictures from
 * assets/art, drawn with whole-number nearest-neighbour scaling.
 *
 * Each picture has a four-tone form and a 1-bit ink form. The ink form is used
 * on inverted rows and on 1-bit panels (see assets/art/README.md).
 */
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "lvgl.h"
#include "pixeon_emoji.h"

#define PX_ART_SILHOUETTE 0x200  /* filled outline for undiscovered catches */
#define PX_ART_SMALL 0x100      /* add to a frame argument: use the 16-pixel form of an emoji */

/* mono: the panel has no greys, so always use the ink form */
void px_art_init(lv_display_t *disp, bool mono);
void px_art_size(int id, int frame, int *w, int *h);                 /* source pixels */
/* `mul` is panel pixels per source pixel; `inverted` draws for a dark row */
void px_art_draw(lv_layer_t *l, int id, int frame, int x, int y, int mul, bool inverted);
void px_art_robot_draw(lv_layer_t *l, unsigned robot, int x, int y, int mul, bool inverted);
typedef struct { int id,frame,x,y; } px_part_t;
typedef enum { PX_BIRD_STANDING, PX_BIRD_NAP, PX_BIRD_PORTRAIT } px_bird_pose_t;
void px_art_bird(lv_layer_t *l, const uint8_t outfit[6], const px_part_t *parts, int n,
                 int x, int y, int height, bool mirror, px_bird_pose_t style);
/* A ready image for an emoji code point (U+E000..), or NULL. Valid until the end of the current refresh. */
const lv_image_dsc_t *px_art_glyph(uint32_t codepoint, int mul);
/* The art id for a code point, or -1. */
int px_art_from_codepoint(uint32_t codepoint);

/* Stamp a single small packed sprite into a 2-bit flipbook canvas. */
bool px_art_stamp(int id,int frame,uint8_t *dst,int side);
