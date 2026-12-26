#include "pixeon/card.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

static int clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

const uint8_t px_note_steps[8] = { 1, 2, 3, 4, 6, 8, 12, 16 };

int px_card_width(const px_card_t *c)  { return c->page ? PX_PAGE_W : PX_CARD_W; }
int px_card_height(const px_card_t *c) { return c->page ? PX_PAGE_H : PX_CARD_H; }
int px_card_step(const px_card_t *c)   { return c->page ? PX_PAGE_STEP : 1; }
/* The largest value a point may hold each way. */
static int max_x(const px_card_t *c) { return px_card_width(c) / px_card_step(c) - 1; }
static int max_y(const px_card_t *c) { return px_card_height(c) / px_card_step(c) - 1; }

int px_note_hz(uint8_t note)
{
    /* A4 = 440 Hz and each semitone above it, to the nearest Hz. */
    static const uint16_t hz[32] = { 0, 440, 466, 494, 523, 554, 587, 622, 659, 698, 740, 784, 831, 880, 932, 988, 1047,
                                     1109, 1175, 1245, 1319, 1397, 1480, 1568, 1661, 1760, 1865, 1976, 2093, 2217, 2349, 2489 };
    return hz[PX_NOTE_PITCH(note)];
}

int px_tune_ms(const uint8_t *notes, int count, int tempo)
{
    int steps = 0;
    for (int i = 0; i < count; i++) steps += PX_NOTE_STEPS(notes[i]);
    return steps * tempo * 5;
}

void px_card_clear_page(px_card_t *c)
{
    px_card_clear(c);
    c->page = true;
}

void px_card_clear(px_card_t *c)
{
    c->page = false;
    c->field_len=0;
    c->robot=0;
    c->hello=0;
    c->styled=false;
    memset(c->outfit,0,sizeof c->outfit);
    c->song=(px_song_t){0};
    c->tune_len = 0;
    c->tune_tempo = 0;
    c->seg_count = 0;
    c->point_count = 0;
    c->text[0] = 0;
    c->text_len = 0;
    c->has_pix = false;
    memset(c->pix, 0, sizeof c->pix);
}

static bool pix_any(const px_card_t *c)
{
    if (!c->has_pix) return false;
    for (int i = 0; i < PX_GRID_CELLS; i++) if (c->pix[i]) return true;
    return false;
}

bool px_card_is_empty(const px_card_t *c)
{
    return !c->field_len && c->seg_count == 0 && c->text_len == 0 && !pix_any(c) && c->tune_len == 0;
}

static bool new_seg(px_card_t *c, uint8_t shade, uint8_t width, int x, int y)
{
    if (c->field_len || c->seg_count >= PX_SEG_MAX || c->point_count >= PX_POINTS_MAX) return false;
    px_seg_t *s = &c->segs[c->seg_count++];
    s->shade = shade & 3;
    s->width = width & 15;
    s->first = c->point_count;
    s->count = 1;
    c->points[c->point_count].x = (uint8_t)clampi(x, 0, max_x(c));
    c->points[c->point_count].y = (uint8_t)clampi(y, 0, max_y(c));
    c->point_count++;
    return true;
}

bool px_card_begin_stroke(px_card_t *c, uint8_t shade, uint8_t width, int x, int y)
{
    return new_seg(c, shade, width, x / px_card_step(c), y / px_card_step(c));
}

/* x and y in units of the card's points. */
static bool add_unit(px_card_t *c, int x, int y);

bool px_card_add_point(px_card_t *c, int x, int y)
{
    return add_unit(c, x / px_card_step(c), y / px_card_step(c));
}

static bool add_unit(px_card_t *c, int x, int y)
{
    if (c->seg_count == 0) return false;
    px_seg_t *s = &c->segs[c->seg_count - 1];
    x = clampi(x, 0, max_x(c));
    y = clampi(y, 0, max_y(c));
    px_point_t last = c->points[s->first + s->count - 1];
    if (last.x == x && last.y == y) return true;
    /* A step over 127 in an axis is split in two; the midpoint lies on the line. */
    if (abs(x - last.x) > 127 || abs(y - last.y) > 127) {
        if (!add_unit(c, (last.x + x) / 2, (last.y + y) / 2)) return false;
        return add_unit(c, x, y);
    }
    if (s->count > PX_SEG_DELTAS) {           /* segment is full: continue in a new one */
        if (!new_seg(c, s->shade, s->width, last.x, last.y)) return false;
        s = &c->segs[c->seg_count - 1];
    }
    if (c->point_count >= PX_POINTS_MAX) return false;
    c->points[c->point_count].x = (uint8_t)x;
    c->points[c->point_count].y = (uint8_t)y;
    c->point_count++;
    s->count++;
    return true;
}

