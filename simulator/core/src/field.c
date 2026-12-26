// Copyright (c) 2026 Kayden D'Mello | SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#include "pixeon/field.h"
#include <string.h>
#include "fishing.inc"

/* Keep the species silhouette recognizable while varying the fins, face and markings.
 * Integer arithmetic makes the score portable between boards. */
px_fish_t px_fish(uint8_t id, uint32_t seed)
{
    if (px_new_catch(id)) return catch_traits(id, seed);
    px_fish_t f = {0};
    /* A species owns its silhouette. Individual fins, expression and spots
     * still follow the seed encoded in each card. */
    f.body = id % 64;
    f.variant = seed & 1u;
    f.eye = (seed >> 8) % 10;
    f.mark = (seed >> 16) % 8;
    f.feature = (seed >> 25) % 6;
    unsigned roll = (seed * 2654435761u) >> 16;
    f.stars = roll < 1000 ? 5 : roll < 4800 ? 4 : roll < 15000 ? 3 : roll < 35000 ? 2 : 1;
    unsigned base = 28 + id * 11 + (id * 77) % 250;
    f.size = base * (55 + (seed >> 3) % 85 + f.stars * 9) / 100;
    /* Preserve original record weights independently of sprite selection. */
    unsigned bulk = (id * 7 + id / 24) % 12;
    f.grams = 1 + (uint64_t)f.size * f.size * f.size * (8 + bulk) / 1000000;
    return f;
}
size_t px_find_encode(const px_find_t *a, uint8_t *p)
{
    p[0] = a->kind;
    p[1] = a->id;
    p[2] = a->place;
    p[3] = a->nickname;
    for (int i = 0; i < 4; i++) {
        p[4 + i] = (uint8_t)(a->seed >> (8 * i));
    }
    p[8] = a->day;
    p[9] = a->day >> 8;
    p[10] = a->streak;
    p[11] = a->streak >> 8;
    return 12;
}
bool px_find_decode(const uint8_t *p, size_t n, px_find_t *out)
{
    if (n != 12 || p[2] >= 6 || p[3] >= 12) {
        return false;
    }
    /* An index is local to its kind. Legacy catches retain all six spots. */
    if (p[0] == FIELD_FISH) {
        if (p[1] >= 64 && (!px_new_catch(p[1]) || p[2] >= PX_WATERS ||
                           (p[1] != PX_BOOT && px_catch_water(p[1]) != p[2]))) {
            return false;
        }
    } else if (p[0] != FIELD_GIFT || p[1] < 64 || p[1] >= FIELD_COUNT) {
        return false;
    }
    px_find_t a = {p[0], p[1], p[2], p[3], 0, p[8] + 256 * p[9], p[10] + 256 * p[11]};
    for (int i = 0; i < 4; i++) {
        a.seed |= (uint32_t)p[4 + i] << (8 * i);
    }
    if (!a.seed) {
        return false;
    }
    if (out) {
        *out = a;
    }
    return true;
}
static bool dimensions(int side, int count, int speed, int bounce)
{
    return (side == 32 || side == 64) && count >= 1 && count <= 16 && speed >= 1 && speed <= 10 &&
           bounce <= 1;
}
/* Delta against the preceding frame, in packed bytes. High bit means skip
 * unchanged bytes. Literal runs carry replacement bytes, never pointers. */
size_t px_film_encode(const px_film_t *f, uint8_t *out, size_t cap)
{
    if (!dimensions(f->side, f->n, f->speed, f->bounce) || cap < 5) {
        return 0;
    }
    out[0] = FIELD_FLIP;
    out[1] = f->side;
    out[2] = f->n;
    out[3] = f->speed;
    out[4] = f->bounce;
    size_t n = 5;
    int width = f->side * f->side / 4;
    for (int k = 0; k < f->n; k++) {
        const uint8_t *s = f->frame[k], *old = k ? f->frame[k - 1] : NULL;
        for (int i = 0; i < width;) {
            int j = i;
            bool skip = s[i] == (old ? old[i] : 0);
            while (j < width && j - i < 128 && (s[j] == (old ? old[j] : 0)) == skip) {
                j++;
            }
            if (n + 1 + (skip ? 0 : j - i) > cap) {
                return 0;
            }
            out[n++] = (skip ? 128 : 0) | (j - i - 1);
            if (!skip) {
                memcpy(out + n, s + i, j - i);
                n += j - i;
            }
            i = j;
        }
    }
    return n;
}
bool px_film_decode(const uint8_t *d, size_t len, px_film_t *f)
{
    if (len < 5 || d[0] != FIELD_FLIP || !dimensions(d[1], d[2], d[3], d[4])) {
        return false;
    }
    int width = d[1] * d[1] / 4;
    if (f) {
        memset(f, 0, sizeof *f);
        f->side = d[1];
        f->n = d[2];
        f->speed = d[3];
        f->bounce = d[4];
    }
    size_t n = 5;
    for (int k = 0; k < d[2]; k++) {
        if (k && f) {
            memcpy(f->frame[k], f->frame[k - 1], width);
        }
        for (int i = 0; i < width;) {
            if (n >= len) {
                return false;
            }
            int tag = d[n++], count = 1 + (tag & 127);
            if (i + count > width) {
                return false;
            }
            if (!(tag & 128)) {
                if (n + count > len) {
                    return false;
                }
                if (f) {
                    memcpy(f->frame[k] + i, d + n, count);
                }
                n += count;
            }
            i += count;
        }
    }
    return n == len;
}
bool px_field_valid(const uint8_t *data, size_t len)
{
    return len && len <= FIELD_MAX &&
           (data[0] == FIELD_FLIP ? px_film_decode(data, len, NULL) : px_find_decode(data, len, NULL));
}
