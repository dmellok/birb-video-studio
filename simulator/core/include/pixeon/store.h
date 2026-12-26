/*
 * A small log kept in flash, for the messages a birb should still have after a restart.
 *
 * Records are appended into 4 KiB sectors used as a ring: when the ring is full the oldest
 * sector is erased and reused, so the oldest records fall off the end. A record never spans
 * two sectors. Each sector starts with a mark and a number that counts up, which is how the
 * order is found again at start. A record carries a check, so one cut short by losing power is
 * seen and ignored, and the rest of its sector is left unused.
 *
 * Nothing here knows what a record means, or which flash it is on: the caller gives the three
 * operations. Flash is assumed to behave like NOR: erased bytes read 0xFF and can be written once.
 */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define PX_STORE_SECTOR      4096
#define PX_STORE_RECORD_MAX  (PX_STORE_SECTOR - 12)

typedef struct {
    void *ctx;
    bool (*read)(void *ctx, uint32_t at, void *out, size_t n);
    bool (*write)(void *ctx, uint32_t at, const void *in, size_t n);
    bool (*erase)(void *ctx, uint32_t sector);              /* one sector, by its number */
} px_store_io_t;

typedef struct {
    px_store_io_t io;
    uint32_t sectors;        /* in the ring; at least 2 */
    uint32_t head;           /* the sector being written */
    uint32_t at;             /* where in it the next record goes */
    uint32_t number;         /* the head sector's number */
    bool     open;
} px_store_t;

typedef void (*px_store_each_fn)(void *ctx, const uint8_t *record, size_t n);

bool px_store_open(px_store_t *s, const px_store_io_t *io, uint32_t sectors);
void px_store_replay(px_store_t *s, px_store_each_fn fn, void *ctx);      /* every record, oldest first */
bool px_store_append(px_store_t *s, const uint8_t *record, size_t n);     /* false if it is too long or the flash refused */
bool px_store_clear(px_store_t *s);                                       /* erase everything */