void px_card_set_text(px_card_t *c, const char *utf8)
{
    size_t n = strlen(utf8);
    if (n > PX_TEXT_MAX) {
        n = PX_TEXT_MAX;
        while (n > 0 && ((unsigned char)utf8[n] & 0xC0) == 0x80) n--;   /* back up to a boundary */
    }
    memcpy(c->text, utf8, n);
    c->text[n] = 0;
    c->text_len = (uint8_t)n;
}

const char *px_hello_text(unsigned kind)
{
    static const char *const labels[PX_HELLO_COUNT] = {
        "", "Knock knock!", "Stopped by for a visit", "A crumb for you!",
        "Paper plane incoming!", "Snowball!", "Quack!"
    };
    return kind < PX_HELLO_COUNT ? labels[kind] : "";
}

/* Never hide a different message or a covered drawing behind a greeting. */
static bool valid_hello(const px_card_t *c)
{
    const char *text=px_hello_text(c->hello);
    return *text && !c->robot && !c->seg_count && !c->page && !c->field_len && !c->has_pix &&
           !c->tune_len && !c->song.bpm && c->text_len==strlen(text) && !strcmp(c->text,text);
}

px_err_t px_card_encode(const px_card_t *c, uint8_t *out, size_t cap, size_t *len)
{
    size_t o = 0;
#define PUT(b) do { if (o >= cap) return PX_ERR_TOO_BIG; out[o++] = (uint8_t)(b); } while (0)
    PUT(c->seg_count);
    for (int k = 0; k < c->seg_count; k++) {
        const px_seg_t *s = &c->segs[k];
        const px_point_t *p = &c->points[s->first];
        if (s->count < 1 || s->count > 256) return PX_ERR_TOO_BIG;
        PUT((s->shade << 4) | s->width);
        PUT(p[0].x);
        PUT(p[0].y);
        PUT(s->count - 1);
        for (int i = 1; i < s->count; i++) {
            PUT((int8_t)(p[i].x - p[i - 1].x));
            PUT((int8_t)(p[i].y - p[i - 1].y));
        }
    }
    PUT(c->text_len);
    for (int i = 0; i < c->text_len; i++) PUT(c->text[i]);
    if (pix_any(c)) {
        PUT(1);
        for (int i = 0; i < PX_GRID_CELLS;) {
            int n = 1;
            while (i + n < PX_GRID_CELLS && c->pix[i + n] == c->pix[i] && n < 64) n++;
            PUT(((c->pix[i] & 3) << 6) | (n - 1));
            i += n;
        }
    }
    /* Extras: a tag, a length, then that many bytes. */
    if (c->page) { PUT(2); PUT(0); }
    if (c->tune_len) {
        if (c->tune_len>PX_TUNE_MAX) return PX_ERR_TOO_BIG;
        PUT(3); PUT(1 + c->tune_len);
        PUT(c->tune_tempo);
        for (int i = 0; i < c->tune_len; i++) PUT(c->tune[i]);
        if (c->song.bpm && px_song_valid(&c->song)) {
            PUT(4); PUT(1+sizeof(px_song_t)); PUT(1);
            const uint8_t *data=(const uint8_t *)&c->song;
            for (size_t j=0;j<sizeof c->song;j++) PUT(data[j]);
        }
    }
    if (c->field_len) {
        if (c->seg_count || c->page || c->has_pix || !px_field_valid(c->field,c->field_len)) return PX_ERR_TOO_BIG;
        for (unsigned i=0;i<c->field_len;) {
            unsigned chunk=c->field_len-i;
            if (chunk>252) chunk=252;
            PUT(5); PUT(3+chunk); PUT(1); PUT(c->field_len); PUT(c->field_len>>8);
            for(unsigned j=0;j<chunk;j++) { PUT(c->field[i]); i++; }
        }
    }
    if (c->robot) {
        if (c->robot>10) return PX_ERR_TOO_BIG;
        PUT(6); PUT(2); PUT(1); PUT(c->robot);
    }
    if (c->hello) {
        if (!valid_hello(c)) return PX_ERR_BAD_LAYER;
        PUT(7); PUT(2); PUT(1); PUT(c->hello);
    }
    /* Large drawings take priority over optional appearance metadata. */
    if (c->styled && !c->robot && cap-o >= 9) {
        PUT(8); PUT(7); PUT(1);
        for(int k=0;k<6;k++) PUT(c->outfit[k]);
    }
#undef PUT
    *len = o;
    return PX_OK;
}

