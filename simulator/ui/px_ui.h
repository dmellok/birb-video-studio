/*
 * birb.chat UI: System 7 styled screens on LVGL. Board independent: everything
 * about the display comes from a px_profile_t.
 */
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "lvgl.h"
#include "pixeon/card.h"
#include "pixeon/game.h"
#include "pixeon/sound.h"

typedef enum { PX_ROLE_HANDHELD, PX_ROLE_VIEWER } px_role_t;

/* What the UI needs to know about a board's display and input. */
typedef struct {
    const char *name;
    uint16_t    width, height;   /* pixels, as the user holds it */
    uint8_t     scale;           /* panel pixels per System 7 pixel */
    uint8_t     grey_levels;     /* 4, or 2 for a 1-bit panel (greys are dithered) */
    bool        touch;
    bool        fast_partial;    /* quick black and white partial refresh: allows animation */
    px_role_t   role;
    bool        smooth;          /* the panel takes a new picture several times a second: animation plays every frame (set at run time) */
    bool        silent;          /* no on-device audio output */
    bool        frontlight;      /* brightness slider */
    bool        tunable;         /* adjustable frontlight warmth */
} px_profile_t;
/* A board may supply a dimmer. Zero is off. */
void px_ui_on_light(bool (*set)(int percent, int warmth));
/* Retain slider positions in steps of ten across naps. Timer wakes stay dark. */
typedef struct { uint8_t brightness, warmth; } px_light_memory_t;
void px_ui_light_memory(px_light_memory_t *memory, bool waking_user);

extern const px_profile_t PX_PROFILE_STICKY;      /* Seeed reTerminal Sticky, 480x800, 4 greys */
extern const px_profile_t PX_PROFILE_PAPERMONO;   /* M5Stack PaperMono, 480x800, 4 greys */
extern const px_profile_t PX_PROFILE_X4PRO;       /* Xteink X4 Pro, 480x800, 4 greys */
extern const px_profile_t PX_PROFILE_M5PAPER;     /* M5Stack M5Paper, 540x960, 4 of its 16 greys */
extern const px_profile_t PX_PROFILE_E1003;
extern const px_profile_t PX_PROFILE_E1001;       /* Seeed reTerminal E1001 viewer, 800x480, 4 greys */

enum { PX_MSG_PLAIN, PX_MSG_QUEUED, PX_MSG_DELIVERED, PX_MSG_FAILED, PX_MSG_HELD };
enum { PX_COMPOSE_NONE, PX_COMPOSE_PAD, PX_COMPOSE_EMOJI, PX_COMPOSE_KEYS, PX_COMPOSE_TUNE, PX_COMPOSE_PLAY };   /* what is open under the messages */

/* ---- model (sample data for now; the protocol core will feed this) ---- */
enum { PX_ROOM_PUBLIC, PX_ROOM_GROUP, PX_ROOM_DIRECT };
#define PX_NAME_MAX 12
#define PX_MSGS_MAX 32
#define PX_ROOMS_MAX 8
/* Each registered group also has a separate one-to-one Nest thread. */
#define PX_ROOMS_TOTAL (PX_ROOMS_MAX + PX_ROOMS_MAX - 2)
#define PX_PEERS_MAX 8

typedef struct {
    bool       sent_cue;       /* retransmissions stay quiet */
    bool       own, sys;
    bool       covered;         /* from someone not yet accepted: shown under a cover until they are accepted */
    uint8_t    status;          /* PX_MSG_*: own messages only */
    uint32_t   handle;          /* the link layer's handle for an own message, 0 if none */
    char       name[PX_NAME_MAX + 1];
    uint16_t   face;            /* 15 bits of the sender's key id */
    char       note[48];        /* text of a "joined"/"left" notice when sys is set */
    px_card_t *card;            /* heap, NULL for a notice */
    uint8_t    origin[8];         /* stable across replays of this card */
    bool       has_origin;
    bool       saved;           /* already written to the device's message store */
} px_msg_t;

