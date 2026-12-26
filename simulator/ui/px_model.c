#include "px_ui.h"
#include "px_lang.h"
#include "px_ui_ram.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const px_profile_t PX_PROFILE_STICKY    = { "reTerminal Sticky", 480, 800, 2, 4, true,  true,  PX_ROLE_HANDHELD, .smooth=false };
const px_profile_t PX_PROFILE_PAPERMONO = { "M5Stack PaperMono", 480, 800, 2, 4, true,  true,  PX_ROLE_HANDHELD, .frontlight=true };
const px_profile_t PX_PROFILE_X4PRO     = { "Xteink X4 Pro",     480, 800, 2, 4, true,  false, PX_ROLE_HANDHELD, .silent=true, .frontlight=true, .tunable=true };
const px_profile_t PX_PROFILE_M5PAPER   = { "M5Stack M5Paper",   540, 960, 2, 4, true,  true,  PX_ROLE_HANDHELD, .smooth=false };
const px_profile_t PX_PROFILE_E1003     = { "reTerminal E1003",  936, 702, 2, 4, true, false, PX_ROLE_VIEWER, .smooth=false };
const px_profile_t PX_PROFILE_E1001     = { "reTerminal E1001",  800, 480, 2, 4, false, false, PX_ROLE_VIEWER, .smooth=false };

static PX_UI_BSS px_model_t model;
px_model_t *px_model(void) { return &model; }

int px_peer_index(const uint8_t id[8])
{
    for (int i=0; i<model.peer_count; i++)
        if (!memcmp(model.peers[i].key_id,id,8)) return i;
    return -1;
}

int px_direct_room(const uint8_t id[8])
{
    for (int i=0; i<model.room_count; i++)
        if (model.rooms[i].kind==PX_ROOM_DIRECT && !memcmp(model.rooms[i].contact_id,id,8)) return i;
    return -1;
}

static void peer_room(px_peer_t *p, int slot)
{
    if (p->open_slot && model.rooms[p->open_slot-1].here) model.rooms[p->open_slot-1].here--;
    p->open_slot=slot;
    if (slot) model.rooms[slot-1].here++;
}

bool px_peer_seen(const uint8_t id[8], const char *name, int room, uint64_t now)
{
    int i=px_peer_index(id);
    bool fresh=i<0;
    if (fresh) {
        if (model.peer_count>=PX_PEERS_MAX) return false;
        i=model.peer_count++;
        model.peers[i]=(px_peer_t){.face=((id[0]<<8)|id[1])&0x7fff};
        memcpy(model.peers[i].key_id,id,8);
    }
    px_peer_t *p=&model.peers[i];
    int slot=0;
    if (room>=0 && room<model.room_count &&
        (model.rooms[room].kind!=PX_ROOM_DIRECT || room==px_direct_room(id))) slot=room+1;
    bool changed=fresh || strcmp(p->name,name) || p->open_slot!=slot;
    p->heard_ms=now;
    snprintf(p->name,sizeof p->name,"%s",name);
    if (p->open_slot!=slot) peer_room(p,slot);
    return changed;
}

/* Beacons normally arrive every 8.2 seconds. Allow several misses. Keep
 * requests answerable even when the other party has stopped advertising. */
bool px_peer_expire(uint64_t now)
{
    bool changed=false;
    for (int i=model.peer_count-1;i>=0;i--) {
        px_peer_t *p=&model.peers[i];
        if (now-p->heard_ms<35000) continue;
        if (p->open_slot) { peer_room(p,0); changed=true; }
        if (p->wants || p->asking) continue;
        model.peer_count--;
        memmove(p,p+1,(model.peer_count-i)*sizeof *p);
        model.peers[model.peer_count]=(px_peer_t){0};
        changed=true;
    }
    return changed;
}

/* Once the conversation moves on, keep the invitation in Play without
 * pinning it over the latest chat or bringing the banner back after typing. */
static void quiet_invites(const px_room_t *r)
{
    for (int i = 0; i < model.game_count; i++) {
        px_game_t *g = &model.games[i];
        if (g->state == PX_PLAY_INVITED && &model.rooms[g->room] == r) g->fresh = false;
    }
}

px_msg_t *px_model_add_msg(px_room_t *r)
{
    quiet_invites(r);
    if (r->msg_count == PX_MSGS_MAX) {
        free(r->msgs[0].card);
        memmove(&r->msgs[0], &r->msgs[1], sizeof(px_msg_t) * (PX_MSGS_MAX - 1));
        r->msg_count--;
    }
    r->sequence++;
    px_msg_t *m = &r->msgs[r->msg_count++];
    memset(m, 0, sizeof *m);
    return m;
}

