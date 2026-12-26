#include "panel.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int pw, ph, levels_n, dirty, quick;
static uint8_t *frame, *levels;

/*
 * The flush is where firmware will hand changed areas to the refresh policy.
 * Here it only reduces 8-bit grey to the panel's levels.
 */
static void flush_cb(lv_display_t *d, const lv_area_t *a, uint8_t *px)
{
    uint32_t stride = lv_draw_buf_width_to_stride((uint32_t)pw, LV_COLOR_FORMAT_L8);
    for (int y = a->y1; y <= a->y2; y++)
        for (int x = a->x1; x <= a->x2; x++) {
            uint8_t v = px[(uint32_t)y * stride + x];
            int level = levels_n >= 4 ? (v < 43 ? 0 : v < 128 ? 1 : v < 213 ? 2 : 3) : (v < 128 ? 0 : 3);
            /* Stress the entire frame with the E1001 quick-update pattern.
             * On hardware only the changed lines get this conversion. */
            if (quick && level == 1) level = (x & 1) && (y & 1) ? 3 : 0;
            if (quick && level == 2) level = !(x & 1) && !(y & 1) ? 0 : 3;
            levels[y * pw + x] = level;
        }
    dirty = 1;
    lv_display_flush_ready(d);
}

lv_display_t *sim_panel_create(int w, int h, int grey_levels)
{
    pw = w; ph = h; levels_n = grey_levels;
    uint32_t stride = lv_draw_buf_width_to_stride((uint32_t)w, LV_COLOR_FORMAT_L8);
    frame = calloc(stride, (size_t)h);
    levels = malloc((size_t)w * h);
    memset(levels, 3, (size_t)w * h);
    lv_display_t *d = lv_display_create(w, h);
    lv_display_set_color_format(d, LV_COLOR_FORMAT_L8);
    lv_display_set_buffers(d, frame, NULL, stride * (uint32_t)h, LV_DISPLAY_RENDER_MODE_DIRECT);
    lv_display_set_flush_cb(d, flush_cb);
    lv_display_set_antialiasing(d, false);
    return d;
}

const uint8_t *sim_panel_levels(void) { return levels; }
int sim_panel_take_dirty(void) { int d = dirty; dirty = 0; return d; }

void sim_panel_rgb(int level, uint8_t rgb[3])
{
    static const uint8_t tint[4][3] = { { 0x26, 0x26, 0x2a }, { 0x77, 0x76, 0x7a }, { 0xc2, 0xc1, 0xbb }, { 0xef, 0xee, 0xe8 } };
    memcpy(rgb, tint[level & 3], 3);
}

int sim_panel_write_bmp(const char *path)
{
    FILE *f = fopen(path, "wb");
    if (!f) return -1;
    int row = (pw * 3 + 3) & ~3, size = 54 + row * ph;
    uint8_t hdr[54] = { 'B', 'M' };
    hdr[2] = (uint8_t)size; hdr[3] = (uint8_t)(size >> 8); hdr[4] = (uint8_t)(size >> 16); hdr[5] = (uint8_t)(size >> 24);
    hdr[10] = 54; hdr[14] = 40;
    hdr[18] = (uint8_t)pw; hdr[19] = (uint8_t)(pw >> 8);
    hdr[22] = (uint8_t)ph; hdr[23] = (uint8_t)(ph >> 8);
    hdr[26] = 1; hdr[28] = 24;
    fwrite(hdr, 1, 54, f);
    uint8_t *line = calloc(1, (size_t)row);
    for (int y = ph - 1; y >= 0; y--) {
        for (int x = 0; x < pw; x++) {
            uint8_t rgb[3];
            sim_panel_rgb(levels[y * pw + x], rgb);
            line[x * 3] = rgb[2]; line[x * 3 + 1] = rgb[1]; line[x * 3 + 2] = rgb[0];
        }
        fwrite(line, 1, (size_t)row, f);
    }
    free(line);
    fclose(f);
    return 0;
}

const px_profile_t *sim_profile(const char *name)
{
    static px_profile_t test_panel;
    quick = name && !strcmp(name, "e1001-quick");
    if (quick) return &PX_PROFILE_E1001;
    if (name && (!strcmp(name,"compact") || !strcmp(name,"wide"))) {
        test_panel=PX_PROFILE_STICKY;
        bool compact=!strcmp(name,"compact");
        test_panel.width=compact?240:600;
        test_panel.height=compact?400:900;
        test_panel.scale=compact?1:2;
        return &test_panel;
    }
    if (name && !strcmp(name, "viewer-large")) {   /* layout probe only */
        test_panel = PX_PROFILE_E1001;
        test_panel.width = 1872;
        test_panel.height = 1404;
        test_panel.scale = 4;
        return &test_panel;
    }
    if (name && (!strcmp(name, "mono") || !strcmp(name, "slow"))) {
        test_panel = PX_PROFILE_STICKY;
        if (!strcmp(name, "mono")) {
            test_panel.grey_levels = 2;
            test_panel.name = "1-bit simulator";
        } else test_panel.fast_partial = false;
        return &test_panel;
    }
    if (name && !strcmp(name, "papermono")) return &PX_PROFILE_PAPERMONO;
    if (name && !strcmp(name, "x4pro")) return &PX_PROFILE_X4PRO;
    if (name && !strcmp(name, "m5paper")) return &PX_PROFILE_M5PAPER;
    if (name && !strcmp(name, "e1003")) return &PX_PROFILE_E1003;
    if (name && !strcmp(name, "e1001")) return &PX_PROFILE_E1001;
    return &PX_PROFILE_STICKY;
}