/* Preserve the original wire card in storage, including its fallback for older readers. */
static inline const char *px_msg_text(const px_msg_t *msg)
{
    const char *reply = px_card_bot_reply(msg->card, msg->name);
    return reply ? reply : msg->card->text;
}

typedef struct {
    char     name[24];
    uint8_t  kind;
    uint8_t  here;              /* people with it open */
    uint8_t  unread;
    uint16_t face;              /* direct chats: the other device */
    uint8_t contact_id[8];   /* direct room identity in RAM, independent of name and avatar */
    uint8_t nest_id[8];      /* issuing Nest, never inferred from the room name */
    bool nest_link, nest_direct;
    px_msg_t msgs[PX_MSGS_MAX];
    int      msg_count;
    uint32_t sequence;           /* changes even when the bounded log is full */
} px_room_t;

typedef struct {
    char name[PX_NAME_MAX + 1];
    uint16_t face;
    uint8_t key_id[8];
    uint64_t heard_ms;
    uint8_t open_slot;           /* 1-based room index from the latest beacon */
    bool asking;                /* a direct chat was asked for and not yet answered */
    bool wants;                 /* they asked for one, and wait for Accept or Decline */
} px_peer_t;

/* A game this birb is part of, or has been asked into. It is played in a room, by moves sent there. */
#define PX_GAMES_MAX 4
enum {
    PX_PLAY_WAITING,            /* this birb asked, and nobody has joined yet */
    PX_PLAY_INVITED,            /* someone asked: waits for Join or Decline */
    PX_PLAY_ON,
    PX_PLAY_OVER,
};
typedef struct {
    uint32_t  session;
    uint8_t   kind;             /* PX_GAME_* */
    uint8_t   state;            /* PX_PLAY_* */
    uint8_t   seat;             /* this birb's: 0 for whoever asked */
    uint8_t   next_seq;         /* the number the next move must carry */
    bool      gave_up;          /* over because a player left; `leaver` is their seat */
    uint8_t   leaver;
    bool      fresh;            /* the other player did something the user has not looked at yet */
    int       room;
    char      other[PX_NAME_MAX + 1];   /* the other player, "" until someone joins */
    uint16_t  other_face;
    px_four_t four;
    px_move_t last;             /* this birb's newest move, kept so it can be sent again */
    bool      acked;            /* the other player has said they have it */
    uint8_t   resent;           /* how often it has gone out again */
    uint32_t  resend_at;        /* when it next should, on whatever clock does the sending; 0 for not yet set */
} px_game_t;

typedef struct {
    char      name[PX_NAME_MAX + 1];
    uint16_t  face;
    uint8_t   outfit[6];
    px_game_t games[PX_GAMES_MAX];
    int       game_count;
    uint32_t  retired_games[2 * PX_GAMES_MAX];  /* don't reopen a dropped session on a late invite */
    px_room_t rooms[PX_ROOMS_TOTAL];
    int       room_count;
    px_peer_t peers[PX_PEERS_MAX];
    int       peer_count;
    px_peer_t nests[4];       /* separate from direct contacts */
    int       nest_count;
    px_sound_settings_t sound;
    bool      visible;          /* "Show me as nearby" */
    uint32_t  hidden_apps;      /* local launcher shortcuts only */
    bool      hide_chat_avatars; /* local only, default to showing portraits */
    bool      bold_text;        /* "Text: Bold" */
    uint8_t   lang;             /* interface language, an index into px_lang.h */
    char      wifi[33];         /* this birb's own Wi-Fi network, "" for none */
    uint8_t   wifi_state;       /* how the last visit to it went: PX_WIFI_* */
    char      wifi_found[8][33];   /* networks in range, strongest first, for the Wi-Fi screen */
    uint8_t   wifi_found_count;
    bool      wifi_looking;     /* a search for networks is running */
    bool      stats;            /* "Share stats": counts go with the daily check-in */
    uint8_t   update;           /* PX_UPDATE_*: how the last check for new firmware went */
    char      update_latest[16];   /* the newer version, when one was found */
    uint8_t   city_hat;        /* local wardrobe, zero for bare head */
    uint8_t   lock_after;       /* PX_LOCK_*: how long it lies untouched and still before it locks */
    uint8_t   lock_pic;         /* PX_LOCKPIC_* */
    bool      lock_name;        /* the lock screen says whose birb this is */
    px_card_t *lock_card;       /* "My drawing": a page, heap, NULL until one is saved */
} px_model_t;

