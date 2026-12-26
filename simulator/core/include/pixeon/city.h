#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "pixeon/crypto.h"

/* Separate, request-only radio service. Never an ordinary chat/link frame.
 * All fields are bytes. The outer transaction ID and each packet nonce are
 * independent. The Nest also supplies a one-use challenge before any action. */
enum { BC_OPT_IN=1, BC_JOIN, BC_LEAVE, BC_READ, BC_PUBLISH, BC_REPORT, BC_HIDE,
       BC_LOBBY, BC_OFFER, BC_ACCEPT, BC_MOVE, BC_CANCEL, BC_QUIT, BC_SYNC };
enum { BC_SIZE=120, BC_TEXT=96, BC_MAGIC=0xc7, BC_HELLO=1, BC_CHALLENGE, BC_REQUEST, BC_RESULT };
/* Byte 3 is a watch flag only for reads. BC_MOVE still uses both argument bytes.
 * A watching lobby includes the offer/game ID and the last observed move count. */
enum { BC_WATCH=1 };
static inline bool bc_read_only(uint8_t op){return op==BC_READ||op==BC_LOBBY;}
static inline bool bc_watching(const uint8_t *data){return bc_read_only(data[0])&&data[3]==BC_WATCH;}
typedef struct { uint8_t challenge[12], data[BC_SIZE], charge_band; /* radio only, zero opts out */ } bc_body;
typedef struct {
    uint8_t tag, phase, birb[32], nest[8], ticket[12], nonce[12];
    uint8_t payload[sizeof(bc_body)+PX_SEAL_TAG];
} bc_frame;
_Static_assert(sizeof(bc_frame)<=244,"City exchange fits a radio frame");

static inline bool bc_derive(const uint8_t priv[32],const uint8_t other[32],
                             const uint8_t channel[32],uint8_t key[32]){
    uint8_t shared[32];
    if(px_x25519_shared(priv,other,shared)!=0)return false;
    static const char info[]="birb.chat/city/radio/1";
    px_hkdf(channel,32,shared,32,info,sizeof info-1,key,32);
    memset(shared,0,sizeof shared);
    return true;
}
static inline void bc_pack(bc_frame *f,uint8_t type,const bc_body *body,const uint8_t key[32],const uint8_t random[12]){
    f->phase=type;
    f->tag=BC_MAGIC;
    memcpy(f->nonce,random,12);
    px_seal(key,f->nonce,f,offsetof(bc_frame,payload),(const uint8_t *)body,sizeof *body,f->payload);
}
static inline bool bc_unpack(const bc_frame *f,bc_body *body,const uint8_t key[32]){
    return f->tag==BC_MAGIC && !px_open(key,f->nonce,f,offsetof(bc_frame,payload),f->payload,sizeof f->payload,(uint8_t *)body);
}
static inline uint32_t bc_id(const uint8_t *d){
    return (uint32_t)d[4] | ((uint32_t)d[5]<<8) | ((uint32_t)d[6]<<16) | ((uint32_t)d[7]<<24);
}
static inline void bc_set_id(uint8_t *d,uint32_t id){
    for(int i=0;i<4;i++)d[4+i]=(uint8_t)(id>>(8*i));
}
