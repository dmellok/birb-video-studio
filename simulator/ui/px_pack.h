/*
 * The art pack: pictures and large fonts kept outside the firmware (ASSETS.md, tools/make_pack.py).
 * The firmware reads it in place; the simulator loads the file. Without a pack the app still runs:
 * pictures are blank, Chinese falls back to nothing and Big City is closed.
 */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define PX_PACK_HEAD 32
extern const uint8_t px_pack_want[8];          /* the id of the pack this build was made with */

/* The pack's length if these first PX_PACK_HEAD bytes begin a pack with this id that fits in cap, else 0. */
size_t px_pack_fits(const uint8_t *head, const uint8_t id[8], size_t cap);
/* Use this pack from now on (it must stay where it is), or none with NULL. False if it is not the wanted one. */
bool px_pack_use(const uint8_t *base, size_t cap);
bool px_pack_ok(void);
const uint8_t *px_pack_find(const char *name, size_t *len);

static inline uint32_t px_rd16(const uint8_t *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8; }
static inline uint32_t px_rd32(const uint8_t *p) { return px_rd16(p) | px_rd16(p + 2) << 16; }