void px_model_drop_msg(px_room_t *r, int index)
{
    if (index < 0 || index >= r->msg_count) return;
    free(r->msgs[index].card);
    memmove(&r->msgs[index], &r->msgs[index + 1], sizeof(px_msg_t) * (size_t)(r->msg_count - index - 1));
    r->msg_count--;
    r->sequence++;
}

void px_model_forget(void)
{
    for (int i = 0; i < model.room_count; i++) {
        px_room_t *r = &model.rooms[i];
        for (int k = 0; k < r->msg_count; k++) free(r->msgs[k].card);
        quiet_invites(r);
        r->msg_count = 0;
        r->unread = 0;
        r->sequence++;
    }
}

static px_room_t *room(const char *name, int kind, int here, int unread, uint16_t face)
{
    px_room_t *r = &model.rooms[model.room_count++];
    memset(r, 0, sizeof *r);
    strncpy(r->name, name, sizeof r->name - 1);
    r->kind = (uint8_t)kind; r->here = (uint8_t)here; r->unread = (uint8_t)unread; r->face = face;
    return r;
}

int px_regular_count(void)
{
    int n=0;
    for(int i=0;i<model.room_count;i++) if(!model.rooms[i].nest_direct)n++;
    return n;
}

int px_model_add_nest_chat(const char *name)
{
    if(model.room_count>=PX_ROOMS_TOTAL || model.room_count-px_regular_count()>=PX_ROOMS_TOTAL-PX_ROOMS_MAX)return -1;
    room(name,PX_ROOM_DIRECT,0,0,0)->nest_direct=true;
    return model.room_count-1;
}

int px_model_add_room(const char *name, int kind)
{
    if (px_regular_count() >= PX_ROOMS_MAX || model.room_count >= PX_ROOMS_TOTAL) return -1;
    room(name, kind, 0, 0, 0);
    return model.room_count - 1;
}

static px_msg_t *msg(px_room_t *r, bool own, const char *name, uint16_t face, const char *text)
{
    px_msg_t *m = px_model_add_msg(r);
    m->own = own; m->face = face;
    strncpy(m->name, name, PX_NAME_MAX);
    m->card = calloc(1, sizeof(px_card_t));
    px_card_clear(m->card);
    if (text) px_card_set_text(m->card, text);
    return m;
}

static void notice(px_room_t *r, const char *text)
{
    px_msg_t *m = px_model_add_msg(r);
    m->sys = true;
    strncpy(m->note, text, sizeof m->note - 1);
}

/* The mockup's seeded smile card (PROTOCOL.md 1.7). */
static const uint8_t SMILE[] = {
    0x04,0x33,0x9e,0x3c,0x20,0xff,0x07,0xfe,0x08,0xfd,0x06,0xfb,0x06,0xfa,0x05,0xfa,0x03,0xf8,0x02,0xf9,0x01,0xf9,0xff,0xf8,0xfe,0xfa,0xfd,
    0xfa,0xfb,0xfb,0xfa,0xfd,0xfa,0xfe,0xf8,0xff,0xf9,0x01,0xf9,0x02,0xf8,0x03,0xfa,0x05,0xfa,0x06,0xfb,0x06,0xfd,0x08,0xfe,0x07,0xff,0x07,
    0x01,0x08,0x02,0x06,0x03,0x06,0x05,0x05,0x06,0x03,0x06,0x02,0x08,0x01,0x07,0x33,0x6a,0x30,0x00,0x33,0x86,0x30,0x00,0x31,0x64,0x44,0x0a,
    0x04,0x04,0x04,0x03,0x04,0x03,0x04,0x01,0x04,0x01,0x04,0xff,0x04,0xff,0x04,0xfd,0x04,0xfd,0x04,0xfc,0x00,
};

void px_model_start(const char *name, uint16_t face)
{
    memset(&model, 0, sizeof model);
    strncpy(model.name, name, PX_NAME_MAX);
    model.face = face;
    model.sound = (px_sound_settings_t)PX_SOUND_DEFAULTS;
    model.visible = true;
    model.stats = true;
    model.lock_after = PX_LOCK_1MIN;
    model.lock_name = true;
    room("Public", PX_ROOM_PUBLIC, 0, 0, 0);
    room("#birb", PX_ROOM_PUBLIC, 0, 0, 0);
}