const char *px_card_bot_reply(const px_card_t *card, const char *sender)
{
    if (!card || !card->robot || card->robot > 10 || !sender || !*sender) return NULL;
    size_t n = strlen(sender);
    if (n > 12 || card->text_len <= 7 + n || strncmp(card->text, "[Bot ", 5) ||
        memcmp(card->text + 5, sender, n) || memcmp(card->text + 5 + n, "] ", 2)) return NULL;
    return card->text + 7 + n;
}

/* Replaces bytes that are not valid UTF-8 with '?', in place. */
static void scrub_utf8(char *s, size_t n)
{
    size_t i = 0;
    while (i < n) {
        unsigned char b = (unsigned char)s[i];
        size_t need = b < 0x80 ? 0 : (b & 0xE0) == 0xC0 ? 1 : (b & 0xF0) == 0xE0 ? 2 : (b & 0xF8) == 0xF0 ? 3 : 99;
        bool ok = b != 0 && need != 99 && i + need < n;
        for (size_t k = 1; ok && k <= need; k++) if (((unsigned char)s[i + k] & 0xC0) != 0x80) ok = false;
        if (!ok) { s[i] = '?'; i++; } else i += need + 1;
    }
}

/* Where the extras start: after the strokes, the text and the pixel layer. 0 when the body ends before then. */
static size_t extras_at(const uint8_t *b, size_t len)
{
    size_t i = 1;
    if (len < 1) return 0;
    for (int k = 0; k < b[0]; k++) {
        if (i + 4 > len) return 0;
        i += 4 + (size_t)b[i + 3] * 2;
    }
    if (i >= len) return 0;
    i += 1 + (size_t)b[i];
    if (i < len && b[i] == 1) {
        i++;
        for (int filled = 0; i < len && filled < PX_GRID_CELLS; i++) filled += (b[i] & 63) + 1;
    }
    return i <= len ? i : 0;
}

