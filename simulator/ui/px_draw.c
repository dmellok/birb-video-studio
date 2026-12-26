#include "px_pack.h"
#include "px_draw.h"
#include "lvgl_private.h"
#include "px_ui_ram.h"
#include <stdlib.h>
#include <string.h>

int px_s = 2;
int px_greys = 4;

/*
 * The text fonts are Latin only. Each is used through a copy whose fallback is the Chinese
 * font of its size, so a character it lacks is looked up there; there is one Chinese weight.
 */
static const lv_font_t *with(lv_font_t *copy, const lv_font_t *latin, const lv_font_t *more)
{
    if (!copy->get_glyph_dsc) { *copy = *latin; copy->fallback = more; }
    return copy;
}

#if PX_FONT_CJK_2X
#define CJK_2X &px_font_cjk_2x
#else
#define CJK_2X NULL
#endif
#if PX_FONT_CJK_1X
#define CJK_1X &px_font_cjk_1x
#else
#define CJK_1X NULL
#endif

/* The Chinese fonts' bitmaps are in the art pack. Called whenever the pack changes. */
void px_fonts_pack(void)
{
#if PX_FONT_CJK_1X
    void px_font_cjk_1x_pack(const uint8_t *bitmap);
    px_font_cjk_1x_pack(px_pack_find("cjk1x", NULL));
    /* The 1x face always links this fallback. Its default-on define is
     * private to the generated font file. Load both from the pack. */
    void px_font_cjk_1x_more_pack(const uint8_t *bitmap);
    px_font_cjk_1x_more_pack(px_pack_find("cjk1xm", NULL));
#endif
#if PX_FONT_CJK_2X
    void px_font_cjk_2x_pack(const uint8_t *bitmap);
    px_font_cjk_2x_pack(px_pack_find("cjk2x", NULL));
#endif
#if PX_FONT_CJK_VIEW
    void px_font_cjk_view_pack(const uint8_t *bitmap);
    px_font_cjk_view_pack(px_pack_find("cjkview", NULL));
#endif
}

static bool font_bold;
void px_font_set_bold(bool bold) { font_bold = bold; }
const lv_font_t *px_font(void)
{
    static lv_font_t face[4];
    if (px_s >= 2) return font_bold ? with(&face[0], &px_font_bold_2x, CJK_2X) : with(&face[1], &px_font_text_2x, CJK_2X);
    return font_bold ? with(&face[2], &px_font_bold_1x, CJK_1X) : with(&face[3], &px_font_text_1x, CJK_1X);
}

const lv_font_t *px_font_strong(void)
{
    static lv_font_t strong[2];
    return px_s >= 2 ? with(&strong[0], &px_font_bold_2x, CJK_2X) : with(&strong[1], &px_font_bold_1x, CJK_1X);
}

LV_FONT_DECLARE(px_heading_28)
LV_FONT_DECLARE(px_heading_36)
const lv_font_t *px_heading(bool large)
{
    static lv_font_t faces[2];
    if(px_s<2) return px_font_strong();
    return with(&faces[large],large?&px_heading_36:&px_heading_28,CJK_2X);
}

const lv_font_t *px_font_reading(bool bold)
{
#ifdef PX_HANDHELD_ONLY
    bool was = font_bold;
    font_bold = bold;
    const lv_font_t *font = px_font();
    font_bold = was;
    return font;
#else
    static lv_font_t face[2];
#if PX_FONT_CJK_VIEW
    const lv_font_t *more = &px_font_cjk_view;
#else
    const lv_font_t *more = NULL;
#endif
    return bold ? with(&face[0], &px_viewer_bold, more) : with(&face[1], &px_viewer_regular, more);
#endif
}

/*
 * A screen is some hundreds of small solid rectangles: box edges, rooftops, the runs of an icon.
 * Handed to LVGL each one becomes a queued task with its own allocation, which on the device
 * costs far more than the pixels do. So where the layer is the plain one-byte-per-pixel screen
 * and nothing is waiting to be drawn ahead of us, the pixels are written here directly.
 * px_direct() gives the part of `a` that may be written, or false to go through LVGL.
 */