void px_model_seed(void)
{
    const uint16_t me = 0x5a2d, paper = 0x31c6, wren = 0x6b13;
    memset(&model, 0, sizeof model);
    strcpy(model.name, "turtle-01");
    model.face = me;
    model.sound = (px_sound_settings_t)PX_SOUND_DEFAULTS;
    model.visible = true;
    model.stats = true;
    model.lock_after = PX_LOCK_1MIN;
    model.lock_name = true;

    px_room_t *pub = room("Public", PX_ROOM_PUBLIC, 1, 0, 0);
    px_msg_t *m = msg(pub, true, "turtle-01", me, NULL);
    px_card_decode(SMILE, sizeof SMILE, m->card);
    notice(pub, "paper-02 joined");
    msg(pub, false, "paper-02", paper, "gday from the PaperMono");

    px_room_t *fam = room("Family", PX_ROOM_GROUP, 0, 2, 0);
    msg(fam, false, "wren-07", wren, "dinner at 6?");
    msg(fam, false, "wren-07", wren, "bring the good pens");

    room("#melbourne", PX_ROOM_PUBLIC, 0, 0, 0);
    px_room_t *eink = room("#eink", PX_ROOM_PUBLIC, 0, 1, 0);
    m = msg(eink, false, "finch-11", 0x1e94, "anyone tried the fast refresh?");
    m->covered = true;                                    /* a stranger: stays under the cover until accepted */

    px_room_t *dm = room("paper-02", PX_ROOM_DIRECT, 0, 0, paper);
    msg(dm, true, "turtle-01", me, "did the smile arrive?")->status = PX_MSG_DELIVERED;
    msg(dm, false, "paper-02", paper, "\xEE\x80\x80");          /* U+E000, the "love" pigeon on its own */
    msg(dm, false, "paper-02", paper, "it did \xEE\x80\x98 see you at 6");

    strcpy(model.peers[0].name, "paper-02");
    model.peers[0].face = paper;
    model.peers[0].key_id[0] = dm->contact_id[0] = 1;
    model.peer_count = 1;
}

/* ---- games ---- */

static px_game_t *game_by_session(uint32_t session)
{
    for (int i = 0; i < model.game_count; i++) if (model.games[i].session == session) return &model.games[i];
    return NULL;
}

static bool retired(uint32_t session)
{
    for (size_t i=0; i<sizeof model.retired_games / sizeof model.retired_games[0]; i++)
        if (model.retired_games[i]==session) return true;
    return false;
}

void px_game_drop(px_game_t *g)
{
    int i = (int)(g - model.games);
    if (i < 0 || i >= model.game_count) return;
    memmove(model.retired_games+1, model.retired_games, sizeof model.retired_games - sizeof(uint32_t));
    model.retired_games[0] = g->session;
    memmove(g, g + 1, (size_t)(model.game_count - i - 1) * sizeof *g);
    model.game_count--;
}

/* A free place in the list. When it is full a finished game goes first, then an unanswered invitation. */
static px_game_t *game_slot(void)
{
    if (model.game_count == PX_GAMES_MAX) {
        int out = -1;
        for (int i = 0; i < model.game_count && out < 0; i++) if (model.games[i].state == PX_PLAY_OVER) out = i;
        for (int i = 0; i < model.game_count && out < 0; i++) if (model.games[i].state == PX_PLAY_INVITED) out = i;
        if (out < 0) return NULL;
        px_game_drop(&model.games[out]);
    }
    px_game_t *g = &model.games[model.game_count++];
    memset(g, 0, sizeof *g);
    return g;
}

/* A line in the game's room, so the chat shows what happened in it. */
static void game_notice(const px_game_t *g, px_str_t what, bool named)
{
    if (g->room < 0 || g->room >= model.room_count) return;
    px_msg_t *n = px_model_add_msg(&model.rooms[g->room]);
    char line[40];
    n->sys = true;
    if (named) snprintf(line, sizeof line, px_tr(what), g->other);
    else snprintf(line, sizeof line, "%s", px_tr(what));
    int len = snprintf(n->note, sizeof n->note, "%s: %s", px_game_title(g->kind), line);
    if (len >= (int)sizeof n->note) {                      /* cut short: not in the middle of a letter */
        len = (int)sizeof n->note - 1;
        while (len > 0 && ((uint8_t)n->note[len] & 0xC0) == 0x80) len--;
        n->note[len] = 0;
    }
}

static void game_over(px_game_t *g)
{
    g->state = PX_PLAY_OVER;
    if (px_game_shared(g->kind)) game_notice(g, g->gave_up || g->four.state==PX_FOUR_DRAWN ? S_TEAM_ENDED : S_TEAM_DONE, false);
    else if (g->gave_up) game_notice(g, g->leaver == g->seat ? S_YOU_GAVE_UP : S_GAVE_UP, g->leaver != g->seat);
    else if (g->four.state == PX_FOUR_DRAWN) game_notice(g, S_DRAWN, false);
    else game_notice(g, g->four.winner == g->seat ? S_YOU_WON : S_THEY_WON, g->four.winner != g->seat);
}