px_err_t px_card_decode(const uint8_t *b, size_t len, px_card_t *c)
{
    size_t i = 0;
    px_card_clear(c);
    if (len < 1) return PX_ERR_TRUNCATED;
    /* The points are clamped to the canvas as they are read, and which canvas it is comes last. */
    for (size_t e = extras_at(b, len); e && e + 2 <= len; e += 2 + b[e + 1]) if (b[e] == 2) c->page = true;
    int n = b[i++];
    for (int k = 0; k < n; k++) {
        if (i + 4 > len) return PX_ERR_TRUNCATED;
        uint8_t wb = b[i++];
        int x = b[i++], y = b[i++], m = b[i++];
        if (i + (size_t)m * 2 > len) return PX_ERR_TRUNCATED;
        if (c->point_count + m + 1 > PX_POINTS_MAX) return PX_ERR_TOO_BIG;
        px_seg_t *s = &c->segs[c->seg_count++];
        s->shade = (wb >> 4) & 3;
        s->width = wb & 15;
        s->first = c->point_count;
        s->count = (uint16_t)(m + 1);
        for (int j = 0; j <= m; j++) {
            if (j) { x += (int8_t)b[i++]; y += (int8_t)b[i++]; }
            x = clampi(x, 0, max_x(c));
            y = clampi(y, 0, max_y(c));
            c->points[c->point_count].x = (uint8_t)x;
            c->points[c->point_count].y = (uint8_t)y;
            c->point_count++;
        }
    }
    if (i >= len) return PX_ERR_TRUNCATED;
    size_t raw_tl = b[i++];
    if (i + raw_tl > len) return PX_ERR_TRUNCATED;
    size_t tl = raw_tl > PX_TEXT_MAX ? PX_TEXT_MAX : raw_tl;
    memcpy(c->text, b + i, tl);
    c->text[tl] = 0;
    c->text_len = (uint8_t)tl;
    scrub_utf8(c->text, tl);
    i += raw_tl;
    if (i < len && b[i] == 1) {
        i++;
        int filled = 0;
        while (i < len && filled < PX_GRID_CELLS) {
            int v = b[i] >> 6, run = (b[i] & 63) + 1;
            i++;
            for (int k = 0; k < run && filled < PX_GRID_CELLS; k++) c->pix[filled++] = (uint8_t)v;
        }
        if (filled < PX_GRID_CELLS) return PX_ERR_BAD_LAYER;
        c->has_pix = true;
    }
    /* Extras. One this decoder does not know is stepped over. */
    size_t expected=0,got=0;
    bool hello_seen=false, look_seen=false;
    bool invalid=c->page || c->seg_count || c->has_pix;
    while (i < len) {
        if (b[i] < 2) break;                       /* 0 is not an extra, and a second pixel layer is not allowed */
        if (i + 2 > len || i + 2 + b[i + 1] > len) return PX_ERR_TRUNCATED;
        int tag = b[i], n_extra = b[i + 1];
        const uint8_t *d = b + i + 2;
        if (tag == 3 && n_extra >= 2) {
            c->tune_tempo = (uint8_t)clampi(d[0], PX_TEMPO_MIN, PX_TEMPO_MAX);
            c->tune_len = (uint8_t)(n_extra - 1 > PX_TUNE_MAX ? PX_TUNE_MAX : n_extra - 1);
            memcpy(c->tune, d + 1, c->tune_len);
        }
        if (tag==4 && n_extra==1+sizeof(px_song_t) && d[0]==1 && c->tune_len) {
            px_song_t song;
            memcpy(&song,d+1,sizeof song);
            if (px_song_valid(&song)) c->song=song;
        }
        if (tag==8) {
            c->styled=!look_seen && n_extra==7 && d[0]==1;
            if (c->styled) memcpy(c->outfit,d+1,6);
            look_seen=true;
        }
        if (tag==7) {
            c->hello=(!hello_seen && n_extra==2 && d[0]==1) ? d[1] : 0;
            hello_seen=true;
        }
        if (tag==6 && n_extra==2 && d[0]==1 && d[1]>=1 && d[1]<=10) c->robot=d[1];
        if (tag==5 && !invalid) {
            if (n_extra<4 || d[0]!=1) invalid=true;
            else {
                size_t total=d[1]+256u*d[2], bytes=n_extra-3;
                if ((expected && expected!=total) || total>FIELD_MAX || got+bytes>total) invalid=true;
                else {expected=total;memcpy(c->field+got,d+3,bytes);got+=bytes;}
            }
        }
        i += 2 + (size_t)n_extra;
    }
    if (!invalid && got && got==expected && px_field_valid(c->field,got)) c->field_len=got;
    if (c->robot) c->styled=false;
    if (!c->styled) memset(c->outfit,0,6);
    if (c->hello && !valid_hello(c)) c->hello=0;
    return PX_OK;
}

/* Stamps a round-capped line from (x0,y0) to (x1,y1), radius r, in output pixels. */
static void stamp(uint8_t *out, int w, int h, float x0, float y0, float x1, float y1, float r, uint8_t shade)
{
    int ax = clampi((int)floorf(fminf(x0, x1) - r), 0, w - 1), bx = clampi((int)ceilf(fmaxf(x0, x1) + r), 0, w - 1);
    int ay = clampi((int)floorf(fminf(y0, y1) - r), 0, h - 1), by = clampi((int)ceilf(fmaxf(y0, y1) + r), 0, h - 1);
    float dx = x1 - x0, dy = y1 - y0, ll = dx * dx + dy * dy, rr = r * r;
    for (int y = ay; y <= by; y++) {
        for (int x = ax; x <= bx; x++) {
            float px = x + 0.5f - x0, py = y + 0.5f - y0;
            float t = ll > 0 ? (px * dx + py * dy) / ll : 0;
            t = t < 0 ? 0 : t > 1 ? 1 : t;
            float ex = px - t * dx, ey = py - t * dy;
            if (ex * ex + ey * ey <= rr) out[y * w + x] = shade;
        }
    }
}