bool px_direct(lv_layer_t *l, const lv_area_t *a, lv_area_t *out)
{
    if (!l->draw_buf || l->parent || l->color_format != LV_COLOR_FORMAT_L8 || l->recolor.alpha) return false;
    /* LVGL keeps a task it has finished in the list until the next one arrives */
    for (lv_draw_task_t *t = l->draw_task_head; t; t = t->next) if (t->state != LV_DRAW_TASK_STATE_FINISHED) return false;
    out->x1 = LV_MAX(LV_MAX(a->x1, l->_clip_area.x1), l->buf_area.x1);
    out->y1 = LV_MAX(LV_MAX(a->y1, l->_clip_area.y1), l->buf_area.y1);
    out->x2 = LV_MIN(LV_MIN(a->x2, l->_clip_area.x2), l->buf_area.x2);
    out->y2 = LV_MIN(LV_MIN(a->y2, l->_clip_area.y2), l->buf_area.y2);
    return true;
}

uint8_t *px_direct_row(lv_layer_t *l, int x, int y)
{
    return (uint8_t *)l->draw_buf->data + (size_t)(y - l->buf_area.y1) * l->draw_buf->header.stride + (x - l->buf_area.x1);
}

void px_fill(lv_layer_t *l, int x1, int y1, int x2, int y2, lv_color_t c)
{
    if (x2 < x1 || y2 < y1) return;
    lv_area_t want = { x1, y1, x2, y2 }, in;
    if (px_direct(l, &want, &in)) {
        uint8_t v = lv_color_luminance(c);
        for (int y = in.y1; y <= in.y2 && in.x1 <= in.x2; y++) memset(px_direct_row(l, in.x1, y), v, (size_t)(in.x2 - in.x1 + 1));
        return;
    }
    lv_draw_rect_dsc_t d;
    lv_draw_rect_dsc_init(&d);
    d.bg_color = c;
    d.bg_opa = LV_OPA_COVER;
    d.radius = 0;
    d.border_width = 0;
    lv_area_t a = { x1, y1, x2, y2 };
    lv_draw_rect(l, &d, &a);
}

/* Corner insets per row, in System 7 pixels, for radius 0..5. */
static const uint8_t INSET[6][5] = {
    { 0 }, { 1 }, { 2, 1 }, { 3, 1, 1 }, { 3, 2, 1, 1 }, { 4, 2, 1, 1, 1 },   /* r=4 is the push button corner */
};

void px_rrect(lv_layer_t *l, const lv_area_t *a, int r, lv_color_t c)
{
    if (r > 5) r = 5;
    int h = a->y2 - a->y1 + 1;
    if (r * 2 * px_s > h) r = h / (2 * px_s);
    for (int i = 0; i < r; i++) {
        int in = U(INSET[r][i]);
        px_fill(l, a->x1 + in, a->y1 + U(i), a->x2 - in, a->y1 + U(i + 1) - 1, c);
        px_fill(l, a->x1 + in, a->y2 - U(i + 1) + 1, a->x2 - in, a->y2 - U(i), c);
    }
    px_fill(l, a->x1, a->y1 + U(r), a->x2, a->y2 - U(r), c);
}

void px_frame(lv_layer_t *l, const lv_area_t *a, int r, lv_color_t line, lv_color_t fill)
{
    px_rrect(l, a, r, line);
    lv_area_t in = { a->x1 + U(1), a->y1 + U(1), a->x2 - U(1), a->y2 - U(1) };
    px_rrect(l, &in, r > 0 ? r - 1 : 0, fill);
}

/* ---- patterns: 64 x 64 L8 tiles, built once per scale ---- */
#define TILE 64
static PX_UI_BSS uint8_t tile_px[PX_PAT_COUNT][TILE * TILE];
static lv_image_dsc_t tile_dsc[PX_PAT_COUNT];
static int tile_scale;