/* This birb's next move, numbered and remembered until the other player says they have it. */
static void move_out(px_game_t *g, uint8_t what, px_move_t *out)
{
    memset(out, 0, sizeof *out);
    out->game = g->kind;
    out->what = what;
    out->session = g->session;
    out->seq = g->next_seq;
}

static void keep_move(px_game_t *g, const px_move_t *out)
{
    g->last = *out;
    g->acked = false;
    g->resent = 0;
    g->resend_at = 0;
}

static int seen(const px_game_t *g, uint8_t seq, px_move_t *reply)
{
    memset(reply, 0, sizeof *reply);
    reply->game = g->kind;
    reply->what = PX_MOVE_SEEN;
    reply->session = g->session;
    reply->seq = seq;
    return PX_HEARD_REPLY;
}

bool px_game_my_turn(const px_game_t *g)
{
    return g->state == PX_PLAY_ON && g->four.state == PX_FOUR_OPEN && g->four.turn == g->seat && g->other[0]
        && (g->acked || g->last.what != PX_MOVE_PLAY);
}

px_game_t *px_game_invite(int room, uint8_t kind, uint32_t session, px_move_t *out)
{
    if (room < 0 || room >= model.room_count || !px_game_known(kind) || retired(session) || game_by_session(session)) return NULL;
    px_game_t *g = game_slot();
    if (!g) return NULL;
    g->session = session;
    g->kind = kind;
    px_board_reset(&g->four, kind, session);
    g->room = room;
    g->state = PX_PLAY_WAITING;
    quiet_invites(&model.rooms[room]);
    move_out(g, PX_MOVE_INVITE, out);
    g->next_seq = 1;
    keep_move(g, out);
    return g;
}

bool px_game_join(px_game_t *g, px_move_t *out)
{
    if (g->state != PX_PLAY_INVITED) return false;
    move_out(g, PX_MOVE_JOIN, out);
    g->next_seq = 2;
    g->state = PX_PLAY_ON;                                 /* whoever asked plays first, and says then who they are playing */
    g->fresh = false;
    keep_move(g, out);
    return true;
}

bool px_game_play(px_game_t *g, int move, px_move_t *out)
{
    if (!px_game_my_turn(g) || !px_board_play(&g->four, g->kind, g->seat, move)) return false;
    move_out(g, PX_MOVE_PLAY, out);
    out->data[0] = (uint8_t)move;
    out->len = 1;
    if (g->kind == PX_GAME_CHESS) out->data[out->len++] = (uint8_t)(move >> 8);
    if (out->seq == 2) {                                   /* the first move names the birb that got the other seat */
        out->data[out->len++] = (uint8_t)(g->other_face >> 8);
        out->data[out->len++] = (uint8_t)g->other_face;
    }
    g->next_seq++;
    keep_move(g, out);
    if (g->four.state != PX_FOUR_OPEN) game_over(g);
    return true;
}

bool px_game_leave(px_game_t *g, px_move_t *out)
{
    if (g->state == PX_PLAY_INVITED || g->state == PX_PLAY_OVER) {
        /* Only a direct invitation has a single possible recipient. */
        bool decline = g->state == PX_PLAY_INVITED && model.rooms[g->room].kind == PX_ROOM_DIRECT;
        if (decline) move_out(g, PX_MOVE_QUIT, out);
        px_game_drop(g);
        return decline;
    }
    move_out(g, PX_MOVE_QUIT, out);
    if (g->state == PX_PLAY_WAITING) { px_game_drop(g); return true; }
    g->gave_up = true;
    g->leaver = g->seat;
    keep_move(g, out);
    game_over(g);
    return true;
}