void px_card_render(const px_card_t *c, uint8_t *out, int w, int h)
{
    memset(out, 0, (size_t)w * h);
    if (c->has_pix) {
        for (int gy = 0; gy < PX_GRID_H; gy++) {
            int y0 = gy * h / PX_GRID_H, y1 = (gy + 1) * h / PX_GRID_H;
            for (int gx = 0; gx < PX_GRID_W; gx++) {
                uint8_t v = c->pix[gy * PX_GRID_W + gx];
                if (!v) continue;
                int x0 = gx * w / PX_GRID_W, x1 = (gx + 1) * w / PX_GRID_W;
                for (int y = y0; y < y1; y++) memset(out + y * w + x0, v, (size_t)(x1 - x0));
            }
        }
    }
    /* sx, sy: output pixels per unit of a point. ink: output pixels per logical pixel, for line widths. */
    float sx = (float)w * px_card_step(c) / px_card_width(c), sy = (float)h * px_card_step(c) / px_card_height(c);
    float ink = (float)w / px_card_width(c);
    for (int k = 0; k < c->seg_count; k++) {
        const px_seg_t *s = &c->segs[k];
        const px_point_t *p = &c->points[s->first];
        bool erase = s->shade == 0;
        /* Line: 0.9 x width for ink, 2.4 x width for erase. A dot is a little fatter. */
        float r = (erase ? 1.2f : 0.45f) * s->width * ink;
        if (s->count == 1) r = (erase ? 1.4f : 0.6f) * s->width * ink;
        if (r < 0.71f) r = 0.71f;   /* never thinner than one connected pixel */
        if (s->count == 1) {
            stamp(out, w, h, p[0].x * sx, p[0].y * sy, p[0].x * sx, p[0].y * sy, r, s->shade);
            continue;
        }
        for (int i = 1; i < s->count; i++)
            stamp(out, w, h, p[i - 1].x * sx, p[i - 1].y * sy, p[i].x * sx, p[i].y * sy, r, s->shade);
    }
}

void px_card_render_from(const px_card_t *c, uint8_t *out, int w, int h, int from_point, int box[4])
{
    /* sx, sy: output pixels per unit of a point. ink: output pixels per logical pixel, for line widths. */
    float sx = (float)w * px_card_step(c) / px_card_width(c), sy = (float)h * px_card_step(c) / px_card_height(c);
    float ink = (float)w / px_card_width(c);
    int x0 = w, y0 = h, x1 = -1, y1 = -1;
    for (int k = 0; k < c->seg_count; k++) {
        const px_seg_t *s = &c->segs[k];
        if (s->first + s->count <= from_point) continue;
        const px_point_t *p = &c->points[s->first];
        bool erase = s->shade == 0;
        float r = (erase ? 1.2f : 0.45f) * s->width * ink;
        if (s->count == 1) r = (erase ? 1.4f : 0.6f) * s->width * ink;
        if (r < 0.71f) r = 0.71f;
        int i = from_point - s->first;
        if (i < 1) i = 1;
        if (s->count == 1) i = 0;                 /* a dot: stamp the point on itself */
        for (; i < s->count; i++) {
            const px_point_t *a = &p[i ? i - 1 : 0], *b = &p[i];
            stamp(out, w, h, a->x * sx, a->y * sy, b->x * sx, b->y * sy, r, s->shade);
            int lo_x = (int)floorf(fminf(a->x, b->x) * sx - r), hi_x = (int)ceilf(fmaxf(a->x, b->x) * sx + r);
            int lo_y = (int)floorf(fminf(a->y, b->y) * sy - r), hi_y = (int)ceilf(fmaxf(a->y, b->y) * sy + r);
            if (lo_x < x0) x0 = lo_x;
            if (lo_y < y0) y0 = lo_y;
            if (hi_x > x1) x1 = hi_x;
            if (hi_y > y1) y1 = hi_y;
        }
    }
    box[0] = clampi(x0, 0, w - 1); box[1] = clampi(y0, 0, h - 1);
    box[2] = x1 < 0 ? -1 : clampi(x1, 0, w - 1); box[3] = y1 < 0 ? -1 : clampi(y1, 0, h - 1);
}