enum { PX_LOCK_30S, PX_LOCK_1MIN, PX_LOCK_5MIN, PX_LOCK_NEVER, PX_LOCK_CHOICES };
enum { PX_LOCKPIC_BIRB, PX_LOCKPIC_MINE, PX_LOCKPIC_CHOICES };

/* In the order of the firmware's px_update_state_t (update.h). */
enum { PX_UPD_NEVER, PX_UPD_CHECKING, PX_UPD_CURRENT, PX_UPD_AVAILABLE, PX_UPD_DOWNLOADING, PX_UPD_INSTALLED, PX_UPD_FAILED };
enum { PX_WIFI_QUIET, PX_WIFI_JOINING, PX_WIFI_NOT_FOUND, PX_WIFI_BAD_PASSWORD, PX_WIFI_NO_JOIN, PX_WIFI_NO_SERVER, PX_WIFI_OK, PX_WIFI_UPDATING };

px_model_t *px_model(void);
void px_model_seed(void);                         /* fills the model with the mockup's sample chat */
void px_model_start(const char *name, uint16_t face);   /* a real device: its name, and the standing public rooms, empty */
int px_peer_index(const uint8_t id[8]);
int px_direct_room(const uint8_t id[8]);
bool px_peer_seen(const uint8_t id[8], const char *name, int room, uint64_t now);
bool px_peer_expire(uint64_t now);
px_msg_t *px_model_add_msg(px_room_t *room);      /* drops the oldest when full */
int px_regular_count(void);
int px_model_add_nest_chat(const char *name);
int px_model_add_room(const char *name, int kind);   /* the new room's index, or -1 when the list is full */
void px_model_drop_msg(px_room_t *room, int index);  /* takes one message out */
void px_model_forget(void);                       /* takes every message out of every room */

/* Games. Each of these changes the model and, where a move has to go out, fills `out` and returns true
 * (px_game_invite returns the new game, or NULL when the list is full of games still going). */
px_game_t *px_game_invite(int room, uint8_t kind, uint32_t session, px_move_t *out);
bool px_game_join(px_game_t *g, px_move_t *out);
bool px_game_play(px_game_t *g, int move, px_move_t *out);
bool px_game_leave(px_game_t *g, px_move_t *out);   /* give up, take back an invitation, or decline one; the game may be gone afterwards */
void px_game_drop(px_game_t *g);                    /* forget a finished game */
bool px_game_my_turn(const px_game_t *g);
/* A move from another birb arrived in a room. Returns PX_HEARD_* bits: the model changed, and/or `reply`
 * was filled with something to send back (that the move was seen, or this birb's newer move again). */
enum { PX_HEARD_CHANGED = 1, PX_HEARD_REPLY = 2 };
int px_game_heard(int room, const char *name, uint16_t face, const px_move_t *m, px_move_t *reply);

/* ---- screens ---- */
enum { PX_TAB_CHATS, PX_TAB_PEOPLE, PX_TAB_MENU, PX_TAB_PLAY };   /* in the bar, Play sits before Menu */