static void build_tiles(void)
{
    for (int y = 0; y < TILE; y++)
        for (int x = 0; x < TILE; x++) {
            int ux = x / px_s, uy = y / px_s;
            tile_px[PX_PAT_DESKTOP][y * TILE + x] = ((ux + uy) & 1) ? 0x00 : 0xFF;          /* 50% checker */
            tile_px[PX_PAT_LIGHT][y * TILE + x] = (ux % 2 == 0 && uy % 2 == 0) ? 0x00 : 0xFF;
            tile_px[PX_PAT_TRACK][y * TILE + x] = ((ux & 1) == 0 && (uy & 1) == 0 && ((ux / 2 + uy / 2) & 1) == 0) ? 0x00 : 0xFF;
        }
    for (int i = 0; i < PX_PAT_COUNT; i++) {
        tile_dsc[i].header.magic = LV_IMAGE_HEADER_MAGIC;
        tile_dsc[i].header.cf = LV_COLOR_FORMAT_L8;
        tile_dsc[i].header.w = TILE;
        tile_dsc[i].header.h = TILE;
        tile_dsc[i].header.stride = TILE;
        tile_dsc[i].data = tile_px[i];
        tile_dsc[i].data_size = TILE * TILE;
    }
    tile_scale = px_s;
}

static void pattern_layer(lv_layer_t *l, const lv_area_t *a, px_pattern_t p,lv_opa_t opa)
{
    if (tile_scale != px_s) build_tiles();
    lv_area_t saved = l->_clip_area, clip;
    clip.x1 = LV_MAX(saved.x1, a->x1); clip.y1 = LV_MAX(saved.y1, a->y1);
    clip.x2 = LV_MIN(saved.x2, a->x2); clip.y2 = LV_MIN(saved.y2, a->y2);
    if (clip.x1 > clip.x2 || clip.y1 > clip.y2) return;
    lv_area_t in;
    if (opa==LV_OPA_COVER && px_direct(l, a, &in)) {
        for (int y = in.y1; y <= in.y2; y++) {
            const uint8_t *row = tile_px[p] + (y % TILE) * TILE;
            uint8_t *dst = px_direct_row(l, in.x1, y);
            for (int x = in.x1; x <= in.x2;) {
                int from = x % TILE, n = LV_MIN(TILE - from, in.x2 - x + 1);
                memcpy(dst, row + from, (size_t)n);
                dst += n;
                x += n;
            }
        }
        return;
    }
    l->_clip_area = clip;                                  /* whole tiles are drawn, so clip them to the area */
    lv_draw_image_dsc_t d;
    lv_draw_image_dsc_init(&d);
    d.src = &tile_dsc[p];
    d.opa=opa;
    /* tiles sit on a screen-aligned grid so neighbouring areas line up */
    for (int ty = clip.y1 / TILE * TILE; ty <= clip.y2; ty += TILE)
        for (int tx = clip.x1 / TILE * TILE; tx <= clip.x2; tx += TILE) {
            lv_area_t t = { tx, ty, tx + TILE - 1, ty + TILE - 1 };
            lv_draw_image(l, &d, &t);
        }
    l->_clip_area = saved;
}

void px_card(lv_layer_t *l, const lv_area_t *a, int r, lv_color_t line, lv_color_t fill)
{
    lv_area_t sh = { a->x1 + U(2), a->y1 + U(2), a->x2, a->y2 };
    lv_area_t out = { a->x1, a->y1, a->x2 - U(2), a->y2 - U(2) };
    lv_area_t in = { out.x1 + U(2), out.y1 + U(2), out.x2 - U(2), out.y2 - U(2) };
    px_rrect(l, &sh, r, PX_SHADOW);
    px_rrect(l, &out, r, line);
    px_rrect(l, &in, r > 1 ? r - 1 : 0, fill);
}

void px_pattern(lv_layer_t *l, const lv_area_t *a, px_pattern_t p)
{
    pattern_layer(l,a,p,LV_OPA_COVER);
}
void px_tray_shade(lv_layer_t *l,const lv_area_t *a)
{
    pattern_layer(l,a,PX_PAT_DESKTOP,LV_OPA_40);
}
void px_shade(lv_layer_t *l, const lv_area_t *a)
{
    if (px_greys >= 4) px_fill(l, a->x1, a->y1, a->x2, a->y2, PX_LIGHT);
    else px_pattern(l, a, PX_PAT_TRACK);
}

