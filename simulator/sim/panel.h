/* A stand-in for the e-paper panel: takes LVGL's 8-bit grey frame and keeps what the glass would show. */
#pragma once
#include <stdint.h>
#include "lvgl.h"
#include "px_ui.h"

const px_profile_t *sim_profile(const char *name);

lv_display_t *sim_panel_create(int w, int h, int grey_levels);
const uint8_t *sim_panel_levels(void);        /* w*h bytes, 0 black .. 3 white (the panel driver's numbering) */
int sim_panel_take_dirty(void);               /* 1 if the picture changed since the last call */
void sim_panel_rgb(int level, uint8_t rgb[3]);/* e-paper tint for a level */
int sim_panel_write_bmp(const char *path);
