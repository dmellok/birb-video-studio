/* Copyright 2026 Kayden D'Mello. SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0 */
#include "pixeon/post.h"
#include <string.h>

const uint16_t bp_max[BP_SLOTS] = {11,68,20,20,24,12,40,274,13};

void bp_init(bp_book_t *b)
{
    memset(b, 0, sizeof *b);
    b->version = 1;
    b->draft = (bp_card_t){.look={0,9,0,0,1,1,0,6,1}};
}

static bool good_stop(bp_stop_t s)
{
    return s.place <= BP_PLACES && s.phrase < BP_WORDS && s.reaction < BP_REACTIONS;
}
bool bp_valid(const bp_card_t *c)
{
    if (!c || c->scene >= 12 || c->phrase >= BP_WORDS || c->place > BP_PLACES ||
        c->count > BP_HOPS || (c->look[BP_ITEM] && c->look[BP_FLAG])) return false;
    for (unsigned i=0; i<BP_SLOTS; ++i) if (c->look[i] > bp_max[i]) return false;
    for (unsigned i=0; i<c->count; ++i) if (!good_stop(c->stops[i])) return false;
    return true;
}
bool bp_book_valid(const bp_book_t *b)
{
    if (!b || b->version != 1 || b->n > BP_ALBUM || b->joined > 1 || b->active > 1 || b->incoming > 1 ||
        !bp_valid(&b->draft) || b->draft.count || !bp_valid(&b->flight) ||
        !bp_valid(&b->visitor) || (b->incoming && b->visitor.count >= BP_HOPS)) return false;
    for (unsigned j=0; j<b->n; j++) if (!bp_valid(&b->album[j])) return false;
    return true;
}
size_t bp_encode(const bp_card_t *c, uint8_t out[BP_BYTES])
{
    if (!bp_valid(c) || !out) return 0;
    size_t n=0;
    out[n++]=1; out[n++]=c->scene; out[n++]=c->phrase; out[n++]=c->place;
    for (unsigned i=0; i<BP_SLOTS; i++) {
        out[n++]=(uint8_t)c->look[i];
        if (i==BP_FLAG) out[n++]=(uint8_t)(c->look[i]>>8);
    }
    out[n++]=c->count;
    for (unsigned j=0; j<c->count; j++) {
        out[n++]=c->stops[j].place;
        out[n++]=c->stops[j].phrase;
        out[n++]=c->stops[j].reaction;
    }
    return n;
}
bool bp_decode(bp_card_t *out, const uint8_t *p, size_t n)
{
    if (!out || !p || n<15 || n>BP_BYTES || p[0]!=1 || n!=15u+3u*p[14]) return false;
    bp_card_t c={.scene=p[1],.phrase=p[2],.place=p[3],.count=p[14]};
    int k=4;
    for (int i=0; i<BP_SLOTS; ++i) {
        c.look[i]=p[k++];
        if (i==BP_FLAG) c.look[i]|=(uint16_t)p[k++]<<8;
    }
    for (unsigned i=0; i<c.count; ++i) c.stops[i]=(bp_stop_t){p[15+3*i],p[16+3*i],p[17+3*i]};
    if (!bp_valid(&c)) return false;
    *out=c;
    return true;
}
bool bp_stamp(bp_card_t *c, bp_stop_t s)
{
    if (!bp_valid(c) || c->count==BP_HOPS || !good_stop(s)) return false;
    c->stops[c->count++]=s;
    return true;
}
static void collect(bp_book_t *b, const bp_card_t *c, bool returning)
{
    b->souvenirs |= 1u << c->scene;
    /* Count other birds only. We supplied the origin on a return and
     * the last stamp when forwarding a visitor. */
    for (unsigned j=returning?1:0; j<c->count+(unsigned)returning; j++) {
        unsigned place=j ? c->stops[j-1].place : c->place;
        if (place && b->visits[place]<65535) b->visits[place]++;
    }
}
unsigned bp_places(const bp_book_t *b)
{
    unsigned n=0;
    for (unsigned i=1; i<=BP_PLACES; ++i) n+=b->visits[i]!=0;
    return n;
}
bool bp_launch(bp_book_t *b)
{
    if (b->active || !bp_valid(&b->draft) || b->draft.count) return false;
    b->flight=b->draft;
    b->active=1;
    return true;
}
bool bp_visit(bp_book_t *b, const bp_card_t *c)
{
    if (b->incoming || !bp_valid(c) || c->count>=BP_HOPS) return false;
    b->visitor=*c;
    b->incoming=1;
    return true;
}
bool bp_pass(bp_book_t *b, bp_stop_t s)
{
    if (!b->incoming || !bp_stamp(&b->visitor,s)) return false;
    collect(b,&b->visitor,false);
    b->incoming=0;
    return true;
}
bool bp_return(bp_book_t *b, const bp_card_t *c)
{
    uint8_t sent[BP_BYTES],back[BP_BYTES];
    if (!b->active || !bp_encode(&b->flight,sent) || !bp_encode(c,back) ||
        memcmp(sent,back,14) || c->count < b->flight.count ||
        memcmp(sent+15,back+15,3*b->flight.count)) return false;
    bp_card_t copy=*c;
    if (b->n<BP_ALBUM) b->n++;
    memmove(b->album+1,b->album,(b->n-1)*sizeof copy);
    b->album[0]=copy;
    collect(b,&copy,true);
    b->active=0;
    b->serial++;
    return true;
}
/* Explicit local rehearsal only. No use of the room or radio stack. */
bool bp_demo_hop(bp_book_t *b, uint32_t roll)
{
    if (!b->active || b->flight.count>=BP_HOPS) return false;
    bp_card_t *c=&b->flight;
    unsigned place=1+roll%BP_PLACES;
    for (unsigned t=0;t<BP_PLACES;t++) {
        bool seen=place==c->place;
        for (unsigned j=0;j<c->count;j++) seen|=place==c->stops[j].place;
        if (!seen) break;
        place=1+place%BP_PLACES;
    }
    return bp_stamp(c,(bp_stop_t){place,(roll>>8)%BP_WORDS,(roll>>18)%BP_REACTIONS});
}
void bp_demo_guest(bp_book_t *b, uint32_t roll)
{
    unsigned place=1+roll%BP_PLACES;
    bp_card_t c={.place=place,.scene=(roll>>8)%12,.phrase=(roll>>16)%BP_WORDS,
        .look={roll%12,1+(roll>>10)%68,0,0,(roll>>5)%25,0,0,20+place,1}};
    bp_visit(b,&c);
}
