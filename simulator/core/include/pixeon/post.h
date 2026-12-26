/* Birb Post v1. The public card contains only catalogue numbers. */
#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

enum {
    BP_PLUME, BP_HAT, BP_EYES, BP_NECK, BP_COAT, BP_PACK, BP_ITEM, BP_FLAG, BP_POSE,
    BP_SLOTS, BP_HOPS = 8, BP_ALBUM = 16, BP_WORDS = 60, BP_PLACES = 254,
    BP_REACTIONS = 6, BP_BYTES = 15 + BP_HOPS * 3
};
typedef struct { uint8_t place, phrase, reaction; } bp_stop_t;
typedef struct {
    uint16_t look[BP_SLOTS]; /* 0 means empty except for plumage and pose */
    uint8_t scene, phrase, place, count;
    bp_stop_t stops[BP_HOPS];
} bp_card_t;
typedef struct {
    uint32_t version, serial;
    bp_card_t draft, flight, visitor, album[BP_ALBUM];
    uint16_t visits[BP_PLACES+1], souvenirs;
    uint8_t n, active, incoming, joined;
    uint32_t receipt;
    char ticket[37];
} bp_book_t;
extern const uint16_t bp_max[BP_SLOTS];
void bp_init(bp_book_t *book);
bool bp_valid(const bp_card_t *c);
bool bp_book_valid(const bp_book_t *b);
size_t bp_encode(const bp_card_t *card, uint8_t out[BP_BYTES]);
bool bp_decode(bp_card_t *card, const uint8_t *src, size_t size);
bool bp_stamp(bp_card_t *card, bp_stop_t add);
bool bp_launch(bp_book_t *b);
bool bp_visit(bp_book_t *b, const bp_card_t *c);
bool bp_pass(bp_book_t *b, bp_stop_t add);
bool bp_return(bp_book_t *b, const bp_card_t *completed);
bool bp_demo_hop(bp_book_t *b, uint32_t roll);
void bp_demo_guest(bp_book_t *b, uint32_t roll);
unsigned bp_places(const bp_book_t *b);
