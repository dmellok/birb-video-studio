/* Copyright 2026 Kayden D'Mello. SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0 */
#pragma once
#include <stdint.h>
enum { BC_WIDTH=240, BC_HEIGHT=346, BC_DISTRICTS=3, BC_RESIDENTS=9, BC_PLAYER=9, BC_GUEST=10, BC_GUEST_COUNT=12, BC_HAT_COUNT=64 };
typedef enum { BC_POST, BC_ARCADE, BC_CAFE, BC_HATS_SHOP, BC_PIER, BC_SQUARE, BC_LIGHT, BC_BAKERY, BC_BEACH } bc_place_t;
typedef struct { unsigned frame; int night, district, hat; uint8_t guest[3]; } bc_view_t;
/* False until the art pack with the city's pictures is in use. */
int bc_ready(void);
int bc_guest(const bc_view_t *v);
int bc_hit(const bc_view_t *v,int x,int y);
int bc_district(int place);
void bc_line(uint8_t *row,int y,const bc_view_t *view,int mono);
/* Hats are one-based. Zero is bare, and no hat is part of a network identity. */
const char *bc_name(int hat);
int bc_hat(int id,int x,int y,int mono);
int bc_portrait(int place,unsigned frame,int hat,int x,int y,int mono);
int bc_icon(int size,int x,int y,int mono);
