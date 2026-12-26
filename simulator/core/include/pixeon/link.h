/*
 * birb.chat link layer: framing v2 with shared wake windows and the mailbox role
 * (PROTOCOL.md sections 3, 5 and 6).
 *
 * It is independent of the radio and of the clock. The caller supplies a way
 * to send a frame and to switch listening on and off, feeds in received frames,
 * and calls px_link_poll() when asked to. Between polls the device can sleep.
 */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "pixeon/crypto.h"

#define PX_FRAME_MAX      244     /* one BLE extended advertisement's worth */
#define PX_FRAG_MAX       229     /* sealed bytes carried by one MSG frame */
#define PX_FRAGS          15
#define PX_BODY_MAX       3397    /* largest message body */
#ifndef PX_LINK_ROOMS
#define PX_LINK_ROOMS     16
#endif
#define PX_LINK_NAME      12

/* Timing. All of these are starting points to tune on hardware. */
#define PX_PERIOD_MS      2048    /* everyone listens once per period */
#define PX_SUB_MS         256     /* extra windows while a chat is open */
#define PX_WINDOW_MS      64      /* how long a quiet window stays open */
#define PX_GUARD_MS       4       /* wake this early to cover clock error */
#define PX_LINGER_MS      150     /* a window stays open this long after traffic */
#define PX_WINDOW_MAX_MS  3000
#define PX_FRAME_GAP_MS   6       /* spacing between transmitted frames */
#define PX_SURVEY_PERIODS 64      /* listen through a whole period about this often, to find other groups */
#define PX_ACTIVE_HOLD_MS 10000   /* how long a heard "chat open" stays believed */

enum { PX_T_BEACON = 1, PX_T_MSG, PX_T_ACK, PX_T_NACK, PX_T_IDENT, PX_T_SYNC, PX_T_FETCH, PX_T_HELD,
       PX_T_STATUS };       /* a handheld's battery report for a nest (PROTOCOL.md 6.8); the link layer itself ignores it */
enum { PX_BEACON_VISIBLE = 1, PX_BEACON_VIEWER = 2, PX_BEACON_MAILBOX = 4, PX_BEACON_REGISTER = 8 };
enum { PX_SYNC_ACTIVE = 1, PX_SYNC_ANCHOR = 2 };
enum { PX_HELD_RECEIPT = 1 };

typedef enum { PX_LINK_HANDHELD, PX_LINK_VIEWER, PX_LINK_MAILBOX } px_link_role_t;
typedef enum { PX_LINK_PUBLIC, PX_LINK_GROUP, PX_LINK_DIRECT } px_link_kind_t;

/* What happened to a message you sent. */
typedef enum {
    PX_SEND_QUEUED,       /* waiting for the next window */
    PX_SEND_SENT,         /* all fragments submitted to the transport */
    PX_SEND_HELD,         /* at least one mailbox reported a complete copy */
    PX_SEND_DELIVERED,    /* direct chat: the other device acknowledged it */
    PX_SEND_FAILED,       /* direct chat: no acknowledgement after all retries */
} px_send_state_t;

typedef struct {
    void *ctx;
    void (*radio_send)(void *ctx, const uint8_t *frame, size_t n);
    void (*radio_listen)(void *ctx, bool on);
    void (*random)(void *ctx, uint8_t *out, size_t n);
    /* A message arrived and was authentic. `body` is only valid during the call. */
    void (*on_message)(void *ctx, int room, const uint8_t key_id[8], const char *name,
                       uint8_t kind, const uint8_t *body, size_t n);
    void (*on_send_state)(void *ctx, uint32_t handle, px_send_state_t state);
    /* A named device was heard. `room` is the joined room it has open, or -1. */
    void (*on_peer)(void *ctx, const uint8_t key_id[8], const char *name, uint8_t beacon_flags, int room);
    /* Someone sent their public key, to this device or to everyone (PROTOCOL.md 3.8). key_id is
     * worked out from the key here, so it is the identity that key really has. */
    void (*on_ident)(void *ctx, const uint8_t key_id[8], const uint8_t pub[32], const char *name, bool wants_reply);
} px_link_io_t;

typedef struct {
    uint32_t frames_sent, frames_heard;
    uint32_t messages_in, messages_out;
    uint32_t fetches, nacks;
    uint32_t held_messages;          /* mailbox: complete messages in the store */
    size_t   held_bytes;
    uint8_t  timing_id[4];
    bool     has_timing, anchor;
} px_link_stats_t;

typedef struct px_link px_link_t;
typedef struct { uint8_t eid[6]; uint16_t seq; } px_origin_t;
/* Call inside on_message if the application could not accept the message.
 * No receipt, duplicate mark or collection progress will be issued. */
void px_link_defer_rx(px_link_t *l);
/* After deferral, accept a successfully decoded incoming message. False
 * means another copy already won. Call under the same lock as poll. */