/* ---- scroll arrows: window chrome, so drawn here; every other picture comes from px_art ---- */
static const char *const ICONS[PX_IC_COUNT][15] = {
    [PX_IC_UP]     = { "....#....", "...#.#...", "..#...#..", ".#.....#.", "####.####", "...#.#...", "...#.#...", "...###..." },
    [PX_IC_DOWN]   = { "...###...", "...#.#...", "...#.#...", "####.####", ".#.....#.", "..#...#..", "...#.#...", "....#...." },
    [PX_IC_SHIFT] = {
        "......##......", ".....####.....", "....######....", "...###..###...",
        "..###....###..", ".###......###.", "###........###", "#####....#####",
        "....#....#....", "....#....#....", "....######....", "....######...."
    },
    [PX_IC_BACKSPACE] = {
        ".....##########.", "....############", "...##.........##", "..##..##...##.##",
        ".##....##.##..##", "##......###...##", ".##....##.##..##", "..##..##...##.##",
        "...##.........##", "....############", ".....##########."
    },
    [PX_IC_PLAYBACK] = {
        "##........", "####......", "######....", "########..", "##########", "##########",
        "########..", "######....", "####......", "##........"
    },
    [PX_IC_REST] = {
        "...##....", "....##...", ".....##..", "....###..", "...###...", "..###....",
        "...###...", "....###..", ".##..###.", "####.....", ".##......", "..##....."
    },
    [PX_IC_NOTE1] = {
        "....###..", "....####.", "....#.###", "....#..##", "....#...#", "....#....", "....#....",
        "....#....", ".####....", "#####....", "#####....", ".###....."
    },
    [PX_IC_NOTE2] = {
        "....##", "....##", "....##", "....##", "....##", "....##", "....##",
        "....##", ".#####", "######", "######", ".####."
    },
    [PX_IC_NOTE4] = {
        "......##", "......##", "......##", "......##", "......##", "......##", "......##",
        "..######", ".###..##", "###..###", "##..###.", "######.."
    },
    [PX_IC_EXPAND] = {
        "####...####", "##.......##", "#.#.....#.#", "#..#...#..#", "...........", "...........",
        "...........", "#..#...#..#", "#.#.....#.#", "##.......##", "####...####"
    },
};

void px_bits_draw(lv_layer_t *l, const char *const *rows, int cell, int x, int y, lv_color_t c)
{
    for (int r = 0; rows[r]; r++) {
        const char *s = rows[r];
        for (int i = 0; s[i];) {                         /* one fill per run of set pixels */
            if (s[i] != '#') { i++; continue; }
            int j = i;
            while (s[j] == '#') j++;
            px_fill(l, x + i * cell, y + r * cell, x + j * cell - 1, y + (r + 1) * cell - 1, c);
            i = j;
        }
    }
}

void px_icon_size(px_icon_t id, int mul, int *w, int *h)
{
    int n = 0;
    while (ICONS[id][n]) n++;
    *w = (int)strlen(ICONS[id][0]) * U(mul);
    *h = n * U(mul);
}

void px_icon_draw(lv_layer_t *l, px_icon_t id, int mul, int x, int y, lv_color_t c)
{
    px_bits_draw(l, ICONS[id], U(mul), x, y, c);
}


/* The wordmark, and the rooftops from the demo. */
static const char *const logo[] = {
    "###.......###.........###....................###.......................",
    "###.......###.........###....................###..................###..",
    "###...................###....................###..................###..",
    "#######...###.###.###.#######.........#####..#######.....#######.######",
    "########..###.#######.########.......#######.########...########.######",
    "###...###.###.####....###...###.....###...##.###...###.###...###..###..",
    "###...###.###.###.....###...###.....###......###...###.###...###..###..",
    "###...###.###.###.....###...###.....###......###...###.###...###..###..",
    "###...###.###.###.....###...###.###.###...##.###...###.###...###..###..",
    "########..###.###.....########..###..#######.###...###..########..#####",
    "#######...###.###.....#######...###...#####..###...###...#######...####",
    NULL
};

void px_wordmark(lv_layer_t *l, const lv_area_t *a)
{
    int cell = lv_area_get_width(a) / (int)strlen(logo[0]);
    px_bits_draw(l, logo, cell, a->x1 + (lv_area_get_width(a) - cell * (int)strlen(logo[0])) / 2, a->y1, PX_BLACK);
}