void px_ui_init(const px_profile_t *profile);     /* call after the display exists */
bool px_ui_nest_status(const char *host,const char *ip,unsigned peers,unsigned held,bool linked);
void px_ui_nest_info(void);
void px_ui_nest_sender(bool (*cb)(int,const char *));
void px_ui_nest_key(int key);
void px_ui_show_home(int tab);
int px_ui_charge_percent(void);
void px_ui_battery_percent(int percent);   /* measured charge only, -1 if unavailable */
void px_ui_battery(int bars);   /* 0 to 4, or -1 when no reading is available */
void px_ui_open_chat(int room_index, int compose);  /* PX_COMPOSE_* */
void px_ui_show_splash(void);                     /* start-up picture; any other screen replaces it */
void px_ui_show_setup(const char *network, const char *address);   /* where a board without touch serves its set-up page */
void px_ui_show_sleep(void);                      /* left on the glass while asleep */
/* The lock screen: the chosen picture, whose birb it is, and how many messages wait. A tap takes it away
 * and shows what was underneath. While it is up nothing else on the screen changes. */
void px_ui_sleep_memory(uint8_t *scene); /* optional retained byte across quiet wakes */
void px_ui_show_lock(void);
void px_ui_restore_lock(void);   /* Silent rebuild after deep sleep, already locked. */
bool px_ui_locked(void);
/* A saved permission is displayed with a short label. Firmware owns identity and storage. */
enum { PX_ASK, PX_TRUST, PX_NETWORK, PX_BLOCK, PX_RULES = 6 };
typedef struct { char name[13], suffix[9]; unsigned mode; uint8_t id[8]; } px_nest_rule_t;
void px_ui_rules(const px_nest_rule_t *rules, bool (*change)(int index, unsigned mode));
int px_ui_config_choice(void);
bool px_ui_config_idle(void);
bool px_ui_welcoming(void);
void px_ui_welcome(bool (*finish)(const char *name, bool stats));

enum { PX_SETUP_WAIT, PX_SETUP_COMPARE, PX_SETUP_ACTIVE, PX_SETUP_TRUST, PX_SETUP_DONE, PX_SETUP_END, PX_SETUP_KEY, PX_SETUP_REMEMBERED, PX_SETUP_PIN, PX_SETUP_JOINED, PX_SETUP_PAIRING, PX_SETUP_LINK_INFO };
bool px_ui_registering(void);
bool px_ui_take_pin(uint8_t id[8], char pin[7]);
bool px_ui_config_open(void);
void px_ui_config_state(int phase, const char *nest, const char *detail);
bool px_ui_config_accepted(void);
bool px_ui_config_direct(void);
void px_ui_unlock(void);                          /* as a tap on the lock screen does */
uint32_t px_ui_lock_after_ms(void);               /* the "Lock after" choice, 0 for never (a viewer never locks) */
void px_ui_on_lock_drawing(void (*cb)(const px_card_t *page));   /* a lock screen drawing was saved: it is already in the model */
/* A tune should be heard: one somebody sent was tapped, or the composer wants a note or the whole tune played. */
/* NULL song stops studio playback. Only editor previews can loop. */
void px_ui_on_launch(void (*cb)(unsigned));
void px_ui_on_studio(void (*cb)(const px_song_t *, bool));
void px_ui_show_field(int app);
void px_ui_fishing_motion(bool available);
bool px_ui_fishing_active(void);
void px_ui_fishing_sample(const int mg[3]);
void px_ui_city_transport(const char *(*nest)(int),bool (*submit)(int,const uint8_t*));
void px_ui_city_reply(const uint8_t *data);
void px_ui_city_restore(int index,unsigned rooms,const char *alias);
#ifdef PX_PACK_FILE
void px_ui_test_city(void); /* Legacy scene coverage without a launcher. */
#endif
int px_ui_field_tight(void);                       /* phrases drawn so far that were wider than their place */
const char *px_ui_field_word(const char *english); /* a field app phrase in the language in use */
void px_ui_field_seed(uint32_t seed);
void px_ui_field_store(size_t (*fn)(int,void*,size_t,bool));
void px_ui_show_studio(int room_index);
/* Three local slots. Only a confirmed Save writes storage. */
void px_ui_studio_store(bool (*io)(int slot,px_song_t *song,bool write));
void px_ui_on_tune(void (*cb)(const uint8_t *notes, int count, int tempo));
void px_ui_show_page(int room_index);             /* the whiteboard: a full-screen drawing, to send to that room (-1: only for the lock screen) */
void px_ui_text_input(const char *utf8);          /* typed text from a keyboard */
/* Called when the user sends: the message is already in the model as queued. Set msg->handle. */
void px_ui_on_profile(bool (*save)(const char *name, const uint8_t outfit[6]));
void px_ui_on_send(void (*cb)(int room_index, px_msg_t *msg));
void px_ui_on_sound(void (*cb)(int id));
void px_ui_on_open(void (*cb)(int room_index));   /* the room on screen changed (-1 for none) */
void px_ui_show_join(void);                       /* "Join a room": type a name, get a public room */
void px_ui_on_join(void (*cb)(int room_index));   /* the user joined a room: it is already in the model */
bool px_ui_people_open(void);
void px_ui_on_person(void (*cb)(int peer_index));    /* a person without a direct chat yet was tapped in People */
/* A person asking for a direct chat was answered. Accepted: returns the room of the chat to open, or -1. */
void px_ui_on_request(int (*cb)(int peer_index, bool accept));
/* A covered message was answered. Accepted: everything from that face is already uncovered, and the person
 * should be remembered. Declined: the message is already out of the model, and should not come back at the next start. */
