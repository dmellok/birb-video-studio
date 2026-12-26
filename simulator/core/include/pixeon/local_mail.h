/* Local only. One envelope precedes the normal direct MSG. The Nest
 * receives the routing tag key, never an encryption or acknowledgement key.
 * The recipient ID isn't sent over the air. Try only current roster entries. */
#pragma once
#include "pixeon/crypto.h"
#include <stdbool.h>
#include <string.h>

enum { PX_MAIL_MAGIC=0xd6, PX_MAIL_PAIRS=120 }; /* 16 choose 2 */
typedef struct {
    uint8_t magic, version, nonce[12], origin[8], sender[32+PX_SEAL_TAG];
    uint8_t sealed[PX_KEY+PX_SEAL_TAG];
} px_mail_offer_t;

static inline bool px_mail_key(const uint8_t priv[32],const uint8_t pub[32],
                               const uint8_t channel[32],uint8_t out[32])
{
    static const char label[]="birb.chat/local-mail/1";
    uint8_t shared[32];
    if(px_x25519_shared(priv,pub,shared)!=0)return false;
    px_hkdf(channel,32,shared,32,label,sizeof label-1,out,32);
    memset(shared,0,sizeof shared);
    return true;
}

/* Only the two endpoints can derive this room. Never use a routing
 * envelope's tag key as a message or receipt key. */
static inline void px_nest_chat_keys(const uint8_t mail[32],px_room_keys_t *keys)
{
    static const char context[]="birb.chat/nest-chat/1";
    uint8_t secret[32];
    px_hmac(mail,32,context,sizeof context-1,secret);
    px_room_keys(secret,keys);
    memset(secret,0,sizeof secret);
}

/* Keep long-lived public keys out of a passive listener's view. Only
 * linked Birbs can cause the Nest to do a public-key operation. */
static inline void px_mail_wrap_key(const uint8_t channel[32],uint8_t out[32]){
    static const char label[]="birb.chat/local-mail/header/1";
    px_hmac(channel,32,label,sizeof label-1,out);
}
static inline bool px_mail_sender(const px_mail_offer_t *f,const uint8_t channel[32],uint8_t pub[32]){
    uint8_t key[32];
    px_mail_wrap_key(channel,key);
    return f->magic==PX_MAIL_MAGIC && f->version==1 &&
        !px_open(key,f->nonce,f,offsetof(px_mail_offer_t,sender),f->sender,sizeof f->sender,pub);
}

/* Header and origin are authenticated. A fresh nonce is required per offer. */
static inline void px_mail_seal(px_mail_offer_t *f,const uint8_t key[32],
                                const uint8_t channel[32],const uint8_t pub[32],
                                const uint8_t recipient[8],const uint8_t tag[32])
{
    uint8_t pair[32];
    f->magic=PX_MAIL_MAGIC; f->version=1;
    px_mail_wrap_key(channel,pair);
    px_seal(pair,f->nonce,f,offsetof(px_mail_offer_t,sender),pub,32,f->sender);
    px_hmac(key,32,recipient,8,pair);
    px_seal(pair,f->nonce,f,offsetof(px_mail_offer_t,sealed),tag,32,f->sealed);
    memset(pair,0,sizeof pair);
}
static inline bool px_mail_open(const px_mail_offer_t *f,const uint8_t key[32],
                                const uint8_t recipient[8],uint8_t tag[32])
{
    uint8_t pair[32];
    px_hmac(key,32,recipient,8,pair);
    bool ok=f->magic==PX_MAIL_MAGIC && f->version==1 &&
        !px_open(pair,f->nonce,f,offsetof(px_mail_offer_t,sealed),f->sealed,sizeof f->sealed,tag);
    memset(pair,0,sizeof pair);
    return ok;
}