/* A white sky on the home screens, the same town as the sleep picture. */
void px_roofs(lv_layer_t *l, const lv_area_t *a)
{
    int end = lv_area_get_width(a) / px_s;
    int y = a->y2 + 1;
    if (px_greys >= 4) {
        for (int x = -12, i = 0; x < end; x += 19, i++) {
            int h = 14 + (i * 13 + 7) % 20;
            int u = a->x1 + U(x);
            px_fill(l, u, y - U(h), u + U(19) - 1, y - 1, PX_LIGHT);
            px_fill(l, u + U(4), y - U(h + 4), u + U(9) - 1, y - U(h) - 1, PX_LIGHT);
            for (int j = 3; j < 18; j += 4)
                for (int k = 5; k < h - 2; k += 8)
                    if ((j + k + i) % 3) px_fill(l, u + U(j), y - U(h - k), u + U(j + 2) - 1, y - U(h - k - 4) - 1, PX_WHITE);
        }
    }
    for (int x = -5, i = 0; x < end; x += 31, i++) {
        int u = a->x1 + U(x), h = 7 + (i * 11 + 9) % 17, top = y - U(h);
        lv_color_t c = i % 3 ? PX_SHADOW : PX_BLACK;
        px_fill(l, u, top, u + U(31) - 1, y - 1, c);
        if (i % 2) {
            for (int j = 1; j <= 10; j++)
                px_fill(l, u + U(j), top - U(j), u + U(31 - j) - 1, top - U(j - 1) - 1, c);
            px_fill(l, u + U(21), top - U(11), u + U(26) - 1, top - 1, c);
        } else {
            px_fill(l, u - U(1), top - U(2), u + U(32) - 1, top - 1, c);
            px_fill(l, u + U(5), top - U(8), u + U(9) - 1, top - 1, c);
        }
        for (int j = 4; j < 30; j += 9)
            for (int k = 4; k < h; k += 9)
                px_fill(l, u + U(j), top + U(k), u + U(j + 4) - 1, LV_MIN(y, top + U(k + 5)) - 1,
                        px_greys >= 4 && (j + i + k) % 4 ? PX_LIGHT : PX_WHITE);
    }
}

/* Keep the tail and shadow inside the allocated rectangle, even on a tiny reply. */
void px_speech(lv_layer_t *l, const lv_area_t *a, bool own)
{
    lv_area_t body = *a;
    body.y2 -= U(5);
    px_card(l, &body, 3, PX_BLACK, own?PX_BLACK:PX_WHITE);
    int w = LV_MIN(11, lv_area_get_width(a) / px_s - 10);
    if (w < 6) return;
    int edge = own ? body.x2 + 1 - U(7) : body.x1 + U(5);
    for (int i = 0; i < 8; i++) {
        int len = w - i;
        if (len < 2) break;
        int y = body.y2 + 1 - U(4) + U(i);
        int x = own ? edge - U(len) : edge;
        px_fill(l, x + U(2), y + U(1), x + U(len + 2) - 1, y + U(2) - 1, PX_SHADOW);
        px_fill(l, x, y, x + U(len) - 1, y + U(1) - 1, PX_BLACK);
        if (!own && i < 6) px_fill(l, x + U(2), y, x + U(len - 2) - 1, y + U(1) - 1, PX_WHITE);
    }
}

void px_sky(lv_layer_t *l, const lv_area_t *a)
{
    static const int glints[][3] = { {15, 7, 2}, {54, 29, 1}, {147, 4, 2}, {184, 22, 3} };
    int h = lv_area_get_height(a);
    for (int i = 0; i < 4; i++) {
        int x = a->x1 + U(glints[i][0]), y = a->y1 + h * glints[i][1] / 32;
        int r = U(glints[i][2]);
        px_fill(l, x - r, y, x + r + px_s - 1, y + px_s - 1, PX_BLACK);
        px_fill(l, x, y - r, x + px_s - 1, y + r + px_s - 1, PX_BLACK);
    }
    int y = a->y1 + h / 2;
    px_fill(l, a->x1 + U(37), y, a->x1 + U(66), y + px_s - 1, PX_SHADOW);
    px_fill(l, a->x1 + U(29), y + U(6), a->x1 + U(46), y + U(7) - 1, PX_SHADOW);
}