bool px_link_accept_rx(px_link_t *l, int room, const px_origin_t *id);
/* Most recent incoming identities, newest first. No bodies or keys. */
size_t px_link_recent(const px_link_t *l, px_origin_t *out, size_t cap);
bool px_link_tx_origin(const px_link_t *l, uint32_t handle, px_origin_t *out);
/* Restore a previously accepted incoming identity before starting the radio. */
void px_link_remember(px_link_t *l, const px_origin_t *id);

void px_link_rename(px_link_t *link, const char *name);
px_link_t *px_link_new(px_link_role_t role, const px_link_io_t *io, const uint8_t key_id[8], const char *name, uint64_t now_ms);
void px_link_free(px_link_t *l);

/* Join a room with its full keys. Returns the room index, or -1. Not for mailboxes. */
int px_link_join(px_link_t *l, const px_room_keys_t *keys, px_link_kind_t kind);
/* Mailbox: hold messages for a room, given only its tag key. Returns the room index, or -1. */
/* Reserve a non-public index without shifting the public room list.
 * Pass NULL to purge a previously assigned direct slot. */
bool px_link_private_slot(px_link_t *l,int i,const px_room_keys_t *keys);
int px_link_hold(px_link_t *l, const uint8_t k_tag[PX_KEY]);

/* Private mail uses separate, RAM-only routes. Authorise just this origin
 * after the Nest has authenticated a current member and checked both IDs. */
int px_link_direct_origin(const px_link_t *l,const uint8_t *frame,size_t len,uint8_t tag[PX_KEY]);
bool px_link_permit_mail(px_link_t *l,uint64_t now,const uint8_t sender[8],const uint8_t peer[8],
                         const uint8_t tag[PX_KEY],const uint8_t origin[8]);
void px_link_revoke_mail(px_link_t *l,const uint8_t id[8]); /* NULL for all */
void px_link_set_store(px_link_t *l, size_t max_bytes);          /* mailbox store size; default 256 KiB */
/* Moderation. Inside on_message: which message this is on the air (its sender's passing id and
 * number). A mailbox can then be told to stop holding that message; true if it was holding it.
 * Whoever already collected it keeps it. */
void px_link_rx_origin(const px_link_t *l, uint8_t eid[6], uint16_t *seq);
bool px_link_drop_held(px_link_t *l, const uint8_t eid[6], uint16_t seq);

/* Queue a message. Returns a handle for on_send_state, or 0 if it cannot be queued. */
uint32_t px_link_send(px_link_t *l, int room, uint8_t kind, const uint8_t *body, size_t n);
/* One local room card under a bot display name. The device key and beacon name stay unchanged. */
uint32_t px_link_send_bot(px_link_t *l, int room, const char *name, const uint8_t *body, size_t n);
/* The room on screen (-1 for none). While a room is open the device also listens in the short windows. */
void px_link_set_open_room(px_link_t *l, int room);
void px_link_set_registration(px_link_t *l, bool enabled);
void px_link_set_visible(px_link_t *l, bool visible);            /* "Show me as nearby" */
/* Sends this device's public key to one device (by key id), or to everyone with target NULL.
 * With want_reply the receiver is asked for theirs. Sent once, in the next window: ask again if no answer comes. */
bool px_link_ident(px_link_t *l, const uint8_t target[8], const uint8_t pub[32], bool want_reply);

/* Hand over a received frame. It may queue an answer, so call px_link_poll() straight after. */
void px_link_rx(px_link_t *l, uint64_t now_ms, const uint8_t *frame, size_t n);
/* Does whatever is due. Returns the time at which it must be called again; the device may sleep until then. */
uint64_t px_link_poll(px_link_t *l, uint64_t now_ms);
/* Start of the next main window, in this device's clock. */
uint64_t px_link_next_window(const px_link_t *l, uint64_t now_ms);
void px_link_stats(const px_link_t *l, px_link_stats_t *out);

/* A handheld that sleeps deeply between visits to its mailbox starts afresh each time. These carry
 * what it must not forget: how far it has read in each mailbox. Without them it would collect
 * everything a mailbox holds again on every visit. */
typedef struct {
    uint8_t id[4];
    uint16_t count;
    bool settled;
    uint32_t pending, probe;       /* unfinished rooms, and the subset already backing off without a reply */
    uint32_t cursor[PX_LINK_ROOMS];
} px_box_mark_t;
#define PX_LINK_BOXES 4
size_t px_link_marks(const px_link_t *l, px_box_mark_t *out, size_t cap);
/* Restore one, after the rooms are joined (in the same order as when it was taken) and before the radio starts. */
void px_link_mark(px_link_t *l, const px_box_mark_t *m);
int px_link_busy(const px_link_t *l, uint64_t now_ms, char *out, size_t cap);
/* A number that changes when the joined rooms or their order change: marks taken under another number are no use. */
uint32_t px_link_rooms_sum(const px_link_t *l);
/* True when nothing is under way: the first listen for other groups is over, nothing waits to be sent,
 * no message is partly collected and no mailbox heard lately still has a room to be asked about. */
bool px_link_quiet(const px_link_t *l, uint64_t now_ms);
