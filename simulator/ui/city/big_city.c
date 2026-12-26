/* Copyright 2026 Kayden D'Mello. SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0 */
#include "big_city.h"
#include <stddef.h>
#include <string.h>
#include "../px_pack.h"
typedef struct { uint16_t w, h, frames; const uint8_t *table; } Tile;
typedef struct { int place,x,y,flip; } Actor;
typedef struct { int place,x,y,w,h; } Hit;
enum {BC_TOWN,BC_PORTRAITS,BC_GUESTS,BC_HATS,BC_CITY_16,BC_CITY_32,BC_PASTRY,BC_BOAT,BC_TILES};
#include "big_city_tables.inc"

/* The pictures are in the art pack, each row run-length packed (tools/make_pack.py). Drawing
 * goes along rows, so the last few rows unpacked are kept. */
static const uint8_t *city;
static size_t city_len;
static Tile tiles[BC_TILES];
static struct { const uint8_t *from; uint8_t px[BC_WIDTH]; } rows[4];
static unsigned row_next;

void bc_pack(const uint8_t *data, size_t len)
{
    city = NULL;
    memset(rows, 0, sizeof rows);
    memset(tiles, 0, sizeof tiles);
    if (!data || len < 4 + 12 * BC_TILES || px_rd16(data) < BC_TILES) return;
    for (int i = 0; i < BC_TILES; i++) {
        const uint8_t *t = data + 4 + 12 * i;
        size_t table = px_rd32(t + 8), n = (size_t)px_rd16(t + 2) * px_rd16(t + 4);
        if (px_rd16(t) > BC_WIDTH || table > len || 4 * (n + 1) > len - table) return;
        tiles[i] = (Tile){ (uint16_t)px_rd16(t), (uint16_t)px_rd16(t + 2), (uint16_t)px_rd16(t + 4), data + table };
    }
    city = data;
    city_len = len;
}

int bc_ready(void) { return city != NULL; }

static const uint8_t *row_of(const Tile *t, unsigned frame, int y)
{
    const uint8_t *e = t->table + 4 * ((size_t)frame * t->h + (size_t)y);
    size_t from = px_rd32(e), to = px_rd32(e + 4);
    if (from > to || to > city_len) return NULL;
    for (unsigned i = 0; i < 4; i++) if (rows[i].from == city + from) return rows[i].px;
    unsigned slot = row_next++ % 4, x = 0;
    for (const uint8_t *p = city + from; p < city + to; p++)
        for (unsigned run = (*p >> 4) + 1; run && x < BC_WIDTH; run--) rows[slot].px[x++] = *p & 15;
    if (x < t->w) memset(rows[slot].px + x, 0, t->w - x);
    rows[slot].from = city + from;
    return rows[slot].px;
}

static int sample(const Tile *t, unsigned frame, int x, int y, int mono)
{
    if (!city || (unsigned)x>=t->w || (unsigned)y>=t->h || frame>=t->frames) return -1;
    const uint8_t *row=row_of(t,frame,y);
    uint8_t code=row ? row[x] : 0;
    if (!code) return -1;
    return mono ? ((code&4)?255:0) : (code&3)*85;
}

/* A single perch per neighbourhood, two callers per time of day. */
static const int perch[3][2]={{174,201},{184,280},{86,175}};
int bc_guest(const bc_view_t *v)
{
    return BC_GUEST + (v->night?6:0) + 2*v->district + (v->guest[v->district]&1);
}

int bc_hit(const bc_view_t *v,int x,int y)
{
    int district=v->district;
    if ((unsigned)district>=BC_DISTRICTS) return -1;
    if ((unsigned)(x-perch[district][0])<40 && (unsigned)(y-perch[district][1])<40)
        return bc_guest(v);
    for (int i=0;i<4;i++) {
        const Actor *a=&actors[district][i];
        if ((unsigned)(x-a->x+3)<46 && (unsigned)(y-a->y+5)<48) return a->place;
    }
    for (int i=0;i<3;i++) {
        const Hit *r=&hits[district][i];
        if ((unsigned)(x-r->x)<(unsigned)r->w && (unsigned)(y-r->y)<(unsigned)r->h)
            return r->place==BC_HATS_SHOP ? BC_PLAYER : r->place;
    }
    return -1;
}

int bc_district(int place)
{
    for (int d=0;d<BC_DISTRICTS;d++)
        for (int j=0;j<3;j++) if (actors[d][j].place==place) return d;
    return 0;
}

const char *bc_name(int hat)
{
    return hat>0 && hat<=BC_HAT_COUNT ? hat_names[hat-1] : "";
}

int bc_hat(int hat,int x,int y,int mono)
{
    return hat>0 && hat<=BC_HAT_COUNT ? sample(tiles+BC_HATS,hat-1,x,y,mono) : -1;
}

int bc_portrait(int place,unsigned frame,int hat,int x,int y,int mono)
{
    if (place>=BC_GUEST && place<BC_GUEST+BC_GUEST_COUNT)
        return sample(tiles+BC_GUESTS,(place-BC_GUEST)*8+frame%8,x,y,mono);
    if ((unsigned)place>BC_PLAYER || (unsigned)x>=40 || (unsigned)y>=40) return -1;
    frame%=8;
    if (place==BC_PLAYER && hat) {
        int ink=bc_hat(hat,x-mount[frame][0],y-mount[frame][1],mono);
        if (ink>=0) return ink;
    }
    return sample(tiles+BC_PORTRAITS,place*8+frame,x,y,mono);
}

void bc_line(uint8_t *row,int y,const bc_view_t *v,int mono)
{
    if (!row || !v || (unsigned)y>=BC_HEIGHT || (unsigned)v->district>=BC_DISTRICTS) return;
    int d=v->district;
    for (int x=0;x<BC_WIDTH;x++) row[x]=(uint8_t)sample(tiles+BC_TOWN,2*d+!!v->night,x,y,mono);
    for (int j=0;j<4;j++) {
        const Actor *a=&actors[d][j];
        if ((unsigned)(y-a->y)>=40) continue;
        for (int u=0;u<40;u++) {
            int ink=bc_portrait(a->place,a->place==BC_HATS_SHOP?v->frame:0,v->hat,
                                a->flip?39-u:u,y-a->y,mono);
            if (ink>=0) row[a->x+u]=(uint8_t)ink;
        }
    }
    int gy=y-perch[d][1];
    if ((unsigned)gy<40) for (int u=0;u<40;u++) {
        int ink=bc_portrait(bc_guest(v),0,0,d==2?u:39-u,gy,mono);
        if (ink>=0) row[perch[d][0]+u]=(uint8_t)ink;
    }
    if (d==1) return;
    const Tile *t=tiles+(d==0 ? BC_PASTRY : BC_BOAT);
    int x=d==0 ? 153 : 109, sy=y-(d==0 ? 165 : 137);
    if ((unsigned)sy>=t->h) return;
    for (int u=0;u<t->w;u++) {
        int ink=sample(t,v->frame%8,u,sy,mono);
        if (ink>=0) row[x+u]=(uint8_t)ink;
    }
}
int bc_icon(int size,int x,int y,int mono)
{
    if (size!=16 && size!=32) return -1;
    return sample(tiles+(size==16 ? BC_CITY_16 : BC_CITY_32),0,x,y,mono);
}
