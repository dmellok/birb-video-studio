// Copyright (c) 2026 Kayden D'Mello | SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
enum { FIELD_FISH = 1, FIELD_GIFT, FIELD_FLIP, FIELD_MAX = 3120, FIELD_COUNT = 228 };
enum {
    FIELD_FLOWER = 64,
    FIELD_CAP = 100,
    FIELD_BEETLE = 132,
    FIELD_WING = 156,
    FIELD_BUG = 176,
    FIELD_TREE = 200,
    FIELD_VISITOR = 216
};
typedef struct {
    uint8_t side, n, speed, bounce; /* speed in 100 ms ticks */
    uint8_t frame[16][1024];        /* four pixels per byte, low pair first */
} px_film_t;
typedef struct {
    uint8_t kind, id, place, nickname;
    uint32_t seed;
    uint16_t day, streak;
} px_find_t;
typedef struct {
    uint16_t size; /* tenths of cm */
    uint32_t grams;
    int stars, body, variant, eye, mark, feature;
} px_fish_t;

/* Catch IDs 0..63 remain the original field guide forever. */
enum { PX_CATCH_BASE = 128, PX_SPECIES = 33, PX_BOOT = PX_CATCH_BASE + PX_SPECIES, PX_WATERS = 5 };
static inline bool px_new_catch(int id) { return id >= PX_CATCH_BASE && id <= PX_BOOT; }
const char *px_catch_name(unsigned id);
int px_catch_water(unsigned id);
int px_catch_pick(int place, int bait, uint32_t roll);

typedef struct {
    int base[3];
    uint32_t last, quiet, fired;
    bool ready, armed;
} px_flick_t;
bool px_flick_sample(px_flick_t *f, const int mg[3], uint32_t now, bool reeling);
typedef struct {
    int tension, progress, pull, effort, rhythm, strokes;
    uint32_t changed, reeled;
} px_reel_t;
enum { PX_REEL_IDLE, PX_REEL_PULL, PX_REEL_EASE };
enum { PX_FIGHTING, PX_LANDED, PX_SNAPPED, PX_SLACK };
void px_reel_start(px_reel_t *r, unsigned id, uint32_t seed, uint32_t now);
int px_reel_move(px_reel_t *r, int action, uint32_t now);

px_fish_t px_fish(uint8_t id, uint32_t seed);
size_t px_find_encode(const px_find_t *item, uint8_t *out);
bool px_find_decode(const uint8_t *data, size_t len, px_find_t *item);
size_t px_film_encode(const px_film_t *film, uint8_t *out, size_t cap);
/* A NULL destination validates the stream without allocating a film. */
bool px_film_decode(const uint8_t *data, size_t len, px_film_t *film);
bool px_field_valid(const uint8_t *data, size_t len);
static inline int px_ink(const uint8_t *p, int i)
{
    return (p[i / 4] >> (2 * (i % 4))) & 3;
}
static inline void px_dot(uint8_t *p, int i, int ink)
{
    int shift = 2 * (i % 4);
    p[i / 4] = (p[i / 4] & ~(3 << shift)) | (ink << shift);
}