int px_game_heard(int room, const char *name, uint16_t face, const px_move_t *m, px_move_t *reply)
{
    px_game_t *g = game_by_session(m->session);
    if (face == model.face || !px_game_known(m->game)) return 0;
    if (m->what != PX_MOVE_PLAY && m->len != 0) return 0;
    int bytes = m->game == PX_GAME_CHESS ? 2 : 1;
    if (m->what == PX_MOVE_PLAY && (m->seq < 2 || m->len != bytes + (m->seq == 2 ? 2 : 0))) return 0;
    if (m->what == PX_MOVE_INVITE) {
        if (g || retired(m->session) || m->seq != 0 || room < 0 || room >= model.room_count || !(g = game_slot())) return 0;
        g->session = m->session;
        g->kind = m->game;
        px_board_reset(&g->four, m->game, m->session);
        g->room = room;
        g->state = PX_PLAY_INVITED;
        g->seat = 1;
        g->next_seq = 1;
        g->acked = true;                                   /* nothing of this birb's is out yet */
        g->other_face = face;
        strncpy(g->other, name, PX_NAME_MAX);
        game_notice(g, S_WANTS_PLAY, true);
        g->fresh = true;
        return PX_HEARD_CHANGED;
    }
    if (!g || g->room != room || g->kind != m->game) return 0;
    bool theirs = g->other[0] && face == g->other_face;
    /* Something of theirs that is already known: they may not have this birb's answer to it. */
    bool newer = theirs && g->last.game && g->last.what != PX_MOVE_INVITE && g->last.what != PX_MOVE_JOIN && g->last.seq > m->seq;
    switch (m->what) {
    case PX_MOVE_JOIN:
        if (m->seq != 1) return 0;
        if (g->state == PX_PLAY_INVITED) { px_game_drop(g); return PX_HEARD_CHANGED; }   /* someone else took the seat */
        if (g->state != PX_PLAY_WAITING) {                 /* their join again: they did not hear that it was taken */
            if (!theirs || g->seat != 0) return 0;
            if (newer) { *reply = g->last; return PX_HEARD_REPLY; }
            return seen(g, 1, reply);
        }
        g->other_face = face;
        strncpy(g->other, name, PX_NAME_MAX);
        g->state = PX_PLAY_ON;
        g->next_seq = 2;
        g->fresh = true;
        g->acked = true;                                   /* the invitation has done its work */
        return PX_HEARD_CHANGED | seen(g, 1, reply);
    case PX_MOVE_PLAY:
        if (g->state == PX_PLAY_INVITED && face == g->other_face) { px_game_drop(g); return PX_HEARD_CHANGED; }   /* it started without this birb */
        if (g->state == PX_PLAY_INVITED || !theirs || m->len < 1) return 0;
        if (m->seq < g->next_seq) {                        /* heard before */
            if (newer) { *reply = g->last; return PX_HEARD_REPLY; }
            return seen(g, m->seq, reply);
        }
        if (g->state != PX_PLAY_ON || m->seq != g->next_seq) return 0;
        if (m->seq == 2 && m->len >= 3 && (uint16_t)(m->data[bytes] << 8 | m->data[bytes+1]) != model.face) {
            px_game_drop(g);                               /* they are playing someone else who joined */
            return PX_HEARD_CHANGED;
        }
        int move = m->data[0] | (bytes == 2 ? m->data[1] << 8 : 0);
        if (!px_board_play(&g->four, g->kind, 1 - g->seat, move)) return 0;
        g->next_seq++;
        g->fresh = true;
        g->acked = true;                                   /* they could not have played without this birb's move before it */
        if (g->four.state != PX_FOUR_OPEN) game_over(g);
        return PX_HEARD_CHANGED | seen(g, m->seq, reply);
    case PX_MOVE_QUIT:
        if (g->state == PX_PLAY_WAITING && m->seq == 1 && model.rooms[room].kind == PX_ROOM_DIRECT
                && face == model.rooms[room].face) {
            px_game_drop(g);
            return PX_HEARD_CHANGED;
        }
        /* A withdrawal can cross a Join. Only the joining seat, before the
         * first move, can still be waiting for that confirmation. */
        if (g->state == PX_PLAY_ON && m->seq < 2 &&
                !(m->seq == 1 && g->seat == 1 && !g->four.moves && !g->acked)) return 0;
        if (!theirs && !(g->state == PX_PLAY_INVITED && face == g->other_face)) return 0;
        if (g->state == PX_PLAY_INVITED) { px_game_drop(g); return PX_HEARD_CHANGED; }   /* the invitation was taken back */
        if (g->state == PX_PLAY_OVER) return seen(g, m->seq, reply);
        g->gave_up = true;
        g->leaver = 1 - g->seat;
        g->fresh = true;
        g->acked = true;
        game_over(g);
        return PX_HEARD_CHANGED | seen(g, m->seq, reply);
    case PX_MOVE_SEEN:
        if (theirs && !g->acked && g->last.game && m->seq == g->last.seq) {
            g->acked = true;
            /* A capture or a first card can give this seat two moves in a row.
             * Only free our one retry slot once the first move is confirmed. */
            if (px_game_my_turn(g)) return PX_HEARD_CHANGED;
        }
        return 0;
    }
    return 0;
}