void px_ui_on_cover(void (*cb)(uint16_t face, bool accept));
/* A move of this birb's has to go out to a room. It is already applied to the model. */
void px_ui_on_move(void (*cb)(int room_index, const px_move_t *move));
void px_ui_show_game(int game_index);             /* a game's own screen */
int  px_ui_open_game(void);                       /* index of the game on screen, or -1 */
void px_ui_on_clear(void (*cb)(void));            /* "Clear all chats" was confirmed: the model is already empty */
void px_ui_show_wifi(void);                       /* this birb's own Wi-Fi: its name, then its password */
void px_ui_on_wifi(void (*cb)(const char *ssid, const char *pass));   /* saved; an empty ssid means forget it */
void px_ui_on_update(void (*cb)(void));           /* "Check for updates" was tapped: check in now and install what is found; the model's update fields follow */
void px_ui_on_wifi_look(void (*cb)(void));        /* the Wi-Fi screen opened: look for networks, fill the model, then px_ui_refresh */
void px_ui_refresh(void);                         /* the model was changed from outside: redraw the current screen */
int  px_ui_open_room(void);                       /* index of the room on screen, or -1 */
void px_ui_backspace(void);

/* Test access. Dump: one line for the screen, then one per visible text ("TXT x y w h "text"") and
 * per tappable object ("TAP x y w h "name" kind-or-on"); a tappable object is named by its text,
 * else by its picture's id. Find: centre of the nth (from 0) tappable object whose name contains `name`. */
typedef void (*px_ui_dump_fn)(const char *line, void *ctx);
void px_ui_dump(px_ui_dump_fn out, void *ctx);
bool px_ui_find(const char *name, int nth, int *x, int *y);
const px_profile_t *px_ui_profile(void);

/* Optional closed Birb Post pilot. NULL transport keeps Play entirely local. */
typedef bool (*px_post_submit_t)(const char *action, const char *json);
void px_ui_post_transport(px_post_submit_t send);
void px_ui_post_reply(int status, const uint8_t *bytes, size_t len);

/* Opt-in filming. Only available when a local controller has been registered. */
void px_ui_on_film(void (*cb)(bool start));
void px_ui_film_state(bool running, const char *status, const char *key);
bool px_ui_film_safe(void);
bool px_ui_film_page(void);
