#include <ctype.h>
#include <strings.h>
/*
 * birb.chat screens: home (Chats, People, Menu) and chat.
 *
 * LVGL is used for layout, text and input. Everything else is drawn here from
 * rectangles and pixel bitmaps, because LVGL's rounded shapes are anti-aliased
 * and the panel has four grey levels with nothing to spare for soft edges.
 */
#include "px_lang.h"
#include "px_pinyin.h"
#include "px_ui.h"
#include "pixeon/city.h"
#include "px_draw.h"
#include "px_pack.h"
#include "px_art.h"
#if LV_USE_QRCODE
#include "src/libs/qrcode/qrcodegen.h"
#endif
#include "pixeon/crypto.h"
#include "pixeon/link.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    K_DECK, K_SCRIM, K_MENUBAR, K_SPEECH, K_BUTTON, K_ROW, K_BUBBLE, K_FIELD, K_SKY,
    K_SCROLL, K_ICON, K_SCENE, K_GLYPH, K_ROBOT, K_FACE, K_BAR, K_ROOFS, K_LOGO, K_SWATCH, K_NOTICE, K_PAD, K_PAPER, K_TUNE, K_CITY_MAP, K_CITY_SPRITE,
} kind_t;

/* Per-object data for the custom-drawn pieces. */
#ifndef PX_VERSION
#define PX_VERSION "simulator"
#endif

typedef struct {
    kind_t    kind;
    bool      pressed, checked;   /* either one draws the piece inverted */
    bool      own;                /* outgoing bubble or mirrored sender portrait */
    bool      ring;               /* button: the main action, drawn solid */
    bool      thin;               /* flat tile with a single-pixel frame */
    bool      flat;               /* button: no outline; a solid block when selected */
    bool      outline;            /* row: pressed shows as a frame round it, and what is inside stays as it is */
    int       icon, frame, mul;   /* art id, sheet frame (and PX_ART_SMALL), panel pixels per art pixel */
    uint16_t  face;               /* avatar key */
    int       shade;              /* swatch or start of the tray shading */
    lv_obj_t *target;             /* scroll bar: the list it controls */
    lv_obj_t *dim;                /* row: label drawn in dark grey when not inverted */
    bool      tile;              /* draw inset from the touch cell */
    bool      key;                /* button: a keyboard key, drawn lighter */
    union { uint8_t outfit[12]; char cap[12]; };            /* key: what is written on it, which the key draws itself */
    int       glyph;              /* key: a drawn symbol in place of text, as PX_IC_* plus one */
    bool      cell, rule, across;
    bool row2;                  /* a cell in a later row of choices: a line above it too */         /* row inside a group box; with a dividing line above it */
    const char *action;         /* stable accessibility/Film name for short or icon-only controls */
    int       over;               /* icon: a second picture drawn on top, as its art id plus one */
    const uint8_t *notes;         /* tune: the notes it shows */
    int       note_count;
} box_t;

enum { PLAY_NONE, PLAY_GAME, PLAY_DICE, PLAY_PAGE, PLAY_VIEW, PLAY_CITY, PLAY_STUDIO, PLAY_FIELD, PLAY_BOARD };
static bool open_list(void);
static bool fishing_header(void);
static void header_unread(void);
static bool dressed_bird(lv_layer_t *,const uint8_t *,int,int,int,bool);
static bool draw_outfit(lv_layer_t *,const uint8_t *,int,int,int,bool,px_bird_pose_t);

static struct {
    const px_profile_t *prof;
    int        W, H;
    lv_obj_t  *bar, *body;        /* the top bar, and everything under it */
    int        tab;
    int        room;              /* open room index, -1 on home */
    int        compose;           /* PX_COMPOSE_* */
    int        emoji_tab, hello;
    uint32_t   preview_at;
    uint32_t   last_sequence, effect_start;
    int        last_status, effect, effect_index, unread, peers;
    int        log_first, log_extra, log_keep;   /* chat: first message shown; how many more than a screenful; where to stay after adding older ones */
    bool       entered;           /* first home render starts the courier */
    bool       join;              /* the "Join a room" screen is up */
    char       entry[65];         /* what has been typed there */
    int        form;              /* what that screen asks for: FORM_* */
    char       wifi_name[33];     /* the network name, while its password is being typed */
    uint8_t    wifi_heard;        /* the Wi-Fi state last seen from its screen: a failure sounds once, and only there */
    int        join_note;         /* a px_str_t to show under it, or -1 */
    bool       clear_ask;         /* Menu: "Clear all chats" was tapped and waits for its second answer */
    lv_obj_t  *back;              /* the top bar's back button, NULL on a screen with none: a swipe to the right presses it */
    int        menu;              /* zero at the root, otherwise the page title */
    lv_obj_t  *overlay;           /* splash or sleep picture */
    lv_font_t *reading;           /* large viewer messages with inline reactions */
    lv_font_t *font;              /* the text font with emoji in front of it */
    /* compose state */
    px_card_t  card;
    char       text[PX_TEXT_MAX + 1];
    int        key_layer;         /* keyboard: 0 letters, 1 numbers and signs, 2 accented letters */
    bool       key_shift, latin;
    char       syllable[7];
    unsigned   candidate_page;
    lv_obj_t  *candidate[7];
    lv_point_t key_start;
    bool       key_cancel;
    int        tool_width, shade;
    /* First segment of each new stroke, separately for card and page drafts. */
    uint8_t    undo[2][PX_SEG_MAX], undo_n[2];
    bool       stroke_active;
    int        pad_w, pad_h;
    uint8_t   *pad_shade, *pad_l8;
    lv_image_dsc_t pad_dsc;
    lv_obj_t  *pad_img, *pad_text, *field_label;
    lv_obj_t  *pen, *ink;         /* current selections while the pad is open */
    int        last_x, last_y;
    int        pad_points;        /* how many of the card's points the pad picture already shows */
    /* play */
    bool       erase_prompt;
    int        play;              /* PLAY_*: which of the Play screens is up, if any */
    bool       inbox, focus_nests;
    int        app_edit;        /* 0 launcher, -1 restore, otherwise app id + 1 */
    int        inbox_tab;
    uint32_t   invite_session;
    int        pick;              /* Play: the game being started, while the user chooses where (a PX_GAME_*, or 0) */
    bool       game_from_chat;
    uint32_t   game_session;      /* the game on screen */
    int        selected, promote_to; /* local board selection, -1 when idle */
    bool       fleet_home;
    int        seen_moves;        /* how many of its moves the screen has already shown */
    int        die;               /* dice: the face showing, 0 before the first roll */
    lv_obj_t  *die_obj;
    /* whiteboard */
    px_card_t  page;              /* the full-screen drawing in progress: kept until it is sent or cleared */
    int        page_room;         /* where it goes, -1 when it is only for the lock screen */
    bool       page_saved;        /* it was just made the lock screen picture */
    const px_card_t *view;        /* a page somebody sent, while it is shown whole */
    char       view_name[PX_NAME_MAX + 1];
    lv_obj_t  *lock_caption;
    lv_obj_t  *ink_left;          /* the bar that shows how much more can be drawn */
    /* tune composer */
    uint8_t    tune[PX_TUNE_MAX];
    int        tune_len, tune_tempo, tune_code;   /* notes so far; step length in 5 ms; the length the next note gets */
    lv_obj_t  *tune_strip, *tune_count, *duration, *tempo;
    /* lock screen */
    bool       locked;
    int        lock_unread;       /* the count it shows */
} ui = { .room = -1, .tool_width = 3, .shade = PX_SHADE_BLACK, .join_note = -1, .page_room = -1, .tune_tempo = 24 };

const px_profile_t *px_ui_profile(void) { return ui.prof; }

static void (*on_send)(int room_index, px_msg_t *msg);
static void (*on_sound)(int);
void px_ui_on_sound(void (*cb)(int)) { on_sound = cb; }
static void cue(int id)
{
    if (on_sound && px_sound_level(&px_model()->sound, id, ui.prof->role == PX_ROLE_VIEWER)) on_sound(id);
}
/* A setting was changed: let the new level be heard. */
static void audition(int id)
{
    if (on_sound && px_sound_level(&px_model()->sound, id, false)) on_sound(id | PX_SND_NOW);
}
static void (*on_tune)(const uint8_t *notes, int count, int tempo);
void px_ui_on_tune(void (*cb)(const uint8_t *, int, int)) { on_tune = cb; }
/* Sings notes, at the effects volume. */
static void hear(const uint8_t *notes, int count, int tempo)
{
    if (on_tune && count > 0 && px_sound_level(&px_model()->sound, PX_SND_TUNE, ui.prof->role == PX_ROLE_VIEWER)) on_tune(notes, count, tempo);
}
static void (*on_open)(int room_index);
void px_ui_on_send(void (*cb)(int, px_msg_t *)) { on_send = cb; }
void px_ui_on_open(void (*cb)(int)) { on_open = cb; }
int px_ui_open_room(void) { return ui.overlay ? -1 : ui.room; }

static int unread_total(void)
{
    int n = 0;
    for (int i = 0; i < px_model()->room_count; i++) n += px_model()->rooms[i].unread;
    return n;
}

void px_ui_refresh(void)
{
    if (px_ui_welcoming()) return;
    if (ui.locked && unread_total() != ui.lock_unread) px_ui_show_lock();   /* the lock screen counts what arrives */
    if (ui.overlay) return;
    header_unread();
    if (ui.join) px_ui_show_join();
    else if (ui.play >= 2) return;                         /* local tools and Big City keep their own screen during network refreshes */
    else if (ui.play == 1) px_ui_show_game(px_ui_open_game());
    else if (ui.room < 0) px_ui_show_home(ui.tab);
    else px_ui_open_chat(ui.room, ui.compose);
}

#define LH   ((int)ui.font->line_height)                   /* text line height */
#define EP   (16 * px_s > LH ? (16 * px_s - LH + 1) / 2 : 0)   /* how far an emoji sticks out above and below a line */
#define TOP  U(ui.prof->role == PX_ROLE_VIEWER ? (ui.prof->touch?38:30) : 18)     /* top bar height */

/* ------------------------------------------------------------------ */
/* custom drawing                                                      */
/* ------------------------------------------------------------------ */

/* Only one small sprite moves at once. Keep its resting picture in box_t so
 * switching screens or interrupting the motion never leaves a half-drawn bird. */
enum { WINGBEAT = PIXEON_ASSET_COUNT };
/* No frame of an animation is shown for less than this: ink needs about that long to get anywhere. */
int px_motion_floor_ms = 130;
static struct {
    lv_obj_t *obj;
    lv_timer_t *timer;
    const pixeon_cut_t *cuts;
    int id, step, count;
} motion;

static int battery_bars = -1;
static lv_obj_t *battery_icon, *status_icon;

/* Same 16-pixel cell as the other chat tools. The button keeps its full hit area. */
static void chat_reaction_icon(lv_layer_t *l,int x,int y,bool inverted)
{
    static const char pixels[16][17]={
        "                ",
        "     #####      ",
        "   ##lllll##    ",
        "  #lgggggggl#   ",
        "  #ggglllllg#   ",
        " #lgggl###ll#   ",
        " #gggl##l##g##  ",
        " #ggggggggg#ll# ",
        " #gglllgggg#####",
        " #ggggggggg#l#  ",
        " #g##gggggg##   ",
        " #ggg######     ",
        "#llggggggg#     ",
        "#llllllgggl#    ",
        " ##########     ",
        "                "
    };
    for (int i=0;i<16;i++) for (int j=0;j<16;j++) {
        char c=pixels[i][j];
        if (c==' ') continue;
        bool ink=c=='#' || (px_greys<4 && c=='g' && i==11);
        lv_color_t tone=ink ? (inverted?PX_WHITE:PX_BLACK) : (inverted?PX_BLACK:PX_WHITE);
        if (px_greys>=4 && c=='g') tone=PX_DARK;
        if (px_greys>=4 && c=='l') tone=PX_LIGHT;
        px_fill(l,x+U(j),y+U(i),x+U(j+1)-1,y+U(i+1)-1,tone);
    }
}

static void draw_cb(lv_event_t *e)
{
    lv_obj_t *o = lv_event_get_target_obj(e);
    box_t *b = lv_obj_get_user_data(o);
    lv_layer_t *l = lv_event_get_layer(e);
    lv_area_t a;
    lv_obj_get_coords(o, &a);
    bool inv = (b->pressed || b->checked) != b->ring;
    lv_color_t bg = inv ? PX_BLACK : PX_WHITE;

    switch (b->kind) {
    case K_SCRIM:
        a.y1+=b->shade;
        if(a.y1<=a.y2)px_tray_shade(l,&a);
        break;
    case K_DECK:                                                         /* dither stays behind controls, never text */
        px_shade(l, &a);
        break;
    case K_SKY:
        px_sky(l, &a);
        break;
    case K_ROOFS:
        px_roofs(l, &a);
        break;
    case K_LOGO:
        px_wordmark(l, &a);
        break;
    case K_PAPER:
        px_fill(l, a.x1, a.y1, a.x2, a.y2, PX_WHITE);
        break;
    case K_MENUBAR: {
        int rule = lv_area_get_height(&a)>TOP ? U(1) : U(2);
        px_fill(l, a.x1, a.y1, a.x2, a.y2, PX_WHITE);
        px_fill(l, a.x1, a.y2 - rule + 1, a.x2, a.y2, PX_BLACK);
        break;
    }
    case K_BAR:
        px_fill(l, a.x1, a.y1, a.x2, a.y2, PX_WHITE);
        px_fill(l, a.x1, a.y1, a.x2, a.y1 + U(2) - 1, PX_BLACK);
        break;
    case K_BUTTON:
        if (b->tile) lv_area_increase(&a, -U(1), -U(1));
        if (b->key) {                                                       /* a key cap: thin sides, a heavy foot */
            px_frame(l, &a, 2, PX_BLACK, bg);
            px_fill(l, a.x1 + U(2), a.y2 - U(2) + 1, a.x2 - U(2), a.y2 - U(1), inv ? PX_WHITE : PX_SHADOW);
            /* A key has no label object of its own: forty of those made the keyboard slow to appear. */
            if (b->glyph) {
                int gw, gh;
                px_icon_size((px_icon_t)(b->glyph - 1), 1, &gw, &gh);
                px_icon_draw(l, (px_icon_t)(b->glyph - 1), 1, a.x1 + (lv_area_get_width(&a) - gw) / 2,
                             a.y1 + (lv_area_get_height(&a) - gh) / 2, inv ? PX_WHITE : PX_BLACK);
            } else if (b->cap[0]) {
                lv_draw_label_dsc_t d;
                lv_point_t size;
                lv_draw_label_dsc_init(&d);
                d.font = lv_obj_get_style_text_font(o, LV_PART_MAIN);
                d.color = inv ? PX_WHITE : PX_BLACK;
                d.text = b->cap;
                lv_text_get_size(&size, b->cap, d.font, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE);
                lv_area_t t;
                t.x1 = a.x1 + (lv_area_get_width(&a) - size.x) / 2;
                t.y1 = a.y1 + (lv_area_get_height(&a) - size.y) / 2;
                t.x2 = t.x1 + size.x - 1;
                t.y2 = t.y1 + size.y - 1;
                lv_draw_label(l, &d, &t);
            }
        }
        else if (!b->flat && b->pressed) {
            a.x1 += U(2); a.y1 += U(2);
            px_rrect(l, &a, 3, PX_BLACK);
            lv_area_increase(&a, -U(2), -U(2));
            px_rrect(l, &a, 1, bg);
        }
        else if (b->thin) px_frame(l,&a,5,PX_BLACK,bg);
        else if (!b->flat) px_card(l, &a, 3, PX_BLACK, bg);
        else if (inv) px_rrect(l, &a, 2, PX_BLACK);
        break;
    case K_ROW:
        if (b->cell) {                                                      /* stays inside the group's rounded outline */
            if (b->rule && b->across) px_fill(l, a.x1, a.y1, a.x1 + U(1) - 1, a.y2, PX_BLACK);
            else if (b->rule) px_fill(l, a.x1, a.y1, a.x2, a.y1 + U(1) - 1, PX_BLACK);
            if (b->row2) px_fill(l, a.x1, a.y1, a.x2, a.y1 + U(1) - 1, PX_BLACK);
            lv_area_t in = { a.x1 + U(1), a.y1 + U(b->rule ? 2 : 1), a.x2 - U(1), a.y2 - U(1) };
            if (inv) px_rrect(l, &in, 2, PX_BLACK);
        } else if (inv && b->outline) {
            lv_area_t in = { a.x1 + U(1), a.y1 + U(1), a.x2 - U(1), a.y2 - U(1) };
            px_frame(l, &in, 2, PX_BLACK, PX_WHITE);
        } else if (inv) {
            px_fill(l, a.x1, a.y1, a.x2, a.y2, PX_BLACK);
        }
        break;
    case K_SPEECH:
        if (ui.prof->role == PX_ROLE_VIEWER) px_speech(l, &a, b->ring);
        else if (b->ring) px_rrect(l, &a, 5, PX_BLACK);
        else if (!b->flat) px_frame(l, &a, 5, PX_BLACK, PX_WHITE);
        break;
    case K_BUBBLE:
        px_card(l, &a, 3, PX_BLACK, PX_WHITE);
        break;
    case K_FIELD: {
        if (b->thin) {
            px_frame(l,&a,5,PX_BLACK,PX_WHITE);
            if (b->checked) {
                lv_area_increase(&a,-U(1),-U(1));
                px_frame(l,&a,4,PX_BLACK,PX_WHITE);
            }
            break;
        }                                                         /* sunk: shaded along the top and left inside */
        px_fill(l, a.x1, a.y1, a.x2, a.y2, PX_BLACK);
        px_fill(l, a.x1 + U(2), a.y1 + U(2), a.x2 - U(2), a.y2 - U(2), b->checked ? PX_WHITE : PX_SHADOW);
        px_fill(l, a.x1 + U(b->checked ? 2 : 3), a.y1 + U(b->checked ? 2 : 3), a.x2 - U(2), a.y2 - U(2), PX_WHITE);
        break;
    }
    case K_NOTICE: {
        int y = a.y1 + lv_area_get_height(&a) / 2;
        if (lv_obj_get_width(lv_obj_get_child(o, 0)) + U(40) <= lv_area_get_width(&a)) {
            px_fill(l, a.x1, y, a.x1 + U(15) - 1, y + U(1) - 1, PX_SHADOW);
            px_fill(l, a.x2 - U(15) + 1, y, a.x2, y + U(1) - 1, PX_SHADOW);
        }
        break;
    }
    case K_PAD:
        px_fill(l, a.x1, a.y1, a.x2, a.y2, PX_WHITE);
        px_fill(l, a.x1, a.y2 - U(1) + 1, a.x2, a.y2, PX_BLACK);
        break;
    case K_SWATCH: {
        static const char *const tick[] = {
            ".........##", "........###", ".......###.", "##....###..",
            "###..###...", ".######....", "..####.....", "...##......", NULL
        };
        lv_area_t s = a;
        lv_area_increase(&s, -U(1), -U(1));
        px_frame(l, &s, 2, PX_BLACK, PX_WHITE);
        lv_area_increase(&s, -U(2), -U(2));
        if (b->shade == 0) {
            px_rrect(l, &s, 1, b->checked ? PX_BLACK : PX_WHITE);
            px_art_draw(l, PIXEON_ICON_ERASER, 0, s.x1 + U(1), s.y1 + U(1), px_s, b->checked);
        } else {
            if (px_greys < 4 && b->shade != PX_SHADE_BLACK)
                px_pattern(l, &s, b->shade == PX_SHADE_DARK ? PX_PAT_DESKTOP : PX_PAT_LIGHT);
            else px_rrect(l, &s, 1, b->shade == PX_SHADE_BLACK ? PX_BLACK : b->shade == PX_SHADE_DARK ? PX_DARK : PX_LIGHT);
            if (b->checked) {
                if (px_greys < 4) {
                    lv_area_increase(&s, -U(1), -U(3));
                    px_rrect(l, &s, 1, PX_BLACK);
                    lv_area_increase(&s, U(1), U(3));
                }
                px_bits_draw(l, tick, px_s, s.x1 + U(3), s.y1 + U(5),
                             px_greys >= 4 && b->shade == PX_SHADE_LIGHT ? PX_BLACK : PX_WHITE);
            }
        }
        break;
    }
    case K_ICON: {
        int id = b->icon, frame = b->frame;
        if ((o == battery_icon || o==status_icon) && battery_bars >= 0) id += battery_bars;
        if (o == motion.obj) {
            id = motion.id;
            frame = motion.cuts[motion.step].frame;
        }
        if (id < 0) break;     /* a transient mail animation, with nothing to show at rest */
        int w, h;
        px_art_size(id, frame, &w, &h);
        int x = a.x1 + (lv_area_get_width(&a) - w * b->mul) / 2;
        int y = a.y1 + (lv_area_get_height(&a) - h * b->mul) / 2;
        bool light = lv_color_brightness(lv_obj_get_style_text_color(o, LV_PART_MAIN)) > 127;
        if(id==PIXEON_ICON_EMOJI_BUTTON && frame==PX_ART_SMALL)
            chat_reaction_icon(l,x,y,light);
        else if((id==PIXEON_ICON_NEXT_ROOM || id==PIXEON_ICON_PREVIOUS_ROOM) && !ui.join &&
           (open_list() || (ui.play==PLAY_FIELD && fishing_header()) || lv_obj_get_parent(o)==ui.back)){
            for(int j=-6;j<=6;j++){
                int dx=(3-LV_ABS(j))*(id==PIXEON_ICON_NEXT_ROOM?1:-1);
                int cx=(a.x1+a.x2)/2+U(dx),cy=(a.y1+a.y2)/2+U(j);
                px_fill(l,cx-px_s,cy,cx+2*px_s-1,cy+px_s-1,light?PX_WHITE:PX_BLACK);
            }
        }else px_art_draw(l, id, frame, x, y, b->mul, light);
        if ((o == battery_icon || o==status_icon) && battery_bars < 0) {
            static const char *const unknown[] = { ".###.", "#...#", "...#.", "..#..", ".....", "..#..", NULL };
            px_bits_draw(l, unknown, b->mul, x + 5*b->mul, y + 5*b->mul, PX_BLACK);
        }
        if (b->over && o != motion.obj) px_art_draw(l, b->over - 1, 0, x, y, b->mul, light);
        break;
    }
    case K_SCENE: break; /* separate scene draw callback */
    case K_GLYPH:
        px_icon_draw(l, (px_icon_t)b->icon, 1, a.x1, a.y1, lv_obj_get_style_text_color(o, LV_PART_MAIN));
        break;
    case K_TUNE: {                                                          /* a tune as marks on a strip: along for time, up for pitch */
        if (b->flat) {
            lv_area_t play_area={a.x1,a.y1,a.x1+U(26)-1,a.y1+U(26)-1};
            px_rrect(l,&play_area,5,PX_BLACK);
            for(int i=0;i<7;i++)
                px_fill(l,a.x1+U(9+i),a.y1+U(6+i),a.x1+U(10+i)-1,a.y1+U(20-i)-1,PX_WHITE);
            a.x1+=U(29);
        } else px_frame(l, &a, 2, PX_BLACK, PX_WHITE);
        int steps = 0, iw = lv_area_get_width(&a) - U(8), ih = lv_area_get_height(&a) - U(8);
        for (int i = 0; i < b->note_count; i++) steps += PX_NOTE_STEPS(b->notes[i]);
        int cell = LV_CLAMP(1, iw / LV_MAX(steps, 16), U(7)), x = a.x1 + U(4);
        for (int i = 0; i < b->note_count; i++) {
            int len = PX_NOTE_STEPS(b->notes[i]) * cell, pitch = PX_NOTE_PITCH(b->notes[i]);
            if (x + len > a.x2 - U(3)) break;
            int row = LV_CLAMP(1, pitch, 19);
            int y = a.y2 - U(4) - U(3) + 1 - (row - 1) * (ih - U(3)) / 18;
            if (pitch) px_fill(l, x, y, x + LV_MAX(len - U(1), U(1)) - 1, y + U(3) - 1, PX_BLACK);
            else px_fill(l, x, a.y1 + U(4) + ih / 2, x + LV_MAX(len - U(1), U(1)) - 1, a.y1 + U(4) + ih / 2 + U(1) - 1, PX_LIGHT);
            x += len;
        }
        break;
    }
    case K_ROBOT:
        px_art_robot_draw(l, b->face, a.x1, a.y1, b->mul, false);
        break;
    case K_FACE:
        draw_outfit(l,b->outfit,a.x1,a.y1,lv_area_get_width(&a),b->own,PX_BIRD_PORTRAIT);
        break;
    case K_SCROLL: {                                                        /* a thin position marker, shown only when there is more */
        int top = lv_obj_get_scroll_top(b->target), bot = lv_obj_get_scroll_bottom(b->target);
        int view = a.y2 - a.y1 + 1;
        if (top + bot <= 0) break;
        int len = LV_MAX(U(12), view * view / (view + top + bot));
        int y = a.y1 + (view - len) * top / (top + bot);
        px_fill(l, a.x1, y, a.x2, y + len - 1, PX_BLACK);
        break;
    }
    default:
        break;
    }
}

static void stop_motion(void)
{
    if (motion.timer) lv_timer_delete(motion.timer);
    motion.timer = NULL;
    motion.obj = NULL;
}

static void free_cb(lv_event_t *e)
{
    box_t *b = lv_event_get_user_data(e);
    if (motion.obj == lv_event_get_target_obj(e)) stop_motion();
    free(b);
}

/* A bare object with one of the custom looks. */
static lv_obj_t *box(lv_obj_t *parent, kind_t kind, box_t **out)
{
    lv_obj_t *o = lv_obj_create(parent);
    lv_obj_remove_style_all(o);
    lv_obj_set_scrollable(o, false);
    lv_obj_set_clickable(o, false);
    box_t *b = calloc(1, sizeof *b);
    b->kind = kind;
    b->mul = 1;
    lv_obj_set_user_data(o, b);
    lv_obj_add_event_cb(o, draw_cb, LV_EVENT_DRAW_MAIN, NULL);
    lv_obj_add_event_cb(o, free_cb, LV_EVENT_DELETE, b);
    if (out) *out = b;
    return o;
}

static lv_obj_t *plain(lv_obj_t *parent)
{
    lv_obj_t *o = lv_obj_create(parent);
    lv_obj_remove_style_all(o);
    lv_obj_set_scrollable(o, false);
    lv_obj_set_clickable(o, false);
    return o;
}

static lv_obj_t *label(lv_obj_t *parent, const char *text)
{
    lv_obj_t *t = lv_label_create(parent);
    lv_obj_remove_style_all(t);
    lv_label_set_text(t, text);
    return t;
}

/* Width of one line of text in the interface font. */
static int text_w(const char *text)
{
    lv_point_t size;
    lv_text_get_size(&size, text, ui.font ? ui.font : px_font(), 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE);
    return size.x;
}

/* A picture from the art pack. `mul` is panel pixels per art pixel. */
static lv_obj_t *art(lv_obj_t *parent, int id, int frame, int mul)
{
    box_t *b;
    lv_obj_t *o = box(parent, K_ICON, &b);
    int w, h;
    b->icon = id; b->frame = frame; b->mul = mul;
    px_art_size(id, frame, &w, &h);
    lv_obj_set_size(o, w * mul, h * mul);
    return o;
}

/* A 16-pixel icon at the interface scale. */
static lv_obj_t *icon(lv_obj_t *parent, int id) { return art(parent, id, PX_ART_SMALL, px_s); }

static void anim_cb(lv_timer_t *t)
{
    lv_obj_t *o = motion.obj;
    if (++motion.step == motion.count) {
        box_t *b = lv_obj_get_user_data(o);
        bool same = b->icon == motion.id && b->frame == motion.cuts[motion.step - 1].frame;
        stop_motion();
        if (same) return;
    }
    else lv_timer_set_period(t, motion.cuts[motion.step].delay_ms);
    if (((box_t *)lv_obj_get_user_data(o))->kind == K_CITY_MAP) {
        lv_area_t band;
        lv_obj_get_coords(o,&band);
        /* Only refresh the moving pastry, milliner or boat. */
        int d = ((box_t *)lv_obj_get_user_data(o))->icon;
        static const int bounds[][4] = {{153,165,19,25},{147,263,40,40},{109,137,35,25}};
        band.x1 += U(bounds[d][0]); band.y1 += U(bounds[d][1]);
        band.x2 = band.x1 + U(bounds[d][2]) - 1;
        band.y2 = band.y1 + U(bounds[d][3]) - 1;
        lv_obj_invalidate_area(o,&band);
    } else lv_obj_invalidate(o);
}

/* Even "loop while active" artwork gets just one pass on e-paper. A refreshed
 * model can resume the same cut without restarting the whole animation. */
static void play(lv_obj_t *o, int id, uint32_t elapsed)
{
    static const pixeon_cut_t flap[] = { {0, 400}, {2, 400}, {1, 400}, {0, 400} };
    if (!ui.prof->fast_partial || id < 0) return;
    bool flying = id == WINGBEAT;
    if (flying) id = PIXEON_SENDING;
    const pixeon_emoji_info_t *in = &pixeon_emoji[id];
    const pixeon_cut_t *cuts = flying ? flap : in->eink_frames;
    int n = flying ? 4 : in->eink_count;
    if (ui.prof->smooth && in->frame_count > 1) {
        /* A panel that keeps up gets every frame at the pace it was drawn for; a short cycle goes round twice. */
        static pixeon_cut_t every[2 * 8];
        int rounds = in->cycle_ms < 1000 ? 2 : 1;
        n = 0;
        for (int r = 0; r < rounds; r++)
            for (int f = 0; f < in->frame_count && f < 8; f++)
                every[n++] = (pixeon_cut_t){ (uint8_t)f, (uint16_t)LV_MAX(in->frame_ms[f], px_motion_floor_ms) };
        cuts = every;
    }
    int step = 0;
    while (step < n && elapsed >= cuts[step].delay_ms) elapsed -= cuts[step++].delay_ms;
    if (step == n) return;
    if (motion.obj) {
        lv_obj_invalidate(motion.obj);
        stop_motion();
    }
    motion.id = id;
    motion.cuts = cuts;
    motion.step = step;
    motion.count = n;
    motion.timer = lv_timer_create(anim_cb, cuts[step].delay_ms - elapsed, NULL);
    if (motion.timer) motion.obj = o;
    lv_obj_invalidate(o);
}

static void replay_cb(lv_event_t *e)
{
    int id = (int)(intptr_t)lv_event_get_user_data(e);
    if (id == WINGBEAT || id == PIXEON_WAVE_HELLO) cue(PX_SND_COO);
    play(lv_event_get_target_obj(e), id, 0);
}

static void replayable(lv_obj_t *o, int id)
{
    if (id != WINGBEAT && id != PIXEON_WAVE_HELLO &&
        (!ui.prof->fast_partial || !pixeon_emoji[id].eink_count)) return;
    lv_obj_set_clickable(o, true);
    lv_obj_add_event_cb(o, replay_cb, LV_EVENT_CLICKED, (void *)(intptr_t)id);
}

/* A look is only for drawing. Contacts, games and moderation keep the original face. */
static const uint8_t plain_bird[6];
static void nest_portrait(lv_event_t *e);
static const uint8_t *portrait_of(const px_msg_t *msg)
{
    return msg && msg->card && msg->card->styled ? msg->card->outfit : plain_bird;
}

static const px_msg_t *recent_author(const px_room_t *r)
{
    if (r->kind == PX_ROOM_DIRECT)
        for (int i=r->msg_count-1;i>=0;i--)
            if (!r->msgs[i].own && !r->msgs[i].sys && !r->msgs[i].covered) return &r->msgs[i];
    return NULL;
}

static const uint8_t *room_portrait(const px_room_t *r)
{
    return portrait_of(recent_author(r));
}

static const uint8_t *peer_portrait(const px_peer_t *p)
{
    px_model_t *m=px_model();
    for (int i=0;i<m->room_count;i++)
        if (m->rooms[i].kind==PX_ROOM_DIRECT && !memcmp(m->rooms[i].contact_id,p->key_id,8))
            return room_portrait(&m->rooms[i]);
    return plain_bird;
}

static const char *room_title(const px_room_t *r)
{
    const px_msg_t *msg=recent_author(r);
    return msg && msg->card && msg->card->styled && msg->name[0] ? msg->name : r->name;
}

static void submit_card(int room,px_msg_t *msg)
{
    msg->card->styled=true;
    memcpy(msg->card->outfit,px_model()->outfit,6);
    if (on_send) on_send(room,msg);
}


static lv_obj_t *face(lv_obj_t *parent, const uint8_t *outfit)
{
    box_t *b;
    lv_obj_t *o = box(parent, K_FACE, &b);
    memcpy(b->outfit,outfit,6);
    lv_obj_set_size(o, U(16), U(16));
    return o;
}

/* Inverts a button or row: its own fill, and the text and icons inside it. */
static void show_state(lv_obj_t *o)
{
    box_t *b = lv_obj_get_user_data(o);
    bool inv = ((b->pressed || b->checked) != b->ring) && !b->outline;
    lv_obj_set_style_text_color(o, inv ? PX_WHITE : PX_BLACK, 0);
    if (b->dim) lv_obj_set_style_text_color(b->dim, inv ? PX_WHITE : PX_DARK, 0);
    lv_obj_invalidate(o);
}

static void press_cb(lv_event_t *e)
{
    lv_obj_t *o = lv_event_get_target_obj(e);
    box_t *b = lv_obj_get_user_data(o);
    b->pressed = lv_event_get_code(e) == LV_EVENT_PRESSED;
    if (b->kind == K_BUTTON && !b->flat) {
        int down = b->pressed ? U(2) : 0;
        lv_obj_set_style_pad_left(o, down, 0);
        lv_obj_set_style_pad_top(o, down, 0);
        lv_obj_set_style_pad_right(o, U(2) - down, 0);
        lv_obj_set_style_pad_bottom(o, U(2) - down, 0);
    }
    show_state(o);
}

static void pressable(lv_obj_t *o, lv_event_cb_t on_click, void *user)
{
    lv_obj_set_clickable(o, true);
    lv_obj_add_event_cb(o, press_cb, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(o, press_cb, LV_EVENT_RELEASED, NULL);
    lv_obj_add_event_cb(o, press_cb, LV_EVENT_PRESS_LOST, NULL);
    if (on_click) lv_obj_add_event_cb(o, on_click, LV_EVENT_CLICKED, user);
}

static void center_row(lv_obj_t *o, int gap)
{
    lv_obj_set_flex_flow(o, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(o, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(o, gap, 0);
}

enum { BTN_FLAT, BTN_MAIN, BTN_OUTLINE };

/* A button with an optional icon and text. */
static lv_obj_t *button(lv_obj_t *parent, int ic, const char *text, int w, int h, int style, lv_event_cb_t cb, void *user)
{
    box_t *b;
    lv_obj_t *o = box(parent, K_BUTTON, &b);
    b->ring = style == BTN_MAIN;
    b->flat = style == BTN_FLAT;
    lv_obj_set_size(o, w, h);
    center_row(o, U(3));
    if (style != BTN_FLAT) { lv_obj_set_style_pad_right(o, U(2), 0); lv_obj_set_style_pad_bottom(o, U(2), 0); }   /* the shadow */
    if (ic >= 0) icon(o, ic);
    if (text) label(o, text);
    pressable(o, cb, user);
    show_state(o);
    return o;
}

/* The two answers to a question, side by side; the one that goes ahead is drawn solid. */
static lv_obj_t *answers(lv_obj_t *parent, px_str_t yes, px_str_t no, lv_event_cb_t yes_cb, lv_event_cb_t no_cb, void *user)
{
    lv_obj_t *o = plain(parent);
    lv_obj_set_size(o, LV_SIZE_CONTENT, LH + U(6));
    center_row(o, U(4));
    button(o, -1, px_tr(yes), text_w(px_tr(yes)) + U(16), LH + U(6), BTN_MAIN, yes_cb, user);
    button(o, -1, px_tr(no), text_w(px_tr(no)) + U(16), LH + U(6), BTN_OUTLINE, no_cb, user);
    return o;
}

/* Keep a single line clear of status and action controls. */
static void fit_line(lv_obj_t *t, int width)
{
    if (text_w(lv_label_get_text(t)) <= width) return;
    lv_obj_set_size(t, width, LH);
    lv_label_set_long_mode(t, LV_LABEL_LONG_MODE_DOTS);
}

#include "px_layout.h"
#include "px_launcher_art.inc"
#include "px_header.inc"

/* ---- scrolling list ---- */

static void scroll_changed_cb(lv_event_t *e) { lv_obj_invalidate(lv_event_get_user_data(e)); }

/* Fills `content` with a full-width column list that scrolls by dragging; returns the list. */
static lv_obj_t *scroll_list(lv_obj_t *content, int y, int h)
{
    int w = lv_obj_get_width(content);
    lv_obj_t *list = plain(content);
    lv_obj_set_pos(list, 0, y);
    lv_obj_set_size(list, w, h);
    lv_obj_set_scrollable(list, true);
    lv_obj_set_clickable(list, true);                      /* or a finger on plain text or a gap would not drag it */
    lv_obj_set_scroll_momentum(list, false);
    lv_obj_set_scroll_elastic(list, false);
    lv_obj_set_scroll_dir(list, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(list, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);

    box_t *b;
    lv_obj_t *mark = box(content, K_SCROLL, &b);
    b->target = list;
    lv_obj_set_pos(mark, w - U(2), y);
    lv_obj_set_size(mark, U(2), h);
    lv_obj_add_event_cb(list, scroll_changed_cb, LV_EVENT_SCROLL, mark);
    return list;
}

/*
 * Navigation from inside an event handler is deferred: rebuilding a screen
 * deletes the object whose event is still being handled.
 */
static struct { bool home, join; int tab, room, compose; } pending;

static void do_pending(void *unused)
{
    (void)unused;
    if (pending.join) px_ui_show_join();
    else if (pending.home) px_ui_show_home(pending.tab);
    else px_ui_open_chat(pending.room, pending.compose);
}

enum { FORM_ROOM, FORM_WIFI_NAME, FORM_WIFI_PASS, FORM_WIFI_LIST, FORM_BIRB };
static size_t entry_cap(void) { return ui.form == FORM_BIRB ? PX_NAME_MAX : ui.form == FORM_ROOM ? 20 : ui.form == FORM_WIFI_NAME ? 32 : ui.form == FORM_WIFI_PASS ? 63 : 0; }
static void go_join(void) { pending.join = true; lv_async_call(do_pending, NULL); }
static void join_open_cb(lv_event_t *e) { (void)e; ui.form = FORM_ROOM; ui.entry[0] = 0; ui.join_note = -1; go_join(); }
static void go_home(int tab) { pending.join = false; pending.home = true; pending.tab = tab; lv_async_call(do_pending, NULL); }
static void go_chat(int room, int compose) { pending.join = false; pending.home = false; pending.room = room; pending.compose = compose; lv_async_call(do_pending, NULL); }

/* ------------------------------------------------------------------ */
/* home                                                                */
/* ------------------------------------------------------------------ */

static void tab_cb(lv_event_t *e)
{
    ui.menu = ui.pick = ui.app_edit = 0;
    ui.inbox = false;
    ui.invite_session = 0;
    ui.clear_ask = false;
    go_home((int)(intptr_t)lv_event_get_user_data(e));
}
/* A room opens with only the text field under it, so the messages get the whole screen;
 * the pad, the emoji and the keyboard open from their buttons. */
static void room_cb(lv_event_t *e) { go_chat((int)(intptr_t)lv_event_get_user_data(e), PX_COMPOSE_NONE); }
bool px_ui_people_open(void)
{
    return ui.tab==PX_TAB_PEOPLE && ui.room<0 && !ui.overlay && !ui.join && !ui.play;
}
static void find_cb(lv_event_t *e) { (void)e; go_home(PX_TAB_PEOPLE); }
static void (*on_person)(int peer_index);
void px_ui_on_person(void (*cb)(int)) { on_person = cb; }
static int (*on_request)(int peer_index, bool accept);
void px_ui_on_request(int (*cb)(int, bool)) { on_request = cb; }
/* Someone who asked for a direct chat gets their answer. Accepting opens the chat; declining only takes the request away. */
static void request_answer(lv_event_t *e, bool accept)
{
    int i = (int)(intptr_t)lv_event_get_user_data(e);
    if (i < 0 || i >= px_model()->peer_count) return;
    px_model()->peers[i].wants = false;
    int room = on_request ? on_request(i, accept) : -1;
    if (room >= 0) go_chat(room, PX_COMPOSE_NONE);
    else go_home(ui.tab);
}
static void request_yes_cb(lv_event_t *e) { request_answer(e, true); }
static void request_no_cb(lv_event_t *e) { request_answer(e, false); }

/* A person with no direct chat yet: ask them for one. The chat opens when they answer. */
static void person_cb(lv_event_t *e)
{
    int i = (int)(intptr_t)lv_event_get_user_data(e);
    if (i >= 0 && i < px_model()->peer_count && px_model()->peers[i].wants) { request_answer(e, true); return; }   /* they asked first: tapping them says yes */
    if (i < 0 || i >= px_model()->peer_count || !on_person) return;
    if (px_model()->peers[i].asking) return;
    px_model()->peers[i].asking = true;
    on_person(i);
    go_home(PX_TAB_PEOPLE);
}

static int menu_rows=5;
static bool open_list(void)
{
    return !ui.play && ui.room<0 && !ui.join && (ui.tab==PX_TAB_CHATS || ui.tab==PX_TAB_PEOPLE ||
           (ui.tab==PX_TAB_PLAY && ui.inbox && !ui.pick) || (ui.tab==PX_TAB_MENU && !ui.menu));
}
static void dots(lv_event_t *e)
{
    lv_area_t a;
    lv_obj_get_coords(lv_event_get_target_obj(e),&a);
    int start=(intptr_t)lv_event_get_user_data(e);
    int y=start?(a.y1+a.y2)/2:a.y1;
    for(int x=a.x1+(start?start:U(62));x<a.x2-U(11);x+=U(4))
        px_fill(lv_event_get_layer(e),x,y,x+px_s-1,y+px_s-1,PX_DARK);
}
static lv_obj_t *large_face(lv_obj_t *parent,const uint8_t *outfit)
{
    lv_obj_t *pic=face(parent,outfit);
    lv_obj_set_size(pic,U(32),U(32));
    return pic;
}
static void heading(lv_obj_t *list, const char *text)
{
    lv_obj_t *h = plain(list);
    lv_obj_set_size(h, lv_pct(100), LH + U(8));
    lv_obj_t *t = label(h, text);
    lv_obj_set_style_text_color(t, PX_BLACK, 0);
    if(open_list()){
        lv_obj_set_height(h,U(25));
        strong(t);
        lv_obj_align(t,LV_ALIGN_LEFT_MID,U(11),0);
        lv_obj_add_event_cb(h,dots,LV_EVENT_DRAW_MAIN,(void *)(intptr_t)(U(22)+text_w(text)));
    } else lv_obj_set_pos(t, U(6), U(4));
}

static const px_game_t *invitation(const px_room_t *r)
{
    const px_model_t *m=px_model();
    for (int i=m->game_count-1;i>=0;i--) {
        const px_game_t *g=&m->games[i];
        if (g->state==PX_PLAY_INVITED && g->fresh && g->room==r-m->rooms) return g;
    }
    return NULL;
}

static const char *preview(const px_room_t *r, char *buf, size_t n)
{
    const px_game_t *invite=invitation(r);
    if (invite) {
        snprintf(buf,n,"%s  %s",px_tr(S_JOIN_GAME),px_game_title(invite->kind));
        return buf;
    }
    for (int i = r->msg_count - 1; i >= 0; i--) {
        const px_msg_t *m = &r->msgs[i];
        if (m->sys) continue;
        if (m->own && m->status==PX_MSG_FAILED) return px_tr(S_UNCONFIRMED);
        snprintf(buf, n, "%s: %s", m->own ? px_tr(S_YOU) : m->name,
                 m->card->text_len ? px_msg_text(m) : px_tr(m->card->tune_len && !m->card->seg_count ? S_A_TUNE : S_DRAWING));
        return buf;
    }
    return px_tr(S_NO_MESSAGES);
}

static lv_obj_t *card(lv_obj_t *list);

/* A list row: picture, name, an optional dimmer second line, and things on the right. Rows sit in a card(). */
static lv_obj_t *row(lv_obj_t *list, lv_obj_t **left, const char *name, const char *sub, lv_event_cb_t cb, void *user)
{
    box_t *b;
    lv_obj_t *r = box(list, K_ROW, &b);
    int h = sub ? 2 * LH + U(16) : LH + U(13);
    bool flat=open_list();
    if(flat) h=ui.tab==PX_TAB_MENU ? (lv_obj_get_height(lv_obj_get_parent(list))-U(6))/menu_rows : ui.tab==PX_TAB_CHATS && px_model()->room_count>4?U(42):U(54);
    b->cell = !flat;
    b->rule = lv_obj_get_child_count(list) > 1;
    if(flat && b->rule) lv_obj_add_event_cb(r,dots,LV_EVENT_DRAW_MAIN,NULL);
    lv_obj_set_size(r, lv_pct(100), h);
    *left = plain(r);                                      /* a column for the picture */
    lv_obj_set_size(*left, flat?U(58):U(20), h);
    lv_obj_set_pos(*left, U(3), 0);
    lv_obj_t *t = label(r, name);
    strong(t);
    lv_obj_set_pos(t, U(27), U(7));
    if(flat){
        title_style(t,ui.W-U(102),false);
        lv_obj_set_pos(t,U(62),sub?h/2-U(18):(h-LH)/2);
    }else fit_line(t, ui.W - U(96));
    if (sub) {
        lv_obj_t *s = label(r, sub);
        lv_obj_set_pos(s, U(27), U(9) + LH - EP);
        lv_obj_set_width(s, ui.W - U(16) - U(27) - U(8));
        lv_label_set_long_mode(s, LV_LABEL_LONG_MODE_DOTS);
        lv_obj_set_height(s, LH + 2 * EP);
        lv_obj_set_style_pad_top(s, EP, 0);
        lv_obj_set_style_text_color(s, PX_DARK, 0);
        if(flat){
            lv_obj_set_pos(s,U(62),h/2+U(2)-EP);
            lv_obj_set_width(s,ui.W-U(93));
            lv_obj_remove_local_style_prop(s,LV_STYLE_TEXT_COLOR,0);
        }
        b->dim = s;
    }
    pressable(r, cb, user);
    return r;
}

/* Someone asking for a direct chat: who they are, and the two answers under their name. */
static void request_row(lv_obj_t *g, int peer)
{
    const px_peer_t *p = &px_model()->peers[peer];
    lv_obj_t *left;
    lv_obj_t *rw = row(g, &left, p->name, px_tr(S_WANTS), NULL, NULL);
    lv_obj_set_clickable(rw, false);                       /* only its buttons answer */
    lv_obj_center(large_face(left, peer_portrait(p)));
    lv_obj_t *a = answers(rw, S_ACCEPT, S_DECLINE, request_yes_cb, request_no_cb, (void *)(intptr_t)peer);
    lv_obj_set_pos(a,U(27),U(46));
    lv_obj_set_height(rw,U(59)+LH);
}

static void bc_chat_rows(lv_obj_t *list);
static void bc_launch(lv_event_t *e);
static void bc_show(void);
static bool bc_editing(void);
static void bc_text_changed(void);
static char board_draft[BC_TEXT+1];
static void build_chats(lv_obj_t *list)
{
    px_model_t *m = px_model();
    char buf[80];
    heading(list,px_tr(S_DIRECT));
    lv_obj_t *g=card(list);
    for(int j=0;j<m->peer_count;j++) if(m->peers[j].wants) request_row(g,j);
    for(int n=0;n<2*m->room_count;n++){
        if(n==m->room_count){
            if(!lv_obj_get_child_count(g)){
                lv_obj_t *left;
                row(g,&left,px_tr(S_FIND_BIRB),NULL,find_cb,NULL);
                lv_obj_center(art(left,PIXEON_ICON_PEOPLE,PX_ART_SMALL,px_s*2));
            }
            heading(list, px_tr(S_ROOMS));
            g=card(list);
        }
        int i=n%m->room_count;
        px_room_t *r=&m->rooms[i];
        if((r->kind==PX_ROOM_DIRECT)!=(n<m->room_count))continue;
        lv_obj_t *left;
        lv_obj_t *rw = row(g, &left, room_title(r), preview(r, buf, sizeof buf), room_cb, (void *)(intptr_t)i);
        if (r->unread) {
            box_t *cell = lv_obj_get_user_data(rw);
            lv_obj_remove_local_style_prop(cell->dim, LV_STYLE_TEXT_COLOR, 0);
            cell->dim = NULL;   /* unread previews inherit the row colour while pressed */
        }
        if(r->nest_direct)lv_obj_add_event_cb(left,nest_portrait,LV_EVENT_DRAW_MAIN,NULL);
        else lv_obj_center(r->kind == PX_ROOM_DIRECT ? large_face(left, room_portrait(r))
                      : art(left, r->kind == PX_ROOM_GROUP ? PIXEON_ICON_PRIVATE_GROUP : PIXEON_ICON_PUBLIC_ROOM,PX_ART_SMALL,px_s*2));

        lv_obj_t *meta = plain(rw);                        /* right side: people here, unread count */
        lv_obj_set_size(meta, LV_SIZE_CONTENT, U(18));
        center_row(meta, U(3));
        lv_obj_align(meta, LV_ALIGN_RIGHT_MID, -U(10), 0);
        if (invitation(r) && !r->unread) icon(meta, PIXEON_ICON_INVITE);
        else if (r->here && !r->unread) {
            icon(meta, PIXEON_ICON_PEOPLE_HERE);
            snprintf(buf, sizeof buf, "%d", r->here);
            label(meta, buf);
        }
        if (r->unread) {
            lv_obj_t *badge=bar_line(meta,r->unread>9?U(24):U(17),U(17));
            center_row(badge, 0);
            snprintf(buf, sizeof buf, "%d", r->unread);
            lv_obj_t *num=label(badge,buf);strong(num);
            lv_obj_set_style_text_color(num,PX_WHITE,0);
        } else if(!lv_obj_get_child_count(meta)) icon(meta,PIXEON_ICON_NEXT_ROOM);
    }
    bc_chat_rows(list);
    lv_obj_t *join = plain(list);
    lv_obj_set_size(join, lv_pct(100), LH + U(16));
    center_row(join, 0);
    button(join, -1, px_tr(S_JOIN), text_w(px_tr(S_JOIN)) + U(24), LH + U(6), BTN_OUTLINE, join_open_cb, NULL);
}

#include "px_registration_art.inc"
static void register_nest(lv_event_t *e);
static void saved_nest(lv_event_t *e);
static int nest_room(const uint8_t id[8])
{
    px_model_t *m=px_model();
    for (int i=0;i<m->room_count;i++)
        if (m->rooms[i].nest_link && !memcmp(m->rooms[i].nest_id,id,8)) return i;
    return -1;
}
static void build_people(lv_obj_t *list)
{
    px_model_t *m = px_model();
    heading(list, px_tr(S_NEARBY));
    lv_obj_t *g = m->peer_count ? card(list) : NULL;
    for (int i = 0; i < m->peer_count; i++) {
        lv_obj_t *left;
        int dm = px_direct_room(m->peers[i].key_id);
        if (dm<0 && m->peers[i].wants) {
            request_row(g,i);
            continue;
        }
        lv_obj_t *rw = row(g, &left, m->peers[i].name,
                           px_tr(dm>=0 ? S_IN_RANGE : m->peers[i].asking ? S_ASKING : S_TAP_CHAT),
                           dm >= 0 ? room_cb : person_cb, (void *)(intptr_t)(dm >= 0 ? dm : i));
        lv_obj_center(large_face(left, peer_portrait(&m->peers[i])));
        lv_obj_align(icon(rw, PIXEON_ICON_DIRECT_CHAT), LV_ALIGN_RIGHT_MID, -U(8), 0);
    }
    /* Presence expires, membership doesn't. Never use the name to match a Nest. */
    lv_obj_t *first=NULL;
    g=NULL;
    for(int i=0;i<m->room_count;i++) {
        const px_room_t *r=&m->rooms[i];
        if(!r->nest_link) continue;
        if(!g) {
            heading(list,px_tr(S_MY_NESTS));
            first=lv_obj_get_child(list,-1);
            g=card(list);
        }
        lv_obj_t *left;
        lv_obj_t *rw=row(g,&left,r->name,px_tr(S_LINK_SAVED),saved_nest,(void *)(intptr_t)i);
        lv_obj_add_event_cb(left,nest_portrait,LV_EVENT_DRAW_MAIN,NULL);
        lv_obj_align(icon(rw,PIXEON_ICON_LOCK),LV_ALIGN_RIGHT_MID,-U(8),0);
    }
    g=NULL;
    for(int i=0;i<m->nest_count;i++) {
        if(nest_room(m->nests[i].key_id)>=0) continue;
        if(!g) {
            heading(list,px_tr(S_NESTS_NEAR));
            if(!first)first=lv_obj_get_child(list,-1);
            g=card(list);
        }
        lv_obj_t *left;
        lv_obj_t *rw=row(g,&left,m->nests[i].name,px_tr(S_NEST_PIN),register_nest,(void *)(intptr_t)i);
        lv_obj_add_event_cb(left,nest_portrait,LV_EVENT_DRAW_MAIN,NULL);
        lv_obj_align(icon(rw,PIXEON_ICON_NEXT_ROOM),LV_ALIGN_RIGHT_MID,-U(8),0);
    }
    lv_obj_update_layout(list);
    lv_obj_t *last = lv_obj_get_child(list, -1);
    if(ui.focus_nests && first)lv_obj_scroll_to_view(first,LV_ANIM_OFF);
    ui.focus_nests=false;
    int remaining = lv_obj_get_height(list) - lv_obj_get_y(last) - lv_obj_get_height(last);
    if (remaining >= U(120)) {
        lv_obj_t *lone = plain(list);
        lv_obj_set_size(lone, lv_pct(100), LV_MIN(U(220), remaining - U(4)));
        lv_obj_set_flex_flow(lone, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_flex_align(lone, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
        lv_obj_set_style_pad_row(lone, U(6), 0);
        lv_obj_t *bird = art(lone, PIXEON_SCANNING, pixeon_emoji[PIXEON_SCANNING].poster_frame, px_s * 2);
        replayable(bird, PIXEON_SCANNING);
        if (ui.effect == PIXEON_SCANNING) play(bird, ui.effect, lv_tick_elaps(ui.effect_start));
        if (!m->peer_count) label(lone, px_tr(S_NO_PIGEONS));
        lv_obj_set_style_text_color(label(lone, px_tr(S_LISTENING)), PX_BLACK, 0);
    }
}

static void (*on_update)(void);
void px_ui_on_update(void (*cb)(void)) { on_update = cb; }
static bool update_busy(void) { int s = px_model()->update; return s == PX_UPD_CHECKING || s == PX_UPD_DOWNLOADING || s == PX_UPD_INSTALLED; }
static void update_cb(lv_event_t *e)
{
    (void)e;
    if (update_busy()) return;
    px_model()->update = PX_UPD_CHECKING;
    if (on_update) on_update();
    go_home(PX_TAB_MENU);
}
/* How the last check for new firmware went, in words. */
static const char *update_text(void)
{
    static char get[40];
    const px_model_t *m = px_model();
    switch (m->update) {
    case PX_UPD_CHECKING:    return px_tr(S_CHECKING);
    case PX_UPD_CURRENT:     return px_tr(S_UP_TO_DATE);
    case PX_UPD_AVAILABLE:   snprintf(get, sizeof get, px_tr(S_GET_VERSION), m->update_latest); return get;
    case PX_UPD_DOWNLOADING:
    case PX_UPD_INSTALLED:   return px_tr(S_WIFI_UPDATING);
    case PX_UPD_FAILED:      return px_tr(S_UPDATE_FAILED);
    default:                 return "";
    }
}

static void wifi_open_cb(lv_event_t *e);
/* How the last visit to this birb's Wi-Fi went, in words; "" when there is nothing to say. */
static const char *wifi_state_text(void)
{
    static const int words[] = { -1, S_WIFI_JOINING, S_WIFI_NOT_FOUND, S_WIFI_BAD_PASS, S_WIFI_NO_JOIN, S_WIFI_NO_SERVER, S_WIFI_OK, S_WIFI_UPDATING };
    int s = px_model()->wifi_state;
    return s > 0 && s < (int)(sizeof words / sizeof words[0]) ? px_tr((px_str_t)words[s]) : "";
}
static bool wifi_failed(void) { int s = px_model()->wifi_state; return s >= PX_WIFI_NOT_FOUND && s <= PX_WIFI_NO_SERVER; }
static void use_font(void);

static void (*on_clear)(void);
void px_ui_on_clear(void (*cb)(void)) { on_clear = cb; }
/* "Clear all chats" asks once more before anything is deleted. */
static void clear_ask_cb(lv_event_t *e) { (void)e; ui.clear_ask = true; go_home(PX_TAB_MENU); }
static void clear_no_cb(lv_event_t *e) { (void)e; ui.clear_ask = false; go_home(PX_TAB_MENU); }
static void clear_yes_cb(lv_event_t *e)
{
    (void)e;
    ui.clear_ask = false;

    px_model_forget();
    if (on_clear) on_clear();
    go_home(PX_TAB_MENU);
}

/* A titled box of settings: one outlined group, one cell per option. */
static lv_obj_t *card(lv_obj_t *list)
{
    if(open_list()){
        lv_obj_t *g=plain(list);
        lv_obj_set_size(g,ui.W,LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(g,LV_FLEX_FLOW_COLUMN);
        return g;
    }
    lv_obj_t *g = box(list, K_BUBBLE, NULL);
    lv_obj_set_size(g, lv_obj_get_width(list) - U(10), LV_SIZE_CONTENT);
    lv_obj_set_style_margin_left(g, U(5), 0);
    lv_obj_set_style_pad_all(g, U(2), 0);                  /* the outline, then the shadow */
    lv_obj_set_style_pad_right(g, U(4), 0);
    lv_obj_set_style_pad_bottom(g, U(4), 0);
    lv_obj_set_flex_flow(g, LV_FLEX_FLOW_COLUMN);
    return g;
}

static lv_obj_t *group(lv_obj_t *list, const char *title)
{
    heading(list, title);
    return card(list);
}

/* One cell: name on the left, current value on the right. With `cb` it can be tapped, and shows an arrow. */
static void menu_open(lv_event_t *e);
static void cell(lv_obj_t *g, const char *name, const char *value, lv_event_cb_t cb, void *user);
static void setting(lv_obj_t *g, const char *name, const char *value, lv_event_cb_t cb) { cell(g, name, value, cb, NULL); }
static void cell(lv_obj_t *g, const char *name, const char *value, lv_event_cb_t cb, void *user)
{
    box_t *b;
    lv_obj_t *r = box(g, K_ROW, &b);
    b->cell = true;
    b->rule = lv_obj_get_child_count(g) > 1;
    int x = cb == menu_open ? U(28) : U(7);
    int avail = ui.W - U(16) - x - U(cb ? 22 : 7);
    bool stack = *value && text_w(name) + text_w(value) + U(5) > avail;
    lv_obj_set_size(r, lv_pct(100), stack ? 2 * LH + U(9) : U(cb == menu_open ? 28 : cb ? 29 : 22));
    lv_obj_t *key = label(r, name);
    if(cb==menu_open) strong(key);
    fit_line(key, avail);
    lv_obj_align(key, LV_ALIGN_LEFT_MID, x, stack ? -LH / 2 : 0);
    lv_obj_t *right = plain(r);
    lv_obj_set_size(right, LV_SIZE_CONTENT, LH);
    center_row(right, U(2));
    lv_obj_align(right, LV_ALIGN_RIGHT_MID, cb ? -U(3) : -U(7), stack ? LH / 2 : 0);
    lv_obj_t *v = label(right, value);
    fit_line(v, avail);
    lv_obj_set_style_text_color(v, PX_DARK, 0);
    b->dim = v;
    if (cb) {
        icon(right, PIXEON_ICON_NEXT_ROOM);
        pressable(r, cb, user);
    }
}

static void (*on_lock_drawing)(const px_card_t *page);
void px_ui_on_lock_drawing(void (*cb)(const px_card_t *)) { on_lock_drawing = cb; }
static void go_page(int room);
static void lock_draw_cb(lv_event_t *e) { (void)e; go_page(-1); }
uint32_t px_ui_lock_after_ms(void)
{
    static const uint32_t ms[PX_LOCK_CHOICES] = { 30000, 60000, 300000, 0 };
    return px_ui_welcoming() || ui.prof->role == PX_ROLE_VIEWER ? 0 : ms[px_model()->lock_after % PX_LOCK_CHOICES];
}
bool px_ui_locked(void) { return ui.locked; }

/* A setting only changes when its explicit choice is tapped. */
static const char *delay_word(int i)
{
    static const char *const words[] = { "30 s", "1 min", "5 min" };
    return i < PX_LOCK_NEVER ? words[i] : px_tr(S_NEVER);
}

#include "px_profile.inc"

static int selected_rule = -1;
static bool trusted_from_nearby;
static void menu_open(lv_event_t *e)
{
    if((intptr_t)lv_event_get_user_data(e)==S_TRUSTED) trusted_from_nearby=ui.menu==S_NEAR_OPTIONS;
    ui.menu = (int)(intptr_t)lv_event_get_user_data(e);
    if (ui.menu == S_MY_BIRB) profile_begin();
    if (ui.menu == S_TRUSTED) selected_rule=-1;
    ui.clear_ask = false;
    go_home(PX_TAB_MENU);
}

static struct { int phase, choice; bool accepted, direct, registration; uint8_t id[8]; char pin[7], nest[13], detail[320]; } setup;
static px_nest_rule_t rules[PX_RULES];

static bool rule_error;
static bool (*change_rule)(int, unsigned);

void px_ui_rules(const px_nest_rule_t *items, bool (*change)(int, unsigned))
{
    memcpy(rules, items, sizeof rules);
    change_rule = change;
}

int px_ui_config_choice(void) { return setup.choice; }

bool px_ui_config_idle(void)
{
    return !px_ui_welcoming() && !ui.join && !ui.play && ui.room == -1 && !ui.menu &&
           (!ui.overlay || ui.locked) && !ui.text[0] && !ui.tune_len && px_card_is_empty(&ui.card);
}

static void rule_select(lv_event_t *e)
{
    if(ui.menu==S_DEVICE)trusted_from_nearby=false;
    selected_rule = (int)(intptr_t)lv_event_get_user_data(e);
    rule_error = false;
    ui.menu = S_TRUSTED;
    go_home(PX_TAB_MENU);
}

static void rule_set(lv_event_t *e)
{
    unsigned mode = (unsigned)(intptr_t)lv_event_get_user_data(e);
    rule_error = !change_rule || !change_rule(selected_rule, mode);
    if (!rule_error) selected_rule = -1;
    go_home(PX_TAB_MENU);
}

static void hint(lv_obj_t *g, px_str_t key)
{
    lv_obj_t *t = label(g, px_tr(key));
    lv_obj_set_width(t, lv_pct(100));
    lv_label_set_long_mode(t, LV_LABEL_LONG_MODE_WRAP);
}

#include "px_nest_pin.inc"

static const px_str_t access_text[] = { S_ASK_NEST, S_REMEMBER, S_PERMIT_WIFI, S_BLOCK_NEST };
static void trusted_menu(lv_obj_t *list)
{
    lv_obj_t *g = group(list, px_tr(S_TRUSTED));
    if (selected_rule < 0) {
        int count = 0;
        for (int i = 0; i < PX_RULES; i++) {
            if (!rules[i].mode) continue;
            char name[32];
            snprintf(name, sizeof name, "%s · %s", rules[i].name, rules[i].suffix);
            cell(g, name, px_tr(access_text[rules[i].mode]), rule_select, (void *)(intptr_t)i);
            count++;
        }
        if (!count) {
            lv_obj_set_style_pad_all(g, U(10), 0);
            hint(g, S_NO_NESTS);
        }
    } else {
        const px_nest_rule_t *r = &rules[selected_rule];
        setting(g, r->name, r->suffix, NULL);
        for (int i = 0; i <= PX_BLOCK; i++)
            cell(g, px_tr(access_text[i]), r->mode == (unsigned)i ? px_tr(S_ON) : "", rule_set, (void *)(intptr_t)i);
        g = card(list);
        lv_obj_set_style_pad_all(g, U(10), 0);
        hint(g, rule_error ? S_RULE_FAIL : S_TRUST_HINT);
    }
}

bool px_ui_config_open(void)
{
    return ui.menu == S_NEST_SETUP && setup.phase!=PX_SETUP_LINK_INFO && ui.tab == PX_TAB_MENU && ui.room == -1 &&
           !ui.locked && !ui.overlay && !ui.play && !ui.join;
}

void px_ui_config_state(int phase, const char *nest, const char *detail)
{
    setup.phase = phase;
    setup.accepted = false;
    snprintf(setup.nest, sizeof setup.nest, "%s", nest);
    snprintf(setup.detail, sizeof setup.detail, "%s", detail);
    if (px_ui_config_open()) px_ui_refresh();
}

bool px_ui_config_accepted(void)
{
    bool yes = setup.accepted && px_ui_config_open();
    setup.accepted = false;
    return yes;
}

static void config_open(lv_event_t *e)
{
    (void)e;
    memset(&setup, 0, sizeof setup);
    ui.menu = S_NEST_SETUP;
    go_home(PX_TAB_MENU);
}

static void direct_cb(lv_event_t *e) { (void)e; setup.direct = true; }
bool px_ui_config_direct(void)
{
    bool direct = setup.direct && px_ui_config_open();
    setup.direct = false;
    return direct;
}

static void config_allow(lv_event_t *e)
{
    setup.choice = (int)(intptr_t)lv_event_get_user_data(e);
    setup.accepted = true;
}
static void menu_back(lv_event_t *e)
{
    (void)e;
    if (ui.menu == S_TRUSTED && selected_rule >= 0) selected_rule = -1;
    else if (ui.menu==S_MY_BIRB && fitting.rack>=0) fitting.rack=-1;
    else if (ui.menu == S_TRUSTED) ui.menu = trusted_from_nearby?S_NEAR_OPTIONS:S_DEVICE;
    else if (ui.menu == S_NEST_SETUP && setup.registration) {
        ui.focus_nests=true;
        go_home(PX_TAB_PEOPLE);
        return;
    }
    else if (ui.menu == S_NEST_SETUP) ui.menu = S_DEVICE;
    else if(ui.menu==S_LANGUAGE || ui.menu==S_TEXT || ui.menu==S_LOCK_SCREEN || ui.menu==S_SOUND)ui.menu=S_PREFERENCES;
    else if(ui.menu==S_SHOW_ME)ui.menu=S_NEAR_OPTIONS;
    else if (ui.clear_ask) ui.clear_ask = false;
    else ui.menu = 0;
    go_home(PX_TAB_MENU);
}

static void choose_cb(lv_event_t *e)
{
    int code = (int)(intptr_t)lv_event_get_user_data(e);
    int v = code % 8;
    px_model_t *m = px_model();
    switch (code / 8) {
    case S_LANGUAGE:
        m->lang = v;
        px_lang_set(v);
        ui.latin = ui.key_shift = false;
        ui.key_layer = 0;
        ui.syllable[0] = 0;
        break;
    case S_CHAT_AVATARS: m->hide_chat_avatars = !v; break;
    case S_TEXT: m->bold_text = v; use_font(); break;
    case S_SHOW_ME: m->visible = v; break;
    case S_PICTURE:
        if (v && !m->lock_card) { go_page(-1); return; }
        m->lock_pic = v;
        break;
    case S_SHOW_NAME: m->lock_name = v; break;
    case S_LOCK_AFTER: m->lock_after = v; break;
    case S_SOUND: m->sound.enabled = v; audition(PX_SND_HELLO); break;
    case S_NOTIFICATIONS: m->sound.notifications = v; audition(PX_SND_MESSAGE); break;
    case S_EFFECTS: m->sound.effects = v; audition(PX_SND_DELIVERED); break;
    case S_KEY_CLICK: m->sound.tap = v; audition(PX_SND_TAP); break;
    case S_STATS: m->stats = v; break;
    }
    go_home(PX_TAB_MENU);
}

static void destination(lv_obj_t *g, int id, px_str_t name, const char *value)
{
    cell(g, px_tr(name), value, menu_open, (void *)(intptr_t)name);
    lv_obj_t *r = lv_obj_get_child(g, -1);
    lv_obj_align(icon(r, id), LV_ALIGN_LEFT_MID, U(6), 0);
}

/* One check per group. Use columns for short alternatives, rows for names. */
static void choices(lv_obj_t *list, px_str_t title, int selected, int n, const char *const *names, bool vertical)
{
    lv_obj_t *g = group(list, px_tr(title));
    int w = ui.W - U(16), cols = n;
    /* Side by side if every name fits with its tick; else in two rows; else one under another. */
    for (int pass = 0; pass < 2 && !vertical; pass++) {
        bool fits = true;
        for (int i = 0; i < n; i++) fits &= text_w(names[i]) + U(21) <= w / cols;
        if (fits) break;
        if (pass || n < 4) vertical = true;
        else cols = (n + 1) / 2;
    }
    if (!vertical) lv_obj_set_flex_flow(g, cols < n ? LV_FLEX_FLOW_ROW_WRAP : LV_FLEX_FLOW_ROW);
    for (int i = 0; i < n; i++) {
        box_t *b;
        lv_obj_t *r = box(g, K_ROW, &b);
        int c = i % cols;
        b->cell = true;
        b->rule = vertical ? i > 0 : c > 0;
        b->across = !vertical;
        b->row2 = !vertical && i >= cols;
        int in_row = i < n - n % cols ? cols : n % cols;                     /* a short last row shares the full width */
        int span = vertical ? w : (c + 1) * w / in_row - c * w / in_row;
        lv_obj_set_size(r, span, U(vertical ? 32 : 29));
        int x = vertical ? U(9) : (span - text_w(names[i]) - U(i == selected ? 19 : 0)) / 2;
        lv_obj_align(label(r, names[i]), LV_ALIGN_LEFT_MID, x + U(i == selected || vertical ? 19 : 0), 0);
        if (i == selected) lv_obj_align(icon(r, PIXEON_TICK), LV_ALIGN_LEFT_MID, x, 0);
        pressable(r, choose_cb, (void *)(intptr_t)(title * 8 + i));
    }
}

static struct {
    void (*toggle)(bool);
    char status[48], key[7];
    bool running;
} film;
void px_ui_on_film(void (*cb)(bool)) { film.toggle=cb; }
bool px_ui_film_page(void) { return ui.menu==S_DEBUG && ui.tab==PX_TAB_MENU && !ui.locked && !ui.join; }
bool px_ui_film_safe(void)
{
    return !ui.overlay && !ui.locked && !px_ui_welcoming() &&
           (!ui.join || ui.form==FORM_ROOM) && !(ui.tab==PX_TAB_MENU && ui.room<0 && !ui.play);
}
void px_ui_film_state(bool running, const char *status, const char *key)
{
    film.running=running;
    snprintf(film.status,sizeof film.status,"%s",status);
    memset(film.key,0,sizeof film.key);
    if (key) snprintf(film.key,sizeof film.key,"%s",key);
    if (px_ui_film_page()) go_home(PX_TAB_MENU);
}
static void film_toggle(lv_event_t *e) { (void)e; if (film.toggle) film.toggle(!film.running); }

static void menu_item(lv_obj_t *g,int key,const char *sub,int id)
{
    lv_obj_t *left;
    lv_obj_t *r=row(g,&left,px_tr(key==S_PREFERENCES && ui.prof->silent?S_DISPLAY:key),sub,menu_open,(void *)(intptr_t)key);
    if(key==S_MY_BIRB) lv_obj_center(large_face(left,px_model()->outfit));
    else if(key==S_NEAR_OPTIONS)lv_obj_add_event_cb(left,nest_portrait,LV_EVENT_DRAW_MAIN,NULL);
    else if(key==S_DEVICE)lv_obj_center(launcher_icon(left,ICON_DEVICE));
    else lv_obj_center(art(left,id,0,id==PIXEON_ICON_VIEWER?handheld_chrome().icon_scale:px_s));
    lv_obj_align(icon(r,PIXEON_ICON_NEXT_ROOM),LV_ALIGN_RIGHT_MID,-U(10),0);
}
static void build_menu(lv_obj_t *list)
{
    px_model_t *m = px_model();
    const char *binary[] = { px_tr(S_OFF), px_tr(S_ON) };
    const char *levels[] = { px_tr(S_OFF), px_tr(S_QUIET), px_tr(S_MEDIUM), px_tr(S_LOUD), px_tr(S_MAX) };
    const char *language[PX_LANGS];
    const char *weights[] = { px_tr(S_REGULAR), px_tr(S_BOLD) };
    const char *pictures[] = { px_tr(S_PIC_BIRB), px_tr(S_PIC_MINE) };
    const char *times[] = { delay_word(0), delay_word(1), delay_word(2), delay_word(3) };
    int n = 0;
    char buf[48];
    for (int i = 0; i < m->room_count; i++)
        for (int k = 0; k < m->rooms[i].msg_count; k++) n += !m->rooms[i].msgs[k].sys;
    snprintf(buf, sizeof buf, px_tr(S_N_MESSAGES), n);
    lv_obj_t *g;
    switch (ui.menu) {
    case S_MY_BIRB: build_profile(list); break;
    case S_DEBUG:
        snprintf(buf,sizeof buf,"%s · Film over Wi-Fi",m->name);
        g = group(list, buf);
        setting(g, film.running ? "Stop filming" : "Start filming", "", film_toggle);
        if (film.status[0]) heading(list,film.status);
        if (film.key[0]) {
            snprintf(buf,sizeof buf,"%s · Pairing code",m->name);
            g = group(list,buf);
            pin_display(g,film.key);
        }
        heading(list,"Allows live viewing and taps");
        heading(list,"Keep the code off camera");
        heading(list,"Lock or open Menu to stop");
        break;
    case S_LANGUAGE:
        for (int i = 0; i < PX_LANGS; i++) language[i] = px_lang_name(i);
        choices(list, S_LANGUAGE, m->lang, PX_LANGS, language, true);
        break;
    case S_TEXT:
        choices(list, S_TEXT, m->bold_text, 2, weights, true);
        break;
    case S_SHOW_ME:
        choices(list, S_SHOW_ME, m->visible, 2, binary, true);
        break;
    case S_SOUND:
        choices(list, S_SOUND, m->sound.enabled, 2, binary, false);
        choices(list, S_NOTIFICATIONS, m->sound.notifications, 5, levels, false);
        choices(list, S_EFFECTS, m->sound.effects, 5, levels, false);
        choices(list, S_KEY_CLICK, m->sound.tap, 2, binary, false);
        break;
    case S_LOCK_SCREEN:
        choices(list, S_LOCK_AFTER, m->lock_after, PX_LOCK_CHOICES, times, false);
        choices(list, S_SHOW_NAME, m->lock_name, 2, binary, false);
        choices(list, S_PICTURE, m->lock_pic, m->lock_card ? 2 : 1, pictures, true);
        setting(lv_obj_get_child(list, -1), px_tr(S_DRAW_OWN), "", lock_draw_cb);
        break;
    case S_TRUSTED: trusted_menu(list); break;
    case S_NEST_SETUP: {
        static const px_str_t phase[] = { S_NEST_WAIT, S_NEST_MATCH, S_NEST_LIVE, S_PRIVATE_EDIT, S_NEST_DONE, S_NEST_ENDED, S_NEST_WIFI, S_SAVED_ACCESS, S_NEST_PIN, S_JOINED_NEST, S_PAIRING };
        if (setup.phase==PX_SETUP_PIN) { pin_pad(list); break; }
        if (setup.registration && (setup.phase==PX_SETUP_LINK_INFO || setup.phase==PX_SETUP_JOINED)) {
            link_summary(list);
            break;
        }
        g = group(list, setup.registration && setup.phase==PX_SETUP_COMPARE ? setup.nest : px_tr(S_NEST_SETUP));
        lv_obj_set_style_pad_all(g, U(12), 0);
        lv_obj_set_style_pad_row(g, U(10), 0);
        if (*setup.nest && !(setup.registration && setup.phase==PX_SETUP_COMPARE)) label(g, setup.nest);
        if(setup.registration && setup.phase==PX_SETUP_END){
            if(*setup.detail && strcmp(setup.detail,"Wi-Fi")) {
                lv_obj_t *problem=label(g,setup.detail);
                lv_obj_set_width(problem,lv_pct(100));
            } else hint(g,S_LINK_WAIT);
            button(g,-1,px_tr(S_LINK_AGAIN),ui.W-U(42),U(38),BTN_MAIN,retry_pin,NULL);
            break;
        }
        lv_obj_t *copy = label(g, px_tr(setup.registration && setup.phase==PX_SETUP_COMPARE
                                            ? S_PIN_CHECK : phase[setup.phase]));
        lv_obj_set_width(copy, lv_pct(100));
        if ((setup.phase==PX_SETUP_KEY || setup.phase==PX_SETUP_COMPARE) && strlen(setup.detail)==6)
            pin_display(g,setup.detail);
        else if (*setup.detail) {
            lv_obj_t *detail = label(g, setup.detail);
            lv_obj_set_width(detail, lv_pct(100));
            lv_label_set_long_mode(detail, LV_LABEL_LONG_MODE_WRAP);
            if (setup.phase == PX_SETUP_KEY || setup.phase == PX_SETUP_COMPARE) {
                lv_obj_set_style_text_letter_space(detail, U(5), 0);
                lv_obj_set_style_text_align(detail, LV_TEXT_ALIGN_CENTER, 0);
            }
        }
        if (!setup.registration && (setup.phase == PX_SETUP_WAIT || setup.phase == PX_SETUP_END))
            button(g, -1, px_tr(S_NEST_DIRECT), ui.W - U(42), U(31), BTN_MAIN, direct_cb, NULL);
        if (setup.phase == PX_SETUP_COMPARE) {
            if(setup.registration) {
                button(g,-1,px_tr(S_LINK_ALL),ui.W-U(42),U(38),BTN_MAIN,config_allow,(void *)(intptr_t)PX_NETWORK);
                button(g,-1,px_tr(S_CANCEL),ui.W-U(42),U(32),BTN_OUTLINE,menu_back,NULL);
                break;
            }
            answers(g, S_ONCE, S_DECLINE, config_allow, menu_back, NULL);
            g = card(list);
            for (int i = PX_TRUST; i <= PX_BLOCK; i++)
                cell(g, px_tr(access_text[i]), "", config_allow, (void *)(intptr_t)i);
            g = card(list);
            lv_obj_set_style_pad_all(g, U(8), 0);
            hint(g, S_TRUST_HINT);
        } else if (setup.phase == PX_SETUP_TRUST)
            answers(g, S_NEST_ALLOW, S_DECLINE, config_allow, menu_back, NULL);
        else if (setup.phase == PX_SETUP_JOINED)
            button(g, PIXEON_ICON_CHATS, px_tr(S_CHATS), ui.W-U(42), U(31), BTN_MAIN, tab_cb, (void *)(intptr_t)PX_TAB_CHATS);
        else if (setup.phase != PX_SETUP_DONE && setup.phase != PX_SETUP_END)
            button(g, -1, px_tr(setup.phase == PX_SETUP_REMEMBERED ? S_END_SESSION : setup.phase == PX_SETUP_ACTIVE ? S_NEST_STOP : S_CANCEL),
                   ui.W - U(42), U(31), BTN_OUTLINE, menu_back, NULL);
        break;
    }
    case S_DEVICE:
        g = group(list, px_tr(S_DEVICE));
        setting(g, px_tr(S_NEST_SETUP), "", config_open);
        cell(g, px_tr(S_TRUSTED), "", rule_select, (void *)(intptr_t)-1);
        setting(g, "Wi-Fi", !m->wifi[0] ? px_tr(S_OFF) : wifi_failed() ? wifi_state_text() : m->wifi, wifi_open_cb);
        if (m->wifi[0]) {
            setting(g, px_tr(S_UPDATES), update_text(), update_busy() ? NULL : update_cb);
        }
        choices(list, S_STATS, m->stats, 2, binary, false);
        g = group(list, px_tr(S_ABOUT));
        setting(g, px_tr(S_NAME), m->name, NULL);
        setting(g, px_tr(S_BOARD), ui.prof->name, NULL);
        setting(g, px_tr(S_RADIOS), !strcmp(ui.prof->name, PX_PROFILE_M5PAPER.name) ? "ESP-NOW" : "ESP-NOW + BLE", NULL);
        setting(g, px_tr(S_THEME), px_tr(S_LIGHT), NULL);
        setting(g, px_tr(S_DISPLAY), px_tr(ui.prof->grey_levels == 4 ? S_GREYS4 : S_DITHER), NULL);
        setting(g, "birb.chat", PX_VERSION, NULL);
        break;
    case S_STORAGE:
        g = group(list, px_tr(S_STORAGE));
        setting(g, px_tr(S_CLEAR), buf, n && !ui.clear_ask ? clear_ask_cb : NULL);
        if (ui.clear_ask) {
            heading(list, px_tr(S_CLEAR_ASK));
            lv_obj_t *line = plain(list);
            lv_obj_set_size(line, ui.W, U(34));
            lv_obj_center(answers(line, S_DELETE, S_CANCEL, clear_yes_cb, clear_no_cb, NULL));
        }
        break;
    case S_PREFERENCES:
        g=card(list);
        destination(g, PIXEON_ICON_PUBLIC_ROOM, S_LANGUAGE, px_lang_name(m->lang));
        destination(g, PIXEON_PENCIL, S_TEXT, weights[m->bold_text]);
        destination(g, PIXEON_ICON_LOCK, S_LOCK_SCREEN, delay_word(m->lock_after));
        if(!ui.prof->silent)destination(g, PIXEON_MUSIC_NOTE, S_SOUND, binary[!!m->sound.enabled]);
        choices(list, S_CHAT_AVATARS, !m->hide_chat_avatars, 2, binary, false);
        break;
    case S_NEAR_OPTIONS:
        g=card(list);
        destination(g, PIXEON_ICON_PEOPLE, S_SHOW_ME, binary[m->visible]);
        destination(g, PIXEON_ICON_LOCK, S_TRUSTED, "");
        break;
    default: {
        menu_rows=film.toggle?6:5;
        g=card(list);
        char me[96];
        snprintf(me,sizeof me,"%s / %s",m->name,px_tr(S_PROFILE_INFO));
        menu_item(g,S_MY_BIRB,me,-1);
        menu_item(g,S_PREFERENCES,px_tr(ui.prof->silent?S_DISPLAY_INFO:S_SOUND_INFO),ui.prof->silent?PIXEON_SUN:PIXEON_MUSIC_NOTE);
        menu_item(g,S_NEAR_OPTIONS,px_tr(S_NEAR_INFO),-1);
        menu_item(g,S_DEVICE,px_tr(S_DEVICE_INFO),-1);
        menu_item(g,S_STORAGE,px_tr(S_STORAGE_INFO),PIXEON_ENVELOPE);
        if(film.toggle)menu_item(g,S_DEBUG,"Film",PIXEON_ICON_VIEWER);
    }
        break;
    }
}

/* ------------------------------------------------------------------ */
/* play                                                                */
/* ------------------------------------------------------------------ */



static void (*on_move)(int room_index, const px_move_t *move);
void px_ui_on_move(void (*cb)(int, const px_move_t *)) { on_move = cb; }
static void send_move(int room, const px_move_t *mv) { if (on_move) on_move(room, mv); }

int px_ui_open_game(void)
{
    px_model_t *m = px_model();
    if (ui.overlay || ui.play != PLAY_GAME) return -1;
    for (int i = 0; i < m->game_count; i++) if (m->games[i].session == ui.game_session) return i;
    return -1;
}

static void drop_overlay(void);
static void show_city(void);
static void fld_render(void);
static void st_render(void);
static void show_dice(void);
static void show_view(void);
static void do_play(void *unused)
{
    (void)unused;
    if(ui.play==PLAY_BOARD)bc_show();
    else if (ui.play == PLAY_FIELD) fld_render();
    else if (ui.play == PLAY_STUDIO) st_render();
    else if (ui.play == PLAY_CITY) show_city();
    else if (ui.play == PLAY_DICE) show_dice();
    else if (ui.play == PLAY_PAGE) px_ui_show_page(ui.page_room);
    else if (ui.play == PLAY_VIEW) show_view();
    else if (ui.play == PLAY_GAME) px_ui_show_game(px_ui_open_game());
    else px_ui_show_home(PX_TAB_PLAY);
}
static void go_play(void) { lv_async_call(do_play, NULL); }
static void go_game(const px_game_t *g)
{
    if (ui.play != PLAY_GAME) ui.game_from_chat = ui.room >= 0;
    if (ui.play != PLAY_GAME || ui.game_session != g->session) ui.seen_moves = -1;   /* a screen not seen yet */
    ui.play = PLAY_GAME;
    ui.game_session = g->session;
    go_play();
}

/* The one line that says where a game stands. */
static const char *game_line(const px_game_t *g, char *buf, size_t cap)
{
    px_str_t named;
    switch (g->state) {
    case PX_PLAY_WAITING: return px_tr(S_WAIT_JOIN);
    case PX_PLAY_INVITED: named = S_WANTS_PLAY; break;
    case PX_PLAY_ON:
        if (px_game_my_turn(g)) return px_tr(S_YOUR_TURN);
        if (g->four.turn == g->seat) return px_tr(S_MOVE_WAIT);
        named = S_THEIR_TURN;
        break;
    default:
        if (px_game_shared(g->kind)) return px_tr(g->gave_up || g->four.state==PX_FOUR_DRAWN ? S_TEAM_ENDED : S_TEAM_DONE);
        if (g->gave_up && g->leaver == g->seat) return px_tr(S_YOU_GAVE_UP);
        if (g->gave_up) { named = S_GAVE_UP; break; }
        if (g->four.state == PX_FOUR_DRAWN) return px_tr(S_DRAWN);
        if (g->four.winner == g->seat) return px_tr(S_YOU_WON);
        named = S_THEY_WON;
    }
    snprintf(buf, cap, px_tr(named), g->other);
    return buf;
}

static bool game_calls(const px_game_t *g) { return g->state!=PX_PLAY_OVER && (g->fresh || px_game_my_turn(g)); }

static void game_cb(lv_event_t *e)
{
    uint32_t id=(uint32_t)(uintptr_t)lv_event_get_user_data(e);
    for(int i=0;i<px_model()->game_count;i++) {
        px_game_t *g=&px_model()->games[i];
        if(g->session!=id) continue;
        if(g->state==PX_PLAY_INVITED) {
            ui.invite_session=id;
            go_home(PX_TAB_PLAY);
        } else go_game(g);
        return;
    }
}

static void join_game(int i)
{
    px_model_t *m = px_model();
    px_move_t mv;
    if (i >= m->game_count || !px_game_join(&m->games[i], &mv)) return;
    ui.invite_session=0;
    if(ui.inbox) ui.inbox_tab=0;
    send_move(m->games[i].room, &mv);
    go_game(&m->games[i]);
}

static void game_join_cb(lv_event_t *e)
{
    uint32_t session = (uint32_t)(uintptr_t)lv_event_get_user_data(e);
    px_model_t *m = px_model();
    for (int i=0; i<m->game_count; i++)
        if (m->games[i].session == session) { join_game(i); return; }
}

static void game_decline_cb(lv_event_t *e)
{
    px_model_t *m = px_model();
    uint32_t session = (uint32_t)(uintptr_t)lv_event_get_user_data(e);
    for (int i = 0; i < m->game_count; i++) {
        px_game_t *g = &m->games[i];
        if (g->session != session || g->state != PX_PLAY_INVITED) continue;
        int room = g->room;
        px_move_t mv;
        if (px_game_leave(g, &mv)) send_move(room, &mv);
        if (ui.room == room) go_chat(room, PX_COMPOSE_NONE);
        else go_home(PX_TAB_PLAY);
        return;
    }
}

static void pick_cb(lv_event_t *e) { ui.pick = (int)(intptr_t)lv_event_get_user_data(e); go_home(PX_TAB_PLAY); }
static void pick_back_cb(lv_event_t *e) { (void)e; ui.pick = 0; go_home(PX_TAB_PLAY); }
static int dice_room;
static void dice_cb(lv_event_t *e)
{
    (void)e;
    dice_room = ui.room;
    ui.play = PLAY_DICE;
    go_play();
}
static void dice_back_cb(lv_event_t *e) { (void)e; if(dice_room<0) go_home(PX_TAB_PLAY); else go_chat(dice_room, PX_COMPOSE_PLAY); }
static void go_page(int room) { ui.page_room = room; ui.page_saved = false; ui.play = PLAY_PAGE; go_play(); }
static void whiteboard_cb(lv_event_t *e) { (void)e; go_page(-1); }
static void play_back_cb(lv_event_t *e)
{
    (void)e;
    int i = px_ui_open_game();
    if (ui.game_from_chat && i >= 0) go_chat(px_model()->games[i].room, PX_COMPOSE_NONE);
    else go_home(PX_TAB_PLAY);
}

/* Opens a game in a room: the invitation goes out, and this birb waits on the board for someone to join. */
static void start_game(int kind, int room)
{
    px_model_t *m = px_model();
    px_move_t mv;
    uint32_t session = lv_rand(1, 0x7FFFFFFF) ^ (lv_tick_get() * 2654435761u) ^ ((uint32_t)m->face << 16);
    px_game_t *g = px_game_invite(room, (uint8_t)kind, session ? session : 1, &mv);
    ui.pick = 0;
    if (!g) { go_home(PX_TAB_PLAY); return; }             /* four games already going */
    send_move(room, &mv);
    go_game(g);
}

static void pick_room_cb(lv_event_t *e) { start_game(ui.pick, (int)(intptr_t)lv_event_get_user_data(e)); }

#include "city/visit.inc"
#include "studio/editor.inc"
#include "field/play.inc"
#include "px_wardrobe.inc"

/* One square of the grid: a raised tile with the picture on it and its name underneath. */
static void (*on_launch)(unsigned);
void px_ui_on_launch(void (*cb)(unsigned)) { on_launch = cb; }
static void launch_cb(lv_event_t *e)
{
    if (on_launch) on_launch((unsigned)(uintptr_t)lv_event_get_user_data(e));
}

static int game_picture(int kind)
{
    static const int pictures[PX_GAME_LIMIT] = {
        0, PIXEON_GAME_FOUR_IN_A_ROW, PIXEON_GAME_NOUGHTS_AND_CROSSES,
        [PX_GAME_CHESS] = PIXEON_GAME_CHESS,
        [PX_GAME_SONAR] = PIXEON_GAME_BATTLESHIPS, [PX_GAME_BOXES] = PIXEON_GAME_DOTS_AND_BOXES,
        [PX_GAME_REVERSI] = PIXEON_GAME_REVERSI, [PX_GAME_PAIRS] = PIXEON_GAME_MEMORY_PAIRS,
        [PX_GAME_DUET] = PIXEON_MUSIC_NOTE, [PX_GAME_QUILT] = PIXEON_GAME_DRAW_AND_GUESS
    };
    return pictures[kind];
}

static const int games[] = { PX_GAME_FOUR, PX_GAME_TRIO, PX_GAME_CHESS,
                             PX_GAME_SONAR, PX_GAME_BOXES, PX_GAME_REVERSI,
                             PX_GAME_PAIRS, PX_GAME_DUET, PX_GAME_QUILT };

#include "px_apps.inc"


/* Where to play: any chat this birb is in. Direct chats come first, since a game is mostly between two. */
static void build_pick(lv_obj_t *list)
{
    px_model_t *m = px_model();
    lv_obj_t *g = group(list, px_tr(S_PLAY_WITH));
    for (int n = 0; n < 2 * m->room_count; n++) {
        int i = n % m->room_count;
        px_room_t *r = &m->rooms[i];
        if ((r->kind == PX_ROOM_DIRECT) != (n < m->room_count)) continue;
        lv_obj_t *left;
        row(g, &left, room_title(r), NULL, pick_room_cb, (void *)(intptr_t)i);
        if(r->nest_direct)lv_obj_add_event_cb(left,nest_portrait,LV_EVENT_DRAW_MAIN,NULL);
        else lv_obj_center(r->kind == PX_ROOM_DIRECT ? face(left, room_portrait(r))
                      : icon(left, r->kind == PX_ROOM_GROUP ? PIXEON_ICON_PRIVATE_GROUP : PIXEON_ICON_PUBLIC_ROOM));
    }
}

static void drop_overlay(void)
{
    if (ui.overlay) lv_obj_delete(ui.overlay);
    ui.overlay = NULL;
    ui.locked = false;
}

static void show_viewer(int room_index);

void px_ui_show_home(int tab)
{
    if (ui.prof->role == PX_ROLE_VIEWER) { show_viewer(ui.room); return; }
    const char *const names[] = { px_tr(S_CHATS), px_tr(S_PEOPLE), px_tr(S_MENU), px_tr(S_APPS) };
    static const int order[] = { PX_TAB_CHATS, PX_TAB_PEOPLE, PX_TAB_PLAY, PX_TAB_MENU };
    px_model_t *model = px_model();
    int unread = 0;
    for (int i = 0; i < model->room_count; i++) unread += model->rooms[i].unread;
    bool enter = !ui.entered || ui.room != -1 || ui.overlay || ui.tab != tab || ui.join || ui.play;
    if (tab != PX_TAB_MENU) ui.menu = 0;
    if (ui.menu != S_NEST_SETUP) memset(&setup,0,sizeof setup);
    if (ui.play == PLAY_GAME && on_open) on_open(-1);      /* a game listens in its room the way an open chat does */
    ui.play = PLAY_NONE;
    if (tab != PX_TAB_PLAY) { ui.app_edit=0;ui.pick=0;ui.inbox=false;ui.invite_session=0; }
    ui.join = false;
    ui.entered = true;
    if (enter || (tab == PX_TAB_PEOPLE && ui.peers != model->peer_count) ||
        (tab == PX_TAB_CHATS && unread > ui.unread)) {
        ui.effect_start = lv_tick_get();
        if (tab == PX_TAB_PEOPLE) ui.effect = PIXEON_SCANNING;
        else ui.effect = enter ? WINGBEAT : PIXEON_NEW_MESSAGE;
    }
    ui.unread = unread;
    ui.peers = model->peer_count;
    ui.tab = tab;
    if (tab != PX_TAB_MENU) ui.clear_ask = false;          /* walking away from the question is a "no" */
    if (ui.room != -1 && on_open) on_open(-1);
    ui.room = -1;
    drop_overlay();
    if (tab == PX_TAB_PLAY && ui.pick) topbar(px_game_title(ui.pick), game_picture(ui.pick), pick_back_cb, NULL);
    else if (tab == PX_TAB_MENU && ui.menu) topbar(px_tr(ui.menu==S_PREFERENCES && ui.prof->silent?S_DISPLAY:ui.menu), PIXEON_ICON_MENU, menu_back, NULL);
    else if(tab==PX_TAB_PLAY && ui.inbox) topbar(px_tr(ui.invite_session?S_INVITE_TITLE:S_INBOX),-1,inbox_back,NULL);
    else if(tab==PX_TAB_PLAY && ui.app_edit) topbar(px_tr(ui.app_edit<0?S_APP_RESTORE:S_APP_HIDE),-1,app_edit_back,NULL);
    else topbar(names[tab], -1, NULL, NULL);
    lv_obj_clean(ui.body);
    int bh = lv_obj_get_height(ui.body), bar = tab==PX_TAB_PLAY && ui.invite_session?0:handheld_chrome().dock;

    lv_obj_t *content = plain(ui.body);
    lv_obj_set_size(content, ui.W, bh - bar);
    lv_obj_update_layout(content);
    lv_obj_t *list = scroll_list(content, 0, bh - bar);
    lv_obj_update_layout(list);
    if (tab == PX_TAB_CHATS) build_chats(list);
    else if (tab == PX_TAB_PEOPLE) build_people(list);
    else if (tab == PX_TAB_PLAY && ui.pick) build_pick(list);
    else if (tab == PX_TAB_PLAY) build_play(list);
    else build_menu(list);

    lv_obj_update_layout(list);
    lv_obj_t *last = lv_obj_get_child(list, -1);
    int spare = bh - bar - lv_obj_get_y(last) - lv_obj_get_height(last);
    if(tab==PX_TAB_CHATS && spare<U(92)) {
        /* With little sky above the tabs, the courier perches beside Join. */
        lv_obj_t *bird=art(last,PIXEON_SENDING,2,px_s);
        replayable(bird,WINGBEAT);
        play(bird,ui.effect,lv_tick_elaps(ui.effect_start));
    }
    if (spare >= U(46) && tab != PX_TAB_PLAY) {
        lv_obj_t *town = box(content, K_ROOFS, NULL);
        lv_obj_set_size(town, ui.W, U(40));
        lv_obj_align(town, LV_ALIGN_BOTTOM_MID, 0, 0);
        if ((tab == PX_TAB_CHATS || tab == PX_TAB_MENU) && spare >= U(92)) {
            int mul = spare >= U(118) ? 2 * px_s : px_s + 1;
            lv_obj_t *sky = box(content, K_SKY, NULL);
            lv_obj_set_size(sky, U(202), 32 * mul);
            lv_obj_align(sky, LV_ALIGN_BOTTOM_MID, 0, -(U(36) + spare - 32 * mul) / 2);
            lv_obj_t *bird = art(content, PIXEON_SENDING, 2, mul);
            lv_obj_align(bird, LV_ALIGN_BOTTOM_MID, 0, -(U(36) + spare - 32 * mul) / 2);
            replayable(bird, WINGBEAT);
            if (tab == PX_TAB_CHATS) play(bird, ui.effect, lv_tick_elaps(ui.effect_start));
        }
    }

    if(!bar) return;
    lv_obj_t *tabs = box(ui.body, K_BAR, NULL);            /* the bottom bar */
    lv_obj_set_pos(tabs, 0, bh - bar);
    lv_obj_set_size(tabs, ui.W, bar);
    lv_obj_set_flex_flow(tabs, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(tabs, LV_FLEX_ALIGN_SPACE_AROUND, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_top(tabs, U(1), 0);
    int slot = ui.W / 4 - U(10);
    for (int n=0;n<4;n++) {
        int i=order[n];
        lv_obj_t *bt=button(tabs,-1,NULL,slot,bar-U(8),BTN_FLAT,tab_cb,(void *)(intptr_t)i);
        if(i==PX_TAB_PLAY || i==PX_TAB_MENU)launcher_icon(bt,i==PX_TAB_PLAY?ICON_APPS:ICON_MENU);
        else art(bt,i==PX_TAB_CHATS?PIXEON_ICON_CHATS:PIXEON_ICON_PEOPLE,PX_ART_SMALL,handheld_chrome().icon_scale);
        box_t *b=lv_obj_get_user_data(bt);
        b->action=names[i];
        b->checked=i==tab;
        show_state(bt);
    }
}

/* ---- a game's own screen ---- */

static px_game_t city_match; /* outside the chat slots, no retriable direct sends */
static void bc_move(int move);
static void bc_controls(lv_obj_t *side, bool over);
static void bc_back(lv_event_t *e);
static void draw_match(px_game_t *g, bool public_board, bool same);
static void play_at(int move)
{
    if(ui.play==PLAY_BOARD){bc_move(move);return;}
    px_model_t *m = px_model();
    int i = px_ui_open_game();
    px_move_t mv;
    if (i < 0 || !px_game_play(&m->games[i], move, &mv)) return;
    int state = m->games[i].four.state;
    const px_game_t *g=&m->games[i];
    if (state == PX_FOUR_WON) cue(px_game_shared(g->kind) || g->four.winner == g->seat ? PX_SND_WIN : PX_SND_LOSE);
    else if (state == PX_FOUR_DRAWN) cue(PX_SND_DRAW);
    else if (g->kind != PX_GAME_DUET) cue(PX_SND_PIECE);
    send_move(m->games[i].room, &mv);
    go_play();
}

static void four_col_cb(lv_event_t *e) { play_at((int)(intptr_t)lv_event_get_user_data(e)); }

#include "px_boards.inc"

static void game_leave_cb(lv_event_t *e)
{
    (void)e;
    px_model_t *m = px_model();
    int i = px_ui_open_game();
    px_move_t mv;
    if (i < 0) return;
    int room = m->games[i].room;
    if (px_game_leave(&m->games[i], &mv)) send_move(room, &mv);
    if (px_ui_open_game() < 0 && ui.game_from_chat) go_chat(room, PX_COMPOSE_NONE);
    else if (px_ui_open_game() < 0) go_home(PX_TAB_PLAY);       /* an invitation nobody took: there is no game left to show */
    else go_play();
}

static void game_again_cb(lv_event_t *e)
{
    (void)e;
    px_model_t *m = px_model();
    int i = px_ui_open_game();
    if (i < 0) return;
    int room = m->games[i].room, kind = m->games[i].kind;
    px_game_drop(&m->games[i]);
    start_game(kind, room);
}

/* One player on the strip above the board: their piece, their name, and a mark when it is their turn. */
static void player(lv_obj_t *strip, const px_game_t *g, int seat, const char *name, bool turn, int x, int w)
{
    lv_obj_t *p = plain(strip);
    lv_obj_set_pos(p, x, 0);
    lv_obj_set_size(p, w, U(36));
    bool four = g->kind == PX_GAME_FOUR;
    int id = four ? PIXEON_FOUR_SEAT_0 + seat : seat_art(g->kind,seat);
    lv_obj_align(art(p, id, 0, four ? px_s : px_s*3/2), LV_ALIGN_LEFT_MID, U(4), 0);
    int pad = four ? U(40) : U(31);
    lv_obj_t *n = label(p, name);
    lv_obj_set_style_text_color(n, PX_BLACK, 0);
    bool score=g->kind==PX_GAME_SONAR || g->kind==PX_GAME_BOXES || g->kind==PX_GAME_REVERSI;
    if (score) {
        char count[12];
        snprintf(count,sizeof count,"%d",px_board_score(&g->four,g->kind,seat));
        lv_obj_align(label(p,count),LV_ALIGN_RIGHT_MID,turn ? -U(21) : -U(5),0);
    }
    lv_obj_set_width(n, w - pad - (turn ? U(20) : 0) - (score ? U(20) : 0));
    lv_label_set_long_mode(n, LV_LABEL_LONG_MODE_DOTS);
    lv_obj_align(n, LV_ALIGN_LEFT_MID, pad, 0);
    if (turn) lv_obj_align(icon(p, PIXEON_ICON_YOUR_TURN), LV_ALIGN_RIGHT_MID, -U(4), 0);
}

void px_ui_show_game(int index)
{
    px_model_t *m = px_model();
    if (ui.prof->role == PX_ROLE_VIEWER) return;
    if (index < 0 || index >= m->game_count || m->games[index].state == PX_PLAY_INVITED) { px_ui_show_home(PX_TAB_PLAY); return; }
    px_game_t *g = &m->games[index];
    bool same = ui.play == PLAY_GAME && ui.game_session == g->session && ui.seen_moves >= 0;
    draw_match(g,false,same);
}

static void draw_match(px_game_t *g, bool public_board, bool same)
{
    px_model_t *m = px_model();
    const px_four_t *f = &g->four;
    bool drop = f->moves > 0 && (same ? f->moves > ui.seen_moves : g->fresh);   /* the newest piece has not been seen to land */
    if(!public_board)ui.play = PLAY_GAME;
    ui.game_session = g->session;
    if (!same) ui.fleet_home = false;
    if (!same || ui.seen_moves != f->moves || !px_game_my_turn(g)) ui.selected = ui.promote_to = -1;
    ui.seen_moves = f->moves;
    g->fresh = false;
    ui.join = false;
    ui.room = -1;
    if (!public_board && on_open) on_open(g->room);                         /* listen in its room the way an open chat does */
    drop_overlay();
    topbar(px_game_title(g->kind), game_picture(g->kind), public_board?bc_back:play_back_cb, NULL);
    lv_obj_clean(ui.body);
    int bh = lv_obj_get_height(ui.body);
    bool over = g->state == PX_PLAY_OVER, mine = px_game_my_turn(g);
    bool team = px_game_shared(g->kind);
    bool won = over && (g->gave_up ? !team && g->leaver != g->seat : f->state == PX_FOUR_WON && (team || f->winner == g->seat));
    bool lost = over && !team && !won && (g->gave_up || f->state == PX_FOUR_WON);

    lv_obj_t *strip = plain(ui.body);                      /* who has which piece, this birb on the left */
    lv_obj_set_size(strip, ui.W, U(36));
    player(strip, g, g->seat, public_board?"You":m->name, mine, 0, ui.W / 2);
    if (g->other[0]) player(strip, g, 1 - g->seat, g->other, g->state == PX_PLAY_ON && f->turn != g->seat, ui.W / 2, ui.W / 2);

    int bhh;
    if (g->kind != PX_GAME_FOUR) {
        if (g->kind==PX_GAME_DUET && drop && same && !g->gave_up) play_duet(f,!over);
        bhh = show_board(g,bh-U(36));
        drop = false;
    } else {
        lv_obj_t *board = box(ui.body, K_BUBBLE, NULL);
        int cell = U(32), bw = PX_FOUR_COLS * cell + U(6);
        bhh = PX_FOUR_ROWS * cell + U(6);
        lv_obj_set_size(board, bw, bhh);
        lv_obj_set_pos(board, (ui.W - bw) / 2 + U(1), U(36));
        lv_obj_t *landing = NULL;
        for (int r = PX_FOUR_ROWS - 1; r >= 0; r--)
            for (int c = 0; c < PX_FOUR_COLS; c++) {
                int who = f->cell[r][c], id = PIXEON_FOUR_EMPTY;
                bool in_line = false;
                for (int k = 0; k < 4 && f->state == PX_FOUR_WON; k++) in_line = in_line || (f->line[k][0] == r && f->line[k][1] == c);
                if (who) id = (in_line ? PIXEON_FOUR_SEAT_0_WIN : PIXEON_FOUR_SEAT_0) + who - 1;
                lv_obj_t *o = art(board, id, 0, px_s);
                lv_obj_set_pos(o, U(2) + c * cell, U(2) + (PX_FOUR_ROWS - 1 - r) * cell);
                if (who && r == f->last_row && c == f->last_col) {
                    box_t *b = lv_obj_get_user_data(o);
                    if (!over) b->over = PIXEON_FOUR_NEWEST + 1;
                    landing = o;
                }
                if (mine) {                                    /* anywhere in a column drops a piece into it */
                    lv_obj_set_clickable(o, true);
                    lv_obj_add_event_cb(o, four_col_cb, LV_EVENT_CLICKED, (void *)(intptr_t)c);
                }
            }
        if (drop && landing) play(landing, PIXEON_FOUR_DROP_0 + f->cell[f->last_row][f->last_col] - 1, 0);
    }

    char buf[64];                                          /* under the board: how it stands, and what can be done about it */
    int y = U(36) + bhh, room = bh - y;
    lv_obj_t *foot = plain(ui.body);
    lv_obj_set_pos(foot, 0, y + LV_MIN(U(10), (room - U(64)) / 2));
    lv_obj_set_size(foot, ui.W, U(64));
    int pic = won ? PIXEON_PLAY_WIN_CHEER : lost ? PIXEON_PLAY_LOST : over ? PIXEON_PLAY_DRAWN : mine ? PIXEON_PLAY_YOUR_TURN : PIXEON_PLAY_WAITING;
    lv_obj_t *bird = art(foot, pic, pixeon_emoji[pic].poster_frame, won ? 2 * px_s : px_s);
    lv_obj_align(bird, LV_ALIGN_LEFT_MID, U(10), 0);
    if (won && !drop) play(bird, pic, 0);                  /* one sprite moves at a time: the piece lands first */
    lv_obj_t *side = plain(foot);
    lv_obj_set_size(side, ui.W - U(10 + 64 + 8 + 6), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(side, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(side, U(6), 0);
    lv_obj_align(side, LV_ALIGN_LEFT_MID, U(10 + 64 + 8), 0);
    lv_obj_t *line = label(side, game_line(g, buf, sizeof buf));
    lv_obj_set_width(line, lv_pct(100));
    lv_obj_set_style_text_color(line, PX_BLACK, 0);
    if(public_board){bc_controls(side,over);return;}
    if (over) button(side, -1, px_tr(S_AGAIN), text_w(px_tr(S_AGAIN)) + U(16), LH + U(6), BTN_MAIN, game_again_cb, NULL);
    else {
        px_str_t leave = g->state == PX_PLAY_WAITING ? S_CANCEL : team ? S_TEAM_END : S_GIVE_UP;
        button(side, -1, px_tr(leave), text_w(px_tr(leave)) + U(16), LH + U(6), BTN_OUTLINE, game_leave_cb, NULL);
    }
}

/* ---- dice ---- */

static void roll_cb(lv_event_t *e)
{
    cue(PX_SND_DICE);
    (void)e;
    box_t *b = lv_obj_get_user_data(ui.die_obj);
    ui.die = 1 + (int)((lv_rand(0, 5) + lv_tick_get()) % 6);
    b->icon = PIXEON_DIE_1 + ui.die - 1;                   /* what the tumble comes to rest on */
    b->frame = 0;
    play(ui.die_obj, PIXEON_DIE_ROLL, 0);
    lv_obj_invalidate(ui.die_obj);
}

static void show_dice(void)
{
    if (ui.room != -1 && on_open) on_open(-1);
    ui.room = -1;
    ui.join = false;
    ui.play = PLAY_DICE;
    ui.pad_img = ui.tune_strip = ui.ink_left = NULL;
    drop_overlay();
    topbar(px_tr(S_DICE), PIXEON_TOOL_DICE, dice_back_cb, NULL);
    lv_obj_clean(ui.body);
    lv_obj_t *mid = plain(ui.body);
    lv_obj_set_size(mid, ui.W, lv_obj_get_height(ui.body));
    lv_obj_set_flex_flow(mid, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(mid, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(mid, U(16), 0);
    ui.die_obj = ui.die ? art(mid, PIXEON_DIE_1 + ui.die - 1, 0, 3 * px_s)
                        : art(mid, PIXEON_DIE_ROLL, pixeon_emoji[PIXEON_DIE_ROLL].poster_frame, 3 * px_s);
    lv_obj_set_clickable(ui.die_obj, true);
    lv_obj_add_event_cb(ui.die_obj, roll_cb, LV_EVENT_CLICKED, NULL);
    button(mid, -1, px_tr(S_ROLL), text_w(px_tr(S_ROLL)) + U(30), LH + U(8), BTN_MAIN, roll_cb, NULL);
}

/* ------------------------------------------------------------------ */
/* chat                                                                */
/* ------------------------------------------------------------------ */

static void free_img_cb(lv_event_t *e) { free(lv_event_get_user_data(e)); }

/* Turns card shades into 8-bit grey; on a 1-bit panel the greys become dither. */
static void shades_to_l8(const uint8_t *sh, uint8_t *out, int w, int h)
{
    static const uint8_t grey[4] = { 0xFF, 0xAA, 0x55, 0x00 };
    bool mono = ui.prof->grey_levels < 4;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            uint8_t s = sh[y * w + x], v = grey[s];
            if (mono && s == PX_SHADE_DARK) v = ((x / px_s + y / px_s) & 1) ? 0xFF : 0x00;                    /* 50% checker */
            if (mono && s == PX_SHADE_LIGHT) v = ((x / px_s) % 2 == 0 && (y / px_s) % 2 == 0) ? 0x00 : 0xFF;  /* 25% dots */
            out[y * w + x] = v;
        }
}

static void l8_dsc(lv_image_dsc_t *d, uint8_t *data, int w, int h)
{
    memset(d, 0, sizeof *d);
    d->header.magic = LV_IMAGE_HEADER_MAGIC;
    d->header.cf = LV_COLOR_FORMAT_L8;
    d->header.w = w;
    d->header.h = h;
    d->header.stride = w;
    d->data = data;
    d->data_size = (uint32_t)(w * h);
}

/* An image object showing a card at w x h. The pixels belong to the object. */
static lv_obj_t *card_image(lv_obj_t *parent, const px_card_t *c, int w, int h)
{
    typedef struct { lv_image_dsc_t dsc; uint8_t px[]; } owned_t;
    owned_t *im = malloc(sizeof *im + (size_t)w * h);
    uint8_t *sh = malloc((size_t)w * h);
    px_card_render(c, sh, w, h);
    shades_to_l8(sh, im->px, w, h);
    free(sh);
    l8_dsc(&im->dsc, im->px, w, h);
    lv_obj_t *img = lv_image_create(parent);
    lv_image_set_src(img, &im->dsc);
    lv_obj_add_event_cb(img, free_img_cb, LV_EVENT_DELETE, im);
    return img;
}

/* The card under the pen: the whiteboard's page, or the chat's card. */
static px_card_t *pad_card(void) { return ui.play == PLAY_PAGE ? &ui.page : &ui.card; }
/* How much of the largest message a card would fill, in 1000ths. Room is kept for its text and a tune. */
static int ink_used(const px_card_t *c)
{
    int bytes = 1 + c->seg_count * 4 + (c->point_count - c->seg_count) * 2;
    return bytes * 1000 / (PX_BODY_MAX - PX_TEXT_MAX - PX_TUNE_MAX - 16);
}

static void pad_redraw(void)
{
    if (!ui.pad_img) return;
    px_card_render(pad_card(), ui.pad_shade, ui.pad_w, ui.pad_h);
    shades_to_l8(ui.pad_shade, ui.pad_l8, ui.pad_w, ui.pad_h);
    ui.pad_points = pad_card()->point_count;
    lv_obj_invalidate(ui.pad_img);
}

/* The stroke under the finger grew: paint only the new piece, and redraw only where it lies. */
static void pad_extend(void)
{
    static const uint8_t grey[4] = { 0xFF, 0xAA, 0x55, 0x00 };
    int box[4];
    if (!ui.pad_img) return;
    if (ui.prof->grey_levels < 4) { pad_redraw(); return; }        /* dither patterns need the whole picture */
    px_card_render_from(pad_card(), ui.pad_shade, ui.pad_w, ui.pad_h, ui.pad_points, box);
    ui.pad_points = pad_card()->point_count;
    if (box[2] < 0) return;
    for (int y = box[1]; y <= box[3]; y++)
        for (int x = box[0]; x <= box[2]; x++) ui.pad_l8[y * ui.pad_w + x] = grey[ui.pad_shade[y * ui.pad_w + x]];
    lv_area_t a, at;
    lv_obj_get_coords(ui.pad_img, &at);
    a.x1 = at.x1 + box[0]; a.y1 = at.y1 + box[1]; a.x2 = at.x1 + box[2]; a.y2 = at.y1 + box[3];
    lv_obj_invalidate_area(ui.pad_img, &a);
}

#include "px_hellos.inc"

static void text_changed(void)
{
    if (ui.field_label) {
        /* One line: when the text is longer than the field, show its end, where the typing is. */
        const char *shown = ui.join ? ui.entry : ui.text;
        if (!ui.join && hello_picker()) shown = px_tr(ui.hello ? S_KNOCK+ui.hello-1 : S_CHOOSE_POKE);
        int room = lv_obj_get_width(ui.field_label);
        while (*shown && room > 0 && text_w(shown) > room) do shown++; while (((unsigned char)*shown & 0xC0) == 0x80);
        lv_label_set_text(ui.field_label, shown[0] ? shown : px_tr(!ui.join ? S_TYPE_HERE : ui.form == FORM_BIRB ? S_NAME : ui.form == FORM_ROOM ? S_ROOM_NAME : ui.form == FORM_WIFI_NAME ? S_WIFI_NAME : S_WIFI_PASS));
        lv_obj_set_style_text_color(ui.field_label, shown[0] ? PX_BLACK : PX_DARK, 0);
    }
    if (ui.pad_text) lv_label_set_text(ui.pad_text, ui.text);
}

void px_ui_text_input(const char *utf8)
{
    if(bc_editing()){
        if(strlen(board_draft)+strlen(utf8)<=BC_TEXT){strcat(board_draft,utf8);bc_text_changed();}
        return;
    }
    if (ui.join) {                                         /* a room name: 20 bytes, and the # is already there */
        if ((ui.form == FORM_ROOM && utf8[0] == '#') || strlen(ui.entry) + strlen(utf8) > entry_cap()) return;
        strcat(ui.entry, utf8);
        text_changed();
        return;
    }
    if (ui.room < 0 || strlen(ui.text) + strlen(utf8) > PX_TEXT_MAX) return;
    strcat(ui.text, utf8);
    text_changed();
}

void px_ui_backspace(void)
{
    if(bc_editing()){
        size_t len=strlen(board_draft);
        if(len){do len--;while(len>0&&((unsigned char)board_draft[len]&0xc0)==0x80);board_draft[len]=0;bc_text_changed();}
        return;
    }
    char *text = ui.join ? ui.entry : ui.text;
    size_t n = strlen(text);
    if ((ui.room < 0 && !ui.join) || !n) return;
    do n--; while (n > 0 && ((unsigned char)text[n] & 0xC0) == 0x80);
    text[n] = 0;
    text_changed();
}

/* Collapse an almost straight page stroke to its endpoints only when all
 * samples stay within one grid step and move forward along the chord.
 * A turn, retrace, short mark or delta too large for the wire stays intact. */
static void finish_diagonal(px_card_t *c)
{
    if (!c->page || !ui.undo_n[1]) return;
    int first = ui.undo[1][ui.undo_n[1] - 1];
    if (first + 1 != c->seg_count) return;
    px_seg_t *seg = c->segs + first;
    if (seg->count < 4) return;
    px_point_t *p = c->points + seg->first, end = p[seg->count - 1];
    int dx = end.x - p->x, dy = end.y - p->y, len2 = dx*dx + dy*dy;
    if (len2 < 100 || abs(dy) > 127 || abs(dx) > 127) return;
    int prev = 0;
    for (int i = 1; i < seg->count - 1; i++) {
        int x = p[i].x - p->x, y = p[i].y - p->y;
        int dot = x*dx + y*dy, cross = x*dy - y*dx;
        if (dot < prev || dot > len2 || cross*cross > len2) return;
        prev = dot;
    }
    p[1] = end;
    seg->count = 2;
    c->point_count = seg->first + 2;
    pad_redraw();
}

static void page_changed(void)
{
    if (ui.play != PLAY_PAGE || !ui.page_saved) return;
    ui.page_saved = false;
    lv_label_set_text(ui.lock_caption, px_tr(S_USE_LOCK));
}

static void pad_cb(lv_event_t *e)
{
    lv_obj_t *o = lv_event_get_target_obj(e);
    lv_area_t a;
    lv_point_t p;
    lv_obj_get_coords(o, &a);
    lv_indev_get_point(lv_indev_active(), &p);
    px_card_t *c = pad_card();
    int x = (p.x - a.x1) * px_card_width(c) / ui.pad_w, y = (p.y - a.y1) * px_card_height(c) / ui.pad_h;
    if (lv_event_get_code(e) == LV_EVENT_RELEASED) {                       /* the stroke is done: show how much ink is left */
        if (ui.stroke_active) finish_diagonal(c);
        ui.stroke_active = false;
        if (ui.ink_left) lv_obj_set_width(ui.ink_left, LV_MAX(0, 1000 - ink_used(c)) * U(40) / 1000);
        return;
    }
    if (ink_used(c) >= 1000) return;
    if (lv_event_get_code(e) == LV_EVENT_PRESSED) {
        ui.stroke_active = px_card_begin_stroke(c, (uint8_t)ui.shade, (uint8_t)ui.tool_width, x, y);
        if (!ui.stroke_active) return;
        ui.undo[c->page][ui.undo_n[c->page]++] = (uint8_t)(c->seg_count - 1);
        page_changed();
    } else {
        if (!ui.stroke_active) return;
        int least = 2 * px_card_step(c);                                   /* the mockup's rule; a page keeps half as many points */
        if (abs(x - ui.last_x) < least && abs(y - ui.last_y) < least) return;
        px_card_add_point(c, x, y);
    }
    ui.last_x = x; ui.last_y = y;
    pad_extend();
}

static void close_cb(lv_event_t *e) { (void)e; go_home(PX_TAB_CHATS); }
static void games_toggle_cb(lv_event_t *e)
{
    (void)e;
    go_chat(ui.room, ui.compose == PX_COMPOSE_PLAY ? PX_COMPOSE_NONE : PX_COMPOSE_PLAY);
}

static void invite_here_cb(lv_event_t *e)
{
    start_game((int)(intptr_t)lv_event_get_user_data(e), ui.room);
}

/* Bind to the session rather than a slot that can change during a network refresh. */
static void current_game_cb(lv_event_t *e)
{
    uint32_t session = (uint32_t)(uintptr_t)lv_event_get_user_data(e);
    px_model_t *m = px_model();
    for (int i = 0; i < m->game_count; i++) {
        px_game_t *g = &m->games[i];
        if (g->room != ui.room || g->session != session) continue;
        if (g->state == PX_PLAY_INVITED) join_game(i);
        else go_game(g);
        return;
    }
}

static lv_obj_t *game_choice(lv_obj_t *panel, int picture, const char *name, int style)
{
    int w=ui.W/2-U(6);
    int ic=text_w(name)>w-U(26) ? -1 : picture;
    lv_obj_t *b=button(panel,ic,NULL,w,U(35),style,NULL,NULL);
    lv_obj_t *caption=label(b,name);
    if (text_w(name)>w-U(8)) {
        lv_obj_set_width(caption,w-U(8));
        lv_obj_set_style_text_align(caption,LV_TEXT_ALIGN_CENTER,0);
    }
    show_state(b);
    return b;
}

static void chat_games(lv_obj_t *comp, int y, int h)
{
    lv_obj_t *panel = plain(comp);
    lv_obj_set_pos(panel, 0, y);
    lv_obj_set_size(panel, ui.W, h);
    lv_obj_set_flex_flow(panel, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_flex_align(panel, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_SPACE_EVENLY);
    const px_game_t *active[PX_GAME_LIMIT] = {0};
    bool any = false;
    for (int i = 0; i < px_model()->game_count; i++) {
        const px_game_t *g = &px_model()->games[i];
        if (g->room != ui.room || g->state == PX_PLAY_OVER) continue;
        if (!active[g->kind] || g->state == PX_PLAY_INVITED) active[g->kind] = g;
        any = true;
    }
    lv_obj_t *title=label(panel,px_tr(any ? S_GAMES : S_INVITE_GAME));
    lv_obj_set_width(title,ui.W);
    lv_obj_set_style_text_align(title,LV_TEXT_ALIGN_CENTER,0);
    for (unsigned i = 0; i < sizeof games / sizeof games[0]; i++) {
        int kind = games[i];
        const px_game_t *g = active[kind];
        char name[80];
        if (g) {
            const char *action = px_tr(g->state == PX_PLAY_INVITED ? S_JOIN_GAME : S_PLAY);
            snprintf(name, sizeof name, "%s  %s", action, px_game_title(kind));
            lv_obj_t *b=game_choice(panel,game_picture(kind),name,BTN_MAIN);
            lv_obj_add_event_cb(b,current_game_cb,LV_EVENT_CLICKED,(void *)(uintptr_t)g->session);
            continue;
        }
        snprintf(name, sizeof name, "%s%s", any ? "+ " : "", px_game_title(kind));
        lv_obj_t *b=game_choice(panel,game_picture(kind),name,BTN_OUTLINE);
        if (kind == PX_GAME_FOUR) lv_obj_add_event_cb(b, launch_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(b, invite_here_cb, LV_EVENT_CLICKED, (void *)(intptr_t)kind);
    }
    lv_obj_t *die = game_choice(panel, PIXEON_TOOL_DICE, px_tr(S_DICE), BTN_OUTLINE);
    lv_obj_add_event_cb(die, launch_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)3);
    lv_obj_add_event_cb(die, dice_cb, LV_EVENT_CLICKED, NULL);
}

static void draw_toggle_cb(lv_event_t *e) { (void)e; go_chat(ui.room, ui.compose == PX_COMPOSE_PAD ? PX_COMPOSE_NONE : PX_COMPOSE_PAD); }
static void emoji_toggle_cb(lv_event_t *e) { (void)e; go_chat(ui.room, ui.compose == PX_COMPOSE_EMOJI ? PX_COMPOSE_NONE : PX_COMPOSE_EMOJI); }
static void emoji_tab_cb(lv_event_t *e) { ui.emoji_tab = (int)(intptr_t)lv_event_get_user_data(e); go_chat(ui.room, PX_COMPOSE_EMOJI); }
/* Only change the two affected controls. Keep the pad and scrolled log intact. */
static void select_tool(lv_obj_t **selected, lv_obj_t *next)
{
    if (next == *selected) return;
    if (*selected) {
        ((box_t *)lv_obj_get_user_data(*selected))->checked = false;
        show_state(*selected);
    }
    *selected = next;
    ((box_t *)lv_obj_get_user_data(next))->checked = true;
    show_state(next);
}

static void tool_cb(lv_event_t *e)
{
    ui.tool_width = (int)(intptr_t)lv_event_get_user_data(e);
    select_tool(&ui.pen, lv_event_get_target_obj(e));
}

static void shade_cb(lv_event_t *e)
{
    ui.shade = (int)(intptr_t)lv_event_get_user_data(e);
    select_tool(&ui.ink, lv_event_get_target_obj(e));
}

/* Emoji travel as private-use code points in the message text (PROTOCOL.md 1.8). */
static void emoji_pick_cb(lv_event_t *e)
{
    int id = (int)(intptr_t)lv_event_get_user_data(e);
    uint32_t cp = pixeon_emoji[id].codepoint;
    char utf8[4] = { (char)(0xE0 | (cp >> 12)), (char)(0x80 | ((cp >> 6) & 0x3F)), (char)(0x80 | (cp & 0x3F)), 0 };
    if (strlen(ui.text) + 3 > PX_TEXT_MAX) return;
    px_ui_text_input(utf8);
    play(lv_obj_get_child(lv_event_get_target_obj(e), 0), id, 0);
}

/* The art id if `text` is exactly one emoji, else -1. */
static int lone_emoji(const char *text)
{
    const unsigned char *t = (const unsigned char *)text;
    if (strlen(text) != 3 || (t[0] & 0xF0) != 0xE0) return -1;
    return px_art_from_codepoint(((uint32_t)(t[0] & 0x0F) << 12) | ((uint32_t)(t[1] & 0x3F) << 6) | (t[2] & 0x3F));
}

static void (*on_cover)(uint16_t face, bool accept);
void px_ui_on_cover(void (*cb)(uint16_t, bool)) { on_cover = cb; }

/* Accept: the cover comes off this message and everything else that person has sent. */
static void accept_cb(lv_event_t *e)
{
    px_msg_t *msg = lv_event_get_user_data(e);
    px_model_t *m = px_model();
    uint16_t who = msg->face;
    for (int r = 0; r < m->room_count; r++)
        for (int i = 0; i < m->rooms[r].msg_count; i++)
            if (!m->rooms[r].msgs[i].own && m->rooms[r].msgs[i].face == who) m->rooms[r].msgs[i].covered = false;
    if (on_cover) on_cover(who, true);
    go_chat(ui.room, ui.compose);
}

/* Decline: the message goes without ever being shown. */
static void decline_cb(lv_event_t *e)
{
    px_msg_t *msg = lv_event_get_user_data(e);
    px_room_t *r = &px_model()->rooms[ui.room];
    int i = (int)(msg - r->msgs);
    if (i < 0 || i >= r->msg_count || !msg->covered) return;
    uint16_t who = msg->face;
    px_model_drop_msg(r, i);
    if (on_cover) on_cover(who, false);
    ui.last_sequence = r->sequence;                        /* nothing arrived: no new-message courier for what is now last */
    ui.last_status = r->msg_count ? r->msgs[r->msg_count - 1].status : PX_MSG_PLAIN;
    ui.effect = -1;
    go_chat(ui.room, ui.compose);
}

static void undo_cb(lv_event_t *e)
{
    (void)e;
    px_card_t *c = pad_card();
    if (!ui.undo_n[c->page]) return;
    c->seg_count = ui.undo[c->page][--ui.undo_n[c->page]];
    c->point_count = c->segs[c->seg_count].first;
    page_changed();
    if (ui.ink_left) lv_obj_set_width(ui.ink_left, LV_MAX(0, 1000 - ink_used(pad_card())) * U(40) / 1000);
    pad_redraw();
}

static void erase_cancel(lv_event_t *e)
{
    (void)e;
    if (ui.play == PLAY_PAGE) go_play(); else go_chat(ui.room, PX_COMPOSE_PAD);
}

static void erase_confirm(lv_event_t *e)
{
    px_card_t *c = pad_card();
    ui.undo_n[c->page] = 0;
    if (c->page) px_card_clear_page(c); else px_card_clear(c);
    ui.page_saved = false;
    erase_cancel(e);
}

static void send_cb(lv_event_t *e)
{
    (void)e;
    if (hello_picker()) { hello_send(); return; }
    px_model_t *m = px_model();
    px_card_set_text(&ui.card, ui.text);
    ui.card.tune_len = (uint8_t)ui.tune_len;
    ui.card.tune_tempo = (uint8_t)ui.tune_tempo;
    memcpy(ui.card.tune, ui.tune, sizeof ui.card.tune);
    if (px_card_is_empty(&ui.card)) return;
    ui.syllable[0] = 0;
    ui.tune_len = 0;
    px_card_t *copy = malloc(sizeof *copy);
    if (!copy) { cue(PX_SND_FAILED); return; }
    px_msg_t *msg = px_model_add_msg(&m->rooms[ui.room]);
    msg->own = true;
    msg->face = m->face;
    strcpy(msg->name, m->name);
    msg->status = PX_MSG_QUEUED;
    msg->card = copy;
    *msg->card = ui.card;
    submit_card(ui.room, msg);
    if (msg->status == PX_MSG_FAILED) cue(PX_SND_FAILED);
    px_card_clear(&ui.card);
    ui.text[0] = 0;
    ui.undo_n[0] = 0;
    go_chat(ui.room, ui.compose);
}

/* Tapping a drawing in the log copies it onto your own card. */
static void copy_cb(lv_event_t *e)
{
    const px_card_t *c = lv_event_get_user_data(e);
    ui.card = *c;
    ui.card.song=(px_song_t){0};
    ui.card.text_len = 0;
    ui.card.text[0] = 0;
    ui.card.tune_len = 0;
    ui.undo_n[0] = 0;
    go_chat(ui.room, PX_COMPOSE_PAD);
}

/* Tapping a page in the log shows it whole. */
static void view_cb(lv_event_t *e)
{
    const px_msg_t *m = lv_event_get_user_data(e);
    ui.view = m->card;
    snprintf(ui.view_name, sizeof ui.view_name, "%s", m->name);
    ui.page_room = ui.room;
    ui.play = PLAY_VIEW;
    go_play();
}

/* Tapping a tune in the log sings it. */
static void tune_hear_cb(lv_event_t *e)
{
    const px_card_t *c = lv_event_get_user_data(e);
    if (c->song.bpm && st_enabled()) on_studio(&c->song,false);
    else hear(c->tune, c->tune_len, c->tune_tempo);
}

/* A strip showing a tune. */
static lv_obj_t *tune_strip(lv_obj_t *parent, const uint8_t *notes, int count, int w, int h)
{
    box_t *b;
    lv_obj_t *o = box(parent, K_TUNE, &b);
    b->notes = notes;
    b->note_count = count;
    lv_obj_set_size(o, w, h);
    return o;
}

static int reaction(const px_msg_t *m)
{
    if (m->sys || m->covered || m->card->seg_count || m->card->has_pix || m->card->tune_len) return -1;
    return lone_emoji(px_msg_text(m));
}

static unsigned robot_id(const px_msg_t *m)
{
    return px_card_bot_reply(m->card, m->name) ? m->card->robot : 0;
}

static bool same_author(const px_msg_t *a, const px_msg_t *b)
{
    return a->face == b->face && !strcmp(a->name, b->name) && robot_id(a) == robot_id(b);
}

/* Return the optional sender row so the viewer can group cards from newest to oldest. */
static lv_obj_t *add_message(lv_obj_t *log, px_msg_t *m, const px_msg_t *prev, const px_msg_t *next, int effect)
{
    bool viewing = ui.prof->role == PX_ROLE_VIEWER;
    int lw = lv_obj_get_width(log);
    lv_obj_t *wrap = plain(log);
    lv_obj_set_width(wrap, lw);
    lv_obj_set_height(wrap, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(wrap, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_hor(wrap, U(5), 0);
    lv_obj_set_style_pad_row(wrap, U(1), 0);
    lv_obj_set_style_pad_bottom(wrap, U(4), 0);

    lv_obj_t *who = NULL;
    if (m->sys) {
        lv_obj_set_flex_align(wrap, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
        lv_obj_t *notice = box(wrap, K_NOTICE, NULL);
        lv_obj_set_size(notice, LV_MIN(lw - U(12), text_w(m->note) + U(44)), LH + U(2));
        lv_obj_center(label(notice, m->note));
        return who;
    }
    lv_flex_align_t side = m->own ? LV_FLEX_ALIGN_END : LV_FLEX_ALIGN_START;
    lv_obj_set_flex_align(wrap, LV_FLEX_ALIGN_START, side, side);

    /* In a direct conversation the title identifies the other person. Shared
     * rooms and bot messages always retain attribution, even without artwork. */
    bool direct=!viewing && ui.room>=0 && px_model()->rooms[ui.room].kind==PX_ROOM_DIRECT;
    bool same=prev && !prev->sys && prev->own==m->own && same_author(prev,m);
    bool end=!next || next->sys || next->own!=m->own || !same_author(m,next);
    unsigned robot=robot_id(m);
    bool portraits=viewing || !px_model()->hide_chat_avatars;
    int size=U(38), gap=U(5);
    int gutter=portraits ? size+gap : 0;
    if (!viewing) {
        lv_obj_set_style_pad_hor(wrap,U(7),0);
        lv_obj_set_style_pad_bottom(wrap,U(end?10:4),0);
    }
    if ((viewing || !m->own) && !same && (!direct || robot)) {
        who=plain(wrap);
        lv_obj_set_size(who,LV_SIZE_CONTENT,U(16));
        center_row(who,U(4));
        if(m->own) lv_obj_set_style_pad_right(who,gutter,0);
        else lv_obj_set_style_pad_left(who,gutter,0);
        lv_obj_t *name=label(who,m->own?px_model()->name:m->name);
        if(viewing)lv_obj_set_style_text_font(name,px_font_strong(),0);
        lv_obj_set_style_text_color(name,PX_BLACK,0);
        if (!viewing) fit_line(name,lw-U(14)-gutter-(robot?text_w("BOT")+U(4):0));
        if (robot) lv_obj_set_style_text_color(label(who,"BOT"),PX_DARK,0);
    }

    int big=reaction(m);
    bool mail=effect>=0 && effect!=big && ui.prof->fast_partial && lv_tick_elaps(ui.effect_start)<2000;
    int status=-1;
    if (m->own) {
        if (m->status==PX_MSG_QUEUED) status=PIXEON_ICON_SEND;
        if (m->status==PX_MSG_HELD) status=PIXEON_ENVELOPE;
        if (m->status==PX_MSG_DELIVERED) status=PIXEON_ICON_DELIVERED;
        if (m->status==PX_MSG_FAILED) status=PIXEON_ICON_NOT_DELIVERED;
    }
    /* The last outgoing card has its receipt below. Preserve earlier warnings. */
    bool receipt_mail=mail && big<0 && !m->covered && !m->card->hello && m->own && !next && status>=0 && !viewing;
    /* Fixed-width shared cards need the full content column. */
    bool fixed=!viewing && !m->covered && m->card->field_len;
    if (fixed && !receipt_mail) mail=false;
    bool marker=(mail && !receipt_mail) || (status>=0 && (viewing || (next && m->status!=PX_MSG_DELIVERED)));
    lv_obj_t *line=wrap;
    if (portraits || (marker && !fixed)) {
        line=plain(wrap);
        lv_obj_set_size(line,LV_SIZE_CONTENT,LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(line,LV_FLEX_FLOW_ROW);
        lv_obj_set_flex_align(line,LV_FLEX_ALIGN_START,LV_FLEX_ALIGN_END,LV_FLEX_ALIGN_END);
        lv_obj_set_style_pad_column(line,gap,0);
    }
    if (portraits) {
        if (!end) {
            if (m->own) lv_obj_set_style_pad_right(line,gutter,0);
            else lv_obj_set_style_pad_left(line,gutter,0);
        } else if((viewing && m->own) || (direct && !m->own && px_model()->rooms[ui.room].nest_direct)){
            lv_obj_t *slot=plain(line);
            lv_obj_set_size(slot,size,size);
            lv_obj_add_event_cb(slot,nest_portrait,LV_EVENT_DRAW_MAIN,NULL);
        } else if (robot) {
            lv_obj_t *slot=plain(line);
            lv_obj_set_size(slot,size,size);
            box_t *pic;
            lv_obj_t *bot=box(slot,K_ROBOT,&pic);
            pic->face=robot;
            pic->mul=px_s;
            lv_obj_set_size(bot,size,size);
            lv_obj_center(bot);
        } else {
            lv_obj_t *pic=face(line,portrait_of(m));
            lv_obj_set_size(pic,size,size);
            ((box_t *)lv_obj_get_user_data(pic))->own=m->own;
        }
    }
    box_t *speech;
    lv_obj_t *bub=box(line,K_SPEECH,&speech);
    if (line!=wrap && m->own) lv_obj_move_to_index(bub,0);
    if (marker && !fixed) {
        if (mail) {
            box_t *b;
            lv_obj_t *slot=box(line,K_ICON,&b);
            lv_obj_set_size(slot,U(32),U(32));
            b->icon=status;
            b->frame=PX_ART_SMALL;
            b->mul=px_s;
            play(slot,effect,lv_tick_elaps(ui.effect_start));
        } else icon(line,status);
        if (m->own) lv_obj_move_to_index(lv_obj_get_child(line,-1),0);
    }
    if (marker && fixed) icon(wrap,status);
    int available=lw-U(14)-gutter-(marker && !fixed ? U(mail?32:16)+gap : 0);
    speech->own=m->own;
    speech->flat=!viewing && big>=0;
    speech->ring=m->own && !m->covered && big<0 && !m->card->hello &&
        !m->card->field_len && !m->card->page && !m->card->seg_count && !m->card->has_pix && !m->card->tune_len;
    int inset=big>=0 ? 1 : 9;
    lv_obj_set_size(bub,LV_SIZE_CONTENT,LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(bub,LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_left(bub,U(viewing?6:inset),0);
    lv_obj_set_style_pad_right(bub,U(viewing?8:inset),0);
    lv_obj_set_style_pad_top(bub,U(viewing?4:big>=0?1:6),0);
    lv_obj_set_style_pad_bottom(bub,U(viewing?11:big>=0?1:6),0);
    lv_obj_set_style_pad_row(bub,U(2),0);
    int inner=available-U(2*inset);
    if (m->covered) {                                      /* from someone you have not accepted: hidden until you say yes */
        if (viewing) {
            center_row(bub, U(3));
            icon(bub, PIXEON_ICON_LOCK);
            label(bub, px_tr(S_VIEW_HIDDEN));
            return who;
        }
        art(bub, PIXEON_COVERED_CARD, 0, px_s > 1 ? px_s / 2 : 1);
        answers(bub, S_ACCEPT, S_DECLINE, accept_cb, decline_cb, m);
        return who;
    }
    if (m->card->hello && !viewing) {
        const uint8_t *to = m->own ? room_portrait(&px_model()->rooms[ui.room]) : px_model()->outfit;
        lv_obj_t *scene = hello_scene(bub, m->card->hello, portrait_of(m), to, px_s + 1);
        lv_obj_set_clickable(scene, true);
        lv_obj_add_event_cb(scene, hello_replay, LV_EVENT_CLICKED, NULL);
        if (effect == HELLO_EFFECT) hello_play(scene, lv_tick_elaps(ui.effect_start));
        return who;
    }
    if (big >= 0) {
        lv_obj_t *sticker = art(bub, big, pixeon_emoji[big].poster_frame, px_s + 1);
        if (viewing) return who;
        replayable(sticker, big);
        if (effect == big) play(sticker, effect, lv_tick_elaps(ui.effect_start));
        return who;
    }
    if (m->card->field_len) fld_message(bub,m->card,viewing);
    if (m->card->page) {                                   /* a whole-screen drawing, small: a tap shows it whole */
        int cw = viewing ? U(60) : U(90);
        lv_obj_t *img = card_image(bub, m->card, cw, cw * PX_PAGE_H / PX_PAGE_W);
        lv_obj_set_clickable(img, !viewing);
        if (!viewing) lv_obj_add_event_cb(img, view_cb, LV_EVENT_CLICKED, m);
    } else if (m->card->seg_count || m->card->has_pix) {
        int cw = ui.prof->scale >= 2 ? U(180) : PX_CARD_W;                  /* 1.5 px per card unit at 2x */
        if (viewing && m->card->text_len) cw = U(120);   /* leave room for the caption */
        if (!viewing) cw=LV_MIN(cw,inner);
        lv_obj_t *img = card_image(bub, m->card, cw, cw / 2);
        lv_obj_set_clickable(img, !viewing);
        if (!viewing) lv_obj_add_event_cb(img, copy_cb, LV_EVENT_CLICKED, m->card);
    }
    if (m->card->tune_len) {                               /* a tune: a tap sings it */
        lv_obj_t *line2 = plain(bub);
        lv_obj_set_size(line2, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
        center_row(line2, U(4));
        if (m->card->song.bpm && !viewing)
            button(line2,-1,"Mix",U(36),U(27),BTN_OUTLINE,st_remix,m->card);
        else if (viewing) icon(line2, PIXEON_MUSIC_NOTE);
        bool play_key=!viewing && !m->card->song.bpm;
        int strip_w=viewing ? U(120) : LV_MIN(inner-(play_key?0:U(40)),U(play_key?150:120));
        lv_obj_t *strip=tune_strip(line2,m->card->tune,m->card->tune_len,strip_w,U(28));
        ((box_t *)lv_obj_get_user_data(strip))->flat=play_key;
        if (!viewing) {
            lv_obj_set_clickable(strip, true);
            lv_obj_set_ext_click_area(strip, U(6));
            lv_obj_add_event_cb(strip, tune_hear_cb, LV_EVENT_CLICKED, m->card);
        }
    }
    if (m->card->text_len) {
        lv_obj_t *t = label(bub, px_msg_text(m));
        if (viewing) lv_obj_set_style_text_font(t, ui.reading, 0);
        if (speech->ring) lv_obj_set_style_text_color(t,PX_WHITE,0);
        lv_obj_set_style_max_width(t, viewing ? lw-U(28)-gutter : inner-U(18), 0);
        lv_obj_set_style_pad_ver(t, EP / 2, 0);
        lv_obj_set_style_text_line_space(t, EP, 0);
        lv_label_set_long_mode(t, LV_LABEL_LONG_MODE_WRAP);
        if (viewing) {
            /* Keep the latest card readable even with a drawing or explicit line breaks. */
            lv_obj_update_layout(wrap);
            int limit = lv_obj_get_content_height(log);
            if (lv_obj_get_height(wrap) > limit) {
                lv_obj_set_style_text_font(t, ui.font, 0);
                lv_obj_update_layout(wrap);
                int excess = lv_obj_get_height(wrap) - limit;
                if (excess > 0) {
                    int lines = (lv_obj_get_height(t) - excess) / (LH + EP);
                    lv_obj_set_height(t, LV_MAX(1, lines) * (LH + EP));
                    lv_label_set_long_mode(t, LV_LABEL_LONG_MODE_DOTS);
                }
            }
        }
    }
    if (!viewing && m->own && ui.room>=0 && m->status!=PX_MSG_PLAIN) {
        const px_room_t *r=&px_model()->rooms[ui.room];
        if (r->msg_count && m==&r->msgs[r->msg_count-1]) {
            px_str_t key=m->status==PX_MSG_FAILED ? S_UNCONFIRMED :
                         m->status==PX_MSG_HELD ? S_STORED :
                         m->status==PX_MSG_DELIVERED ? S_DELIVERED : S_PENDING;
            lv_obj_t *stamp=plain(wrap);
            lv_obj_set_size(stamp,LV_SIZE_CONTENT,LV_SIZE_CONTENT);
            center_row(stamp,U(4));
            lv_obj_set_style_pad_top(stamp,U(3),0);
            lv_obj_set_style_pad_right(stamp,gutter,0);
            if (receipt_mail) {
                lv_obj_t *slot=icon(stamp,status);
                lv_obj_set_size(slot,U(32),U(32));
                play(slot,effect,lv_tick_elaps(ui.effect_start));
            } else if (status>=0) icon(stamp,status);
            lv_obj_set_style_text_color(label(stamp,px_tr(key)),PX_BLACK,0);
        }
    }
    return who;
}

/* The emoji picker: three pages of 28, in place of the drawing pad. */
static void build_picker(lv_obj_t *comp, int y, int h)
{
    const struct { const char *name; int first, count; } pages[4] = {
        { px_tr(S_PIGEONS), PIXEON_LOVE, 24 }, { px_tr(S_MOODS), PIXEON_SMILE, 19 }, { px_tr(S_THINGS), PIXEON_HEART, 22 },
        { px_tr(S_POKES), 0, 0 },
    };
    lv_obj_t *tabs = box(comp, K_DECK, NULL);
    lv_obj_set_pos(tabs, 0, y);
    lv_obj_set_size(tabs, ui.W, U(26));
    lv_obj_set_flex_flow(tabs, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(tabs, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    int n = px_model()->rooms[ui.room].kind == PX_ROOM_DIRECT && !px_model()->rooms[ui.room].nest_direct ? 4 : 3;
    for (int i = 0; i < n; i++) {
        lv_obj_t *t = button(tabs, -1, pages[i].name, (ui.W - U(n == 4 ? 10 : 20)) / n, U(22), BTN_OUTLINE, emoji_tab_cb, (void *)(intptr_t)i);
        ((box_t *)lv_obj_get_user_data(t))->checked = i == ui.emoji_tab; show_state(t);
    }
    if (hello_picker()) { hello_grid(comp, y + U(26), h - U(26)); return; }
    int cols = 7, cw = ui.W / cols, chh = (h - U(26)) / 4;
    for (int i = 0; i < pages[ui.emoji_tab].count; i++) {
        int id = pages[ui.emoji_tab].first + i;
        box_t *cb;
        lv_obj_t *c = box(comp, K_ROW, &cb);
        cb->outline = true;                        /* a pressed emoji keeps its greys: inverting it costs the panel a slow trip from black */
        lv_obj_set_pos(c, (ui.W - cols * cw) / 2 + (i % cols) * cw, y + U(26) + (i / cols) * chh);
        lv_obj_set_size(c, cw, chh);
        lv_obj_center(art(c, id, pixeon_emoji[id].poster_frame, px_s));
        pressable(c, emoji_pick_cb, (void *)(intptr_t)id);
    }
}


/* ------------------------------------------------------------------ */
/* keyboard                                                            */
/* ------------------------------------------------------------------ */

enum { KEY_SHIFT = 1, KEY_BACK, KEY_LETTERS, KEY_SIGNS, KEY_ACCENTS, KEY_SPACE, KEY_MODE, KEY_MORE, KEY_HAN, KEY_RAW };

/* Three rows of plain keys per layer; the third row sits between shift and backspace. */
static const char *const key_rows[3][3] = {
    { "qwertyuiop", "asdfghjkl", "zxcvbnm" },
    { "1234567890", "-/:;()&@\"", ".,?!'#=" },
    { "àáâäãåæçñß", "èéêëìíîïœ", "òóôöùúü" },
};
/* The bottom row: text typed as it stands, or a KEY_ action; widths in tenths of the row. */
typedef struct { const char *text; int action, tenths; } px_keyboard_key_t;
static const px_keyboard_key_t key_bottom[3][8] = {
    { { "123", KEY_SIGNS, 15 },   { "áü", KEY_ACCENTS, 15 }, { ",", 0, 10 }, { " ", KEY_SPACE, 40 }, { ".", 0, 10 }, { "?", 0, 10 } },
    { { "abc", KEY_LETTERS, 15 }, { "áü", KEY_ACCENTS, 15 }, { "_", 0, 10 }, { " ", KEY_SPACE, 40 }, { "€", 0, 10 }, { "*", 0, 10 } },
    { { "abc", KEY_LETTERS, 15 }, { "123", KEY_SIGNS, 15 },  { "õ", 0, 10 }, { "û", 0, 10 }, { " ", KEY_SPACE, 20 }, { "¿", 0, 10 }, { "¡", 0, 10 }, { "ø", 0, 10 } },
};

static int utf8_len(const char *s)
{
    unsigned char c = (unsigned char)*s;
    return c < 0x80 ? 1 : c < 0xE0 ? 2 : c < 0xF0 ? 3 : 4;
}

/* One character in capitals: ASCII and the accented Latin letters the keyboard has. */
static void upper(const char *in, char out[5])
{
    int n = utf8_len(in);
    memcpy(out, in, (size_t)n);
    out[n] = 0;
    unsigned char a = (unsigned char)in[0], b = (unsigned char)in[1];
    if (n == 1 && a >= 'a' && a <= 'z') out[0] = (char)(a - 32);
    else if (n == 2 && a == 0xC3 && b >= 0xA0 && b <= 0xBE && b != 0xB7) out[1] = (char)(b - 0x20);   /* à..þ; ß has no capital */
    else if (n == 2 && a == 0xC5 && b == 0x93) out[1] = (char)0x92;                                    /* œ */
}

/* The keyboard changed layer: rebuild the screen it is on. */
static void rekey(void) { if(bc_editing())go_play(); else if (ui.join) go_join(); else go_chat(ui.room, PX_COMPOSE_KEYS); }

static bool composing_han(void)
{
    return px_lang() == 5 && !ui.latin && !ui.key_layer && !ui.key_shift;
}

/* Each indexed Han character occupies three UTF-8 bytes. Only invalidate
 * changed candidates while spelling, leaving the field and keys alone. */
static void candidates(void)
{
    const char *chars = "";
    for (size_t i = 0; i < sizeof pinyin / sizeof *pinyin; i++)
        if (!strcmp(ui.syllable, pinyin[i].syllable)) { chars = pinyin[i].chars; break; }
    size_t n = strlen(chars) / 3;
    if (ui.candidate_page * 5 >= n) ui.candidate_page = 0;
    for (int i = 0; i < 7; i++) {
        char text[12] = "";
        size_t index = ui.candidate_page * 5 + i - 1;
        if (!i) snprintf(text, sizeof text, "%s", ui.syllable[0] ? ui.syllable : px_tr(S_PINYIN));
        else if (i == 6) { if (n > 5) strcpy(text, ">"); }
        else if (index < n) memcpy(text, chars + index * 3, 3);
        box_t *b = lv_obj_get_user_data(ui.candidate[i]);
        if (strcmp(text, b->cap)) {
            strcpy(b->cap, text);
            lv_obj_invalidate(ui.candidate[i]);
        }
    }
}

static void key_track(lv_event_t *e)
{
    lv_indev_t *in = lv_indev_active();
    if (!in) return;
    lv_point_t p;
    lv_indev_get_point(in, &p);
    if (lv_event_get_code(e) == LV_EVENT_PRESSED) {
        ui.key_start = p;
        ui.key_cancel = false;
    } else if (abs(p.x - ui.key_start.x) > U(10) || abs(p.y - ui.key_start.y) > U(12)) {
        ui.key_cancel = true;
    }
}

static void key_cb(lv_event_t *e)
{
    if (ui.key_cancel) return;
    cue(PX_SND_TAP);
    lv_obj_t *o = lv_event_get_target_obj(e);
    int action = (int)(intptr_t)lv_event_get_user_data(e);
    const char *cap = ((box_t *)lv_obj_get_user_data(o))->cap;
    if (composing_han()) {
        size_t n = strlen(ui.syllable);
        if (action == KEY_MORE) { ui.candidate_page++; candidates(); return; }
        ui.candidate_page = 0;
        if (action == KEY_BACK && n) {
            ui.syllable[n-1] = 0;
            candidates();
            return;
        }
        if (!action && cap[0] >= 'a' && cap[0] <= 'z') {
            if (n < sizeof ui.syllable - 1) { ui.syllable[n] = cap[0]; ui.syllable[n+1] = 0; }
            candidates();
            return;
        }
        if (action == KEY_HAN || action == KEY_RAW || (action == KEY_SPACE && n)) {
            if (!n) return;
            if (action == KEY_SPACE) cap = ((box_t *)lv_obj_get_user_data(ui.candidate[1]))->cap;
            if (!*cap) return;
            px_ui_text_input(cap);
            ui.syllable[0] = 0;
            candidates();
            return;
        }
        if (n) { ui.syllable[0] = 0; candidates(); }
    }
    switch (action) {
    case KEY_MODE:    ui.latin = !ui.latin; ui.key_shift = false; rekey(); return;
    case KEY_SHIFT:   ui.key_shift = !ui.key_shift; rekey(); return;
    case KEY_LETTERS: ui.key_layer = 0; rekey(); return;
    case KEY_SIGNS:   ui.key_layer = 1; ui.key_shift = false; rekey(); return;
    case KEY_ACCENTS: ui.key_layer = 2; rekey(); return;
    case KEY_BACK:    px_ui_backspace(); return;
    case KEY_SPACE:   px_ui_text_input(" "); return;
    default: break;
    }
    px_ui_text_input(cap);
    /* Shift lasts for one letter; an accented letter is one visit to that layer. */
    if (ui.key_shift || ui.key_layer == 2) {
        ui.key_shift = false;
        ui.key_layer = 0;
        rekey();
    }
}

/* A key owns its entire cell. Commit on release, without flashing the key. */
static lv_obj_t *key(lv_obj_t *comp, int x, int y, int w, int h, const char *text, int icon_id, int action, bool on)
{
    box_t *b;
    lv_obj_t *o = box(comp, K_BUTTON, &b);
    b->tile = true;
    lv_obj_set_pos(o, x, y);
    lv_obj_set_size(o, w, h);
    if (icon_id >= 0) b->glyph = icon_id + 1;                               /* a drawn key symbol */
    else snprintf(b->cap, sizeof b->cap, "%s", text);
    b->checked = on;
    b->key = true;
    lv_obj_set_clickable(o, true);
    lv_obj_add_event_cb(o, key_track, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(o, key_track, LV_EVENT_PRESSING, NULL);
    lv_obj_add_event_cb(o, key_cb, LV_EVENT_CLICKED, (void *)(intptr_t)action);
    return o;
}

static void build_keys(lv_obj_t *comp, int y, int h)
{
    if (composing_han()) {
        for (int i = 0; i < 7; i++) {
            int x = i ? (i+1) * ui.W / 8 : 0;
            int action = i == 0 ? KEY_RAW : i == 6 ? KEY_MORE : KEY_HAN;
            ui.candidate[i] = key(comp, x, y, (i+2) * ui.W / 8 - x, U(26), "", -1, action, false);
        }
        candidates();
        y += U(26);
        h -= U(26);
    }
    int rh = h / 4, unit = ui.W / 10, x0 = 0;
    char cap[5];
    lv_obj_t *ground = box(comp, K_DECK, NULL);
    lv_obj_set_pos(ground, 0, y - U(1));
    lv_obj_set_size(ground, ui.W, h + U(3));
    lv_obj_set_clickable(ground, false);
    for (int r = 0; r < 3; r++) {
        const char *row = key_rows[ui.key_layer][r];

        int x = r == 2 ? unit * 3 / 2 : 0;
        if (r == 2) {
            if (ui.key_layer == 1) key(comp, x0, y + r * rh, unit * 3 / 2, rh, "+", -1, 0, false);
            else key(comp, x0, y + r * rh, unit * 3 / 2, rh, "⇧", PX_IC_SHIFT, KEY_SHIFT, ui.key_shift);
            key(comp, x0 + unit * 17 / 2, y + r * rh, unit * 3 / 2, rh, "⌫", PX_IC_BACKSPACE, KEY_BACK, false);
        }
        for (const char *p = row; *p; p += utf8_len(p)) {
            if (ui.key_shift) upper(p, cap); else { memcpy(cap, p, (size_t)utf8_len(p)); cap[utf8_len(p)] = 0; }
            int w = r == 1 && (!x || x + unit * 2 > ui.W) ? unit * 3 / 2 : unit;
            key(comp, x, y + r * rh, w, rh, cap, -1, 0, false);
            x += w;
        }
    }
    int x = x0;
    for (int i = 0; i < 8 && key_bottom[ui.key_layer][i].text; i++) {
        const px_keyboard_key_t *k = &key_bottom[ui.key_layer][i];
        int w = unit * k->tenths / 10;
        if (!k->action && ui.key_shift) upper(k->text, cap); else snprintf(cap, sizeof cap, "%s", k->text);
        bool mode = px_lang() == 5 && !ui.key_layer && i == 1;
        const char *caption = mode ? (ui.latin ? px_tr(S_HAN) : "abc") : cap;
        key(comp, x, y + 3 * rh, w, h - 3 * rh, caption, -1, mode ? KEY_MODE : k->action, false);
        x += w;
    }
}

static void keys_toggle_cb(lv_event_t *e) { (void)e; go_chat(ui.room, ui.compose == PX_COMPOSE_KEYS ? PX_COMPOSE_NONE : PX_COMPOSE_KEYS); }

/* A public send can move from queued to plain almost immediately. Allow
 * that flight to finish. Only a real acknowledgement starts the return. */
static void chat_effect(const px_room_t *r, bool entering)
{
    int i = r->msg_count - 1;
    const px_msg_t *last = i >= 0 ? &r->msgs[i] : NULL;
    int status = last ? last->status : PX_MSG_PLAIN;
    if (!entering && ui.last_sequence == r->sequence) {
        if (ui.last_status == status) return;
        ui.last_status = status;
        if (ui.effect == HELLO_EFFECT) return;
        if (status == PX_MSG_PLAIN && ui.effect == PIXEON_SENDING) return;
    }
    ui.last_sequence = r->sequence;
    ui.last_status = status;
    ui.effect_start = lv_tick_get();
    ui.effect_index = i;
    ui.effect = -1;
    if (last && !last->sys && !last->covered && last->card && last->card->hello) {
        ui.effect = HELLO_EFFECT;
        return;
    }
    if (entering) {
        /* Only replay the most recent sticker on entry, never the whole log. */
        for (; i >= 0; --i) {
            int id = reaction(&r->msgs[i]);
            if (id >= 0) { ui.effect = id; ui.effect_index = i; break; }
        }
    } else if (last && !last->sys) {
        if (!last->own) {
            ui.effect = reaction(last);
            if (ui.effect < 0) ui.effect = PIXEON_NEW_MESSAGE;
        } else if (status == PX_MSG_FAILED) ui.effect = PIXEON_NOT_DELIVERED;
        else if (status == PX_MSG_DELIVERED) ui.effect = PIXEON_DELIVERED;
        else if (status != PX_MSG_HELD) ui.effect = PIXEON_SENDING;
    }
}

/* The read-only board has no on-screen targets. The header belongs to both
 * columns, leaving the rest of the height to the latest complete cards. */
static void viewer_divider(lv_obj_t *parent, int x, int height)
{
    lv_obj_t *rule = plain(parent);
    lv_obj_set_pos(rule, x, 0);
    lv_obj_set_size(rule, U(2), height);
    lv_obj_set_style_bg_color(rule, PX_BLACK, 0);
    lv_obj_set_style_bg_opa(rule, LV_OPA_COVER, 0);
}

static lv_obj_t *viewer_text(lv_obj_t *parent, const char *text, int width, const lv_font_t *font)
{
    lv_obj_t *t = label(parent, text);
    lv_obj_set_style_text_font(t, font, 0);
    lv_obj_set_width(t, width);
    lv_obj_set_height(t, font->line_height);
    lv_label_set_long_mode(t, LV_LABEL_LONG_MODE_DOTS);
    return t;
}

#include "px_nest_screen.inc"
static void viewer_log(lv_obj_t *log, px_room_t *room)
{
    lv_obj_update_layout(log);
    if (!room->msg_count) { viewer_empty(log); return; }
    lv_obj_set_style_pad_top(log, U(4), 0);
    int space = lv_obj_get_height(log) - U(4);
    lv_obj_t *next_sender = NULL;
    int latest=LV_MAX(0,room->msg_count-1-wall_back);
    for (int i = latest; i >= 0; i--) {
        px_msg_t *m = &room->msgs[i];
        lv_obj_t *sender = add_message(log, m, NULL, NULL, -1);
        lv_obj_t *entry = lv_obj_get_child(log, -1);
        lv_obj_update_layout(entry);
        /* Keep the first visible name even when the group starts off-screen. */
        bool merge = sender && next_sender && m->own==room->msgs[i+1].own && same_author(m, &room->msgs[i + 1]);
        int cost = lv_obj_get_height(entry);
        if (merge) cost -= lv_obj_get_height(next_sender) + U(1);
        if (cost > space && i != latest) {
            lv_obj_delete(entry);
            break;
        }
        if (merge) lv_obj_delete(next_sender);
        next_sender = sender;
        space -= cost;
        lv_obj_move_to_index(entry, 0);
        if (space < LH) break;
    }
}

static void show_viewer(int room_index)
{
    px_model_t *m = px_model();
    if (!m->room_count) return;
    if (room_index < 0 || room_index >= m->room_count) room_index = 0;
    if (ui.room != room_index && on_open) on_open(room_index);
    if(wall_room!=room_index) wall_back=0;
    wall_back=LV_MIN(wall_back,LV_MAX(0,m->rooms[room_index].msg_count-1));
    wall_room=room_index; wall_info=false;
    ui.room = room_index;
    ui.play = 0;
    ui.join = false;
    ui.compose = PX_COMPOSE_NONE;
    drop_overlay();
    px_room_t *r = &m->rooms[ui.room];
    r->unread = 0;
    ui.pen = ui.ink = NULL;
    ui.pad_img = ui.pad_text = ui.field_label = NULL;
    lv_obj_clean(ui.body);
    phase=W_THREAD;
    viewer_header(m,r);
    int footer=U(ui.prof->touch?54:26), h=lv_obj_get_height(ui.body)-footer;
    lv_obj_t *log=plain(ui.body);
    lv_obj_set_size(log,ui.W,h);
    lv_obj_set_flex_flow(log,LV_FLEX_FLOW_COLUMN);
    viewer_log(log,r);
    wall_footer(h,footer);
}

/* The list was scrolled to its top and the chat has older messages than it shows: show more. */
static void older_cb(lv_event_t *e)
{
    lv_obj_t *log = lv_event_get_target_obj(e);
    if (ui.log_first <= 0 || lv_obj_get_scroll_top(log) > 0 || lv_obj_get_scroll_bottom(log) <= 0) return;
    ui.log_extra += 12;
    ui.log_keep = lv_obj_get_scroll_bottom(log);
    go_chat(ui.room, ui.compose);
}

/* A button showing a drawn symbol. */
static lv_obj_t *glyph_button(lv_obj_t *parent, px_icon_t id, int w, int h, lv_event_cb_t cb, void *user)
{
    box_t *g;
    int gw, gh;
    lv_obj_t *o = button(parent, -1, NULL, w, h, BTN_OUTLINE, cb, user);
    lv_obj_t *mark = box(o, K_GLYPH, &g);
    g->icon = id;
    px_icon_size(id, 1, &gw, &gh);
    lv_obj_set_size(mark, gw, gh);
    return o;
}

static void expand_cb(lv_event_t *e) { (void)e; go_page(ui.room); }

/* Pens, shades, undo and clear, for whichever pad is open; `expand` adds the way to the whiteboard. */
static void clear_cb(lv_event_t *e)
{
    (void)e;
    if (!pad_card()->seg_count && !pad_card()->has_pix) return;
    ui.erase_prompt = true;
    if (ui.play == PLAY_PAGE) go_play(); else go_chat(ui.room, PX_COMPOSE_PAD);
}
static void tools_row(lv_obj_t *comp, int y, int h, bool expand)
{
    lv_obj_t *tools = box(comp, K_DECK, NULL);
    lv_obj_set_pos(tools, 0, y);
    lv_obj_set_size(tools, ui.W, h);
    lv_obj_set_flex_flow(tools, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(tools, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    if (ui.erase_prompt) {
        label(tools, px_tr(S_ERASE_ART));
        answers(tools, S_DELETE, S_CANCEL, erase_confirm, erase_cancel, NULL);
        ui.erase_prompt = false;
        return;
    }
    lv_obj_t *t;
    t = button(tools, PIXEON_ICON_FINE_PEN, NULL, U(25), U(24), BTN_OUTLINE, tool_cb, (void *)(intptr_t)1);
    if (ui.tool_width == 1) select_tool(&ui.pen, t);
    t = button(tools, PIXEON_ICON_BOLD_PEN, NULL, U(25), U(24), BTN_OUTLINE, tool_cb, (void *)(intptr_t)3);
    if (ui.tool_width == 3) select_tool(&ui.pen, t);
    for (int sh = 3; sh >= 0; sh--) {
        box_t *sb;
        lv_obj_t *sw = box(tools, K_SWATCH, &sb);
        sb->shade = sh;
        if (ui.shade == sh) select_tool(&ui.ink, sw);
        lv_obj_set_size(sw, U(24), U(24));
        lv_obj_set_ext_click_area(sw, U(1));
        lv_obj_set_clickable(sw, true);
        lv_obj_add_event_cb(sw, shade_cb, LV_EVENT_CLICKED, (void *)(intptr_t)sh);
    }
    button(tools, PIXEON_ICON_UNDO, NULL, U(25), U(24), BTN_OUTLINE, undo_cb, NULL);
    button(tools, PIXEON_ICON_CLEAR, NULL, U(25), U(24), BTN_OUTLINE, clear_cb, NULL);
    if (expand) glyph_button(tools, PX_IC_EXPAND, U(25), U(24), expand_cb, NULL);
}

/* ---- tune composer ---- */

static void tune_toggle_cb(lv_event_t *e) { (void)e; go_chat(ui.room, ui.compose == PX_COMPOSE_TUNE ? PX_COMPOSE_NONE : PX_COMPOSE_TUNE); }
static void tune_changed(void)
{
    if (!ui.tune_strip) return;
    ((box_t *)lv_obj_get_user_data(ui.tune_strip))->note_count = ui.tune_len;
    lv_label_set_text_fmt(ui.tune_count, "%d/%d", ui.tune_len, PX_TUNE_MAX);
    lv_obj_invalidate(ui.tune_strip);
}
/* A key of the scale, or the rest (pitch 0): the note joins the tune and is heard at once. */
static void note_cb(lv_event_t *e)
{
    if (ui.tune_len >= PX_TUNE_MAX) return;
    uint8_t note = PX_NOTE((int)(intptr_t)lv_event_get_user_data(e), ui.tune_code);
    ui.tune[ui.tune_len++] = note;
    if (PX_NOTE_PITCH(note)) hear(&note, 1, ui.tune_tempo);
    tune_changed();
}
static void tune_back_cb(lv_event_t *e) { (void)e; if (ui.tune_len) { ui.tune_len--; tune_changed(); } }
static void tune_play_cb(lv_event_t *e) { (void)e; hear(ui.tune, ui.tune_len, ui.tune_tempo); }
static void tune_length_cb(lv_event_t *e)
{
    ui.tune_code = (int)(intptr_t)lv_event_get_user_data(e);
    select_tool(&ui.duration, lv_event_get_target_obj(e));
}

static void tune_tempo_cb(lv_event_t *e)
{
    ui.tune_tempo = (int)(intptr_t)lv_event_get_user_data(e);
    select_tool(&ui.tempo, lv_event_get_target_obj(e));
}

/* Play each note immediately. The selection controls act on release. */
static lv_obj_t *tune_key(lv_obj_t *comp, int x, int y, int w, int h, const char *text, int icon_id, lv_event_cb_t cb, void *user)
{
    box_t *b;
    lv_obj_t *o = box(comp, K_BUTTON, &b);
    b->tile = true;
    lv_obj_set_pos(o, x, y);
    lv_obj_set_size(o, w, h);
    if (icon_id >= 0) b->glyph = icon_id + 1;
    else snprintf(b->cap, sizeof b->cap, "%s", text);
    b->key = true;
    lv_obj_set_clickable(o, true);
    lv_obj_add_event_cb(o, cb, cb == note_cb ? LV_EVENT_PRESSED : LV_EVENT_CLICKED, user);
    return o;
}

/* The composer: the tune so far, eight keys of a scale, and a row to shape and hear it. */
static void build_composer(lv_obj_t *comp, int y, int h)
{
    static const uint8_t scale[8] = { 4, 6, 8, 9, 11, 13, 15, 16 };       /* C5 to C6 */
    lv_obj_t *ground = box(comp, K_DECK, NULL);
    lv_obj_set_pos(ground, 0, y);
    lv_obj_set_size(ground, ui.W, h);
    int strip_h = U(30), row_h = (h - strip_h - U(7)) / 3;
    ui.tune_strip = tune_strip(comp, ui.tune, ui.tune_len, ui.W - U(104), strip_h);
    lv_obj_set_pos(ui.tune_strip, U(4), y + U(3));
    ui.tune_count = label(comp, "");
    lv_obj_set_pos(ui.tune_count, ui.W - U(97), y + U(3) + (strip_h - LH) / 2);
    lv_obj_t *studio=button(comp,-1,"Studio",U(54),U(28),BTN_OUTLINE,st_open,NULL);
    lv_obj_set_pos(studio,ui.W-U(56),y+U(4));
    tune_changed();
    y += strip_h + U(5);
    for (int i = 0; i < 8; i++) {
        char cap[2] = { (char)('1' + i), 0 };
        tune_key(comp, i * ui.W / 8, y, (i+1) * ui.W / 8 - i * ui.W / 8, row_h, cap, -1, note_cb, (void *)(intptr_t)scale[i]);
    }
    y += row_h;
    int unit = ui.W / 6;
    tune_key(comp, 0, y, unit, row_h, NULL, PX_IC_PLAYBACK, tune_play_cb, NULL);
    tune_key(comp, unit, y, unit, row_h, NULL, PX_IC_REST, note_cb, NULL);
    tune_key(comp, unit * 5, y, unit, row_h, NULL, PX_IC_BACKSPACE, tune_back_cb, NULL);
    for (int i = 0; i < 3; i++) {
        static const int duration[] = {0, 1, 3}, tempo[] = {36, 24, 16};
        lv_obj_t *t = tune_key(comp, (i+2)*unit, y, unit, row_h, NULL, PX_IC_NOTE1+i, tune_length_cb, (void *)(intptr_t)duration[i]);
        if (duration[i] == ui.tune_code) { ui.duration = t; ((box_t *)lv_obj_get_user_data(t))->checked = true; }
        t = tune_key(comp, i*2*unit, y+row_h, 2*unit, row_h, px_tr(S_SLOW+i), -1, tune_tempo_cb, (void *)(intptr_t)tempo[i]);
        if (tempo[i] == ui.tune_tempo) { ui.tempo = t; ((box_t *)lv_obj_get_user_data(t))->checked = true; }
    }
}

/* ---- whiteboard: a drawing the size of the screen ---- */

static void page_back_cb(lv_event_t *e)
{
    (void)e;
    if (ui.page_room >= 0) go_chat(ui.page_room, PX_COMPOSE_PAD);
    else go_home(ui.menu == S_LOCK_SCREEN ? PX_TAB_MENU : PX_TAB_PLAY);
}

/* Makes the drawing this birb's lock screen picture. */
static void page_lock_cb(lv_event_t *e)
{
    (void)e;
    px_model_t *m = px_model();
    if (!ui.page.seg_count) return;
    if (!m->lock_card) m->lock_card = malloc(sizeof *m->lock_card);
    if (!m->lock_card) return;
    *m->lock_card = ui.page;
    m->lock_pic = PX_LOCKPIC_MINE;
    if (on_lock_drawing) on_lock_drawing(m->lock_card);
    cue(PX_SND_DELIVERED);
    ui.page_saved = true;
    go_play();
}

static void page_send_cb(lv_event_t *e)
{
    (void)e;
    px_model_t *m = px_model();
    if (ui.page_room < 0 || ui.page_room >= m->room_count || !ui.page.seg_count) return;
    px_card_t *copy = malloc(sizeof *copy);
    if (!copy) { cue(PX_SND_FAILED); return; }
    px_msg_t *msg = px_model_add_msg(&m->rooms[ui.page_room]);
    msg->own = true;
    msg->face = m->face;
    strcpy(msg->name, m->name);
    msg->status = PX_MSG_QUEUED;
    msg->card = copy;
    *msg->card = ui.page;
    submit_card(ui.page_room, msg);
    if (msg->status == PX_MSG_FAILED) cue(PX_SND_FAILED);
    px_card_clear_page(&ui.page);
    ui.undo_n[1] = 0;
    go_chat(ui.page_room, PX_COMPOSE_NONE);
}

/* Readies the pad's picture at w x h, and puts it on `parent`. */
static void pad_place(lv_obj_t *parent, int w, int h, int x, int y)
{
    if (ui.pad_w != w || ui.pad_h != h) {
        free(ui.pad_shade); free(ui.pad_l8);
        ui.pad_shade = malloc((size_t)w * h);
        ui.pad_l8 = malloc((size_t)w * h);
        ui.pad_w = w; ui.pad_h = h;
        l8_dsc(&ui.pad_dsc, ui.pad_l8, w, h);
    }
    ui.pad_img = lv_image_create(parent);
    lv_obj_set_gesture_bubble(ui.pad_img,false);   /* a stroke across the pad is a stroke */
    lv_image_set_src(ui.pad_img, &ui.pad_dsc);
    lv_obj_set_pos(ui.pad_img, x, y);
    lv_obj_set_clickable(ui.pad_img, true);
    lv_obj_add_event_cb(ui.pad_img, pad_cb, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(ui.pad_img, pad_cb, LV_EVENT_PRESSING, NULL);
    lv_obj_add_event_cb(ui.pad_img, pad_cb, LV_EVENT_RELEASED, NULL);
}

void px_ui_show_page(int room_index)
{
    if (ui.prof->role == PX_ROLE_VIEWER) return;
    if (ui.room != -1 && on_open) on_open(-1);
    ui.stroke_active = false;
    ui.room = -1;
    ui.join = false;
    ui.play = PLAY_PAGE;
    ui.page_room = room_index;
    drop_overlay();
    if (!ui.page.page) px_card_clear_page(&ui.page);
    ui.pen = ui.ink = NULL;
    ui.pad_img = ui.pad_text = ui.field_label = ui.tune_strip = NULL;
    topbar(px_tr(S_WHITEBOARD), PIXEON_TOOL_WHITEBOARD, page_back_cb, NULL);
    lv_obj_clean(ui.body);

    /* The page as large as it goes above the tools and the buttons. */
    int bh = lv_obj_get_height(ui.body), tools_h = U(26), act_h = U(30);
    int room = bh - tools_h - act_h - U(1);
    int pw = LV_MIN(ui.W, room * PX_PAGE_W / PX_PAGE_H) & ~3;
    int ph = pw * PX_PAGE_H / PX_PAGE_W;
    lv_obj_t *pad = box(ui.body, K_PAD, NULL);
    lv_obj_set_pos(pad, 0, 0);
    lv_obj_set_size(pad, ui.W, room);
    pad_place(pad, pw, ph, (ui.W - pw) / 2, (room - ph) / 2);
    pad_redraw();
    tools_row(ui.body, room, tools_h, false);

    lv_obj_t *act = box(ui.body, K_BAR, NULL);
    lv_obj_set_pos(act, 0, room + tools_h);
    lv_obj_set_size(act, ui.W, bh - room - tools_h);
    lv_obj_t *lock = button(act, PIXEON_ICON_LOCK, px_tr(ui.page_saved ? S_LOCK_SAVED : S_USE_LOCK),
                            LV_MAX(text_w(px_tr(S_USE_LOCK)), text_w(px_tr(S_LOCK_SAVED))) + U(34), U(24), BTN_OUTLINE, page_lock_cb, NULL);
    ui.lock_caption = lv_obj_get_child(lock, -1);
    lv_obj_align(lock, LV_ALIGN_LEFT_MID, U(4), 0);
    /* how much more can be drawn: a message carries only so much */
    lv_obj_t *track = box(act, K_FIELD, NULL);
    lv_obj_set_size(track, U(44), U(8));
    int left = LV_MAX(text_w(px_tr(S_USE_LOCK)), text_w(px_tr(S_LOCK_SAVED))) + U(38);
    int right = room_index >= 0 ? ui.W - LV_MAX(U(56), text_w(px_tr(S_SEND)) + U(31)) - U(4) : ui.W;
    lv_obj_align(track, LV_ALIGN_LEFT_MID, (left + right - U(44)) / 2, 0);
    ui.ink_left = plain(track);
    lv_obj_set_pos(ui.ink_left, U(2), U(2));
    lv_obj_set_size(ui.ink_left, LV_MAX(0, 1000 - ink_used(&ui.page)) * U(40) / 1000, U(4));
    lv_obj_set_style_bg_color(ui.ink_left, PX_BLACK, 0);
    lv_obj_set_style_bg_opa(ui.ink_left, LV_OPA_COVER, 0);
    if (room_index >= 0) {
        lv_obj_t *send = button(act, PIXEON_ICON_SEND, px_tr(S_SEND), LV_MAX(U(56), text_w(px_tr(S_SEND)) + U(31)), U(24), BTN_MAIN, page_send_cb, NULL);
        lv_obj_align(send, LV_ALIGN_RIGHT_MID, -U(4), 0);
    }
}

/* Draw on a page somebody sent: it becomes the page on the whiteboard. */
static void view_draw_cb(lv_event_t *e)
{
    (void)e;
    if (ui.view) { ui.undo_n[1] = 0; ui.page = *ui.view; ui.page.song=(px_song_t){0}; ui.page.text_len = 0; ui.page.text[0] = 0; ui.page.tune_len = 0; }
    go_page(ui.page_room);
}
static void view_back_cb(lv_event_t *e) { (void)e; go_chat(ui.page_room, PX_COMPOSE_NONE); }

/* A page from the log, whole. */
static void show_view(void)
{
    if (!ui.view) { px_ui_show_home(PX_TAB_CHATS); return; }
    if (ui.room != -1 && on_open) on_open(-1);
    ui.room = -1;
    ui.join = false;
    ui.play = PLAY_VIEW;
    drop_overlay();
    ui.pad_img = ui.pad_text = ui.field_label = ui.tune_strip = ui.ink_left = NULL;
    topbar(ui.view_name, -1, view_back_cb, NULL);
    lv_obj_clean(ui.body);
    int bh = lv_obj_get_height(ui.body), act_h = U(30), room = bh - act_h;
    int pw = LV_MIN(ui.W, room * PX_PAGE_W / PX_PAGE_H) & ~3;
    int ph = pw * PX_PAGE_H / PX_PAGE_W;
    lv_obj_t *pad = box(ui.body, K_PAD, NULL);
    lv_obj_set_size(pad, ui.W, room);
    lv_obj_set_pos(card_image(pad, ui.view, pw, ph), (ui.W - pw) / 2, (room - ph) / 2);
    lv_obj_t *act = box(ui.body, K_BAR, NULL);
    lv_obj_set_pos(act, 0, room);
    lv_obj_set_size(act, ui.W, act_h);
    lv_obj_center(button(act, PIXEON_ICON_DRAW_TOGGLE, px_tr(S_WHITEBOARD), text_w(px_tr(S_WHITEBOARD)) + U(34), U(24), BTN_OUTLINE, view_draw_cb, NULL));
    ui.view = NULL;                                        /* the message may go; the picture on screen is a copy */
}

void px_ui_open_chat(int room_index, int compose)
{
    px_model_t *m = px_model();
    if (room_index < 0 || room_index >= m->room_count) return;
    if (ui.prof->role == PX_ROLE_VIEWER) { show_viewer(room_index); return; }
    px_room_t *r = &m->rooms[room_index];
    char buf[64];
    ui.stroke_active = false;
    bool pad_open = compose == PX_COMPOSE_PAD;
    if (ui.room != room_index || compose != PX_COMPOSE_KEYS) ui.syllable[0] = 0;
    if (ui.room != room_index || compose != PX_COMPOSE_EMOJI || r->kind != PX_ROOM_DIRECT) {
        if (ui.emoji_tab == HELLO_TAB) ui.emoji_tab = 0;
    }
    if (ui.emoji_tab != HELLO_TAB) ui.hello = 0;
    chat_effect(r, ui.room != room_index || ui.overlay);
    ui.join = false;
    if (ui.room != room_index) ui.log_extra = ui.log_keep = 0;
    if (ui.room != room_index && on_open) on_open(room_index);
    ui.room = room_index;
    ui.play = 0;
    ui.compose = compose;
    drop_overlay();
    r->unread = 0;
    ui.pen = ui.ink = NULL;
    ui.pad_img = ui.pad_text = ui.field_label = ui.tune_strip = ui.ink_left = NULL;
    lv_obj_clean(ui.body);

    int bh = ui.H - handheld_chrome().header;
    int k = ui.W / PX_CARD_W; if (k < 1) k = 1;
    int pad_w = PX_CARD_W * k, pad_h = PX_CARD_H * k;
    int send_h = U(40), tools_h = U(26);
    int extra_h = pad_h + U(1) + tools_h;
    if (compose == PX_COMPOSE_EMOJI && extra_h < U(162)) extra_h = U(162);
    if (compose == PX_COMPOSE_KEYS) extra_h = U(4 * 28 + (composing_han() ? 26 : 0) + 1);
    if (compose == PX_COMPOSE_PLAY) extra_h = U(208);
    if (compose == PX_COMPOSE_TUNE) extra_h = U(130);
    const px_game_t *invite=compose==PX_COMPOSE_NONE && !ui.text[0] && !ui.tune_len &&
                            px_card_is_empty(&ui.card) ? invitation(r) : NULL;
    int compose_h = send_h + (compose != PX_COMPOSE_NONE ? extra_h : 0) + (invite ? U(34) : 0);

    /* top bar: back, room name, how many are here; then the message log, edge to edge */
    snprintf(buf, sizeof buf, "%d", r->here);
    topbar(room_title(r), r->kind == PX_ROOM_GROUP ? PIXEON_ICON_LOCK : r->kind == PX_ROOM_DIRECT ? -1 : PIXEON_ICON_PUBLIC_ROOM, close_cb, r->here ? buf : NULL);
    lv_obj_t *content = plain(ui.body);
    lv_obj_set_size(content, ui.W, bh - compose_h);
    lv_obj_update_layout(content);
    lv_obj_t *log = scroll_list(content, 0, bh - compose_h);
    lv_obj_update_layout(log);
    lv_obj_set_style_pad_top(log, U(9), 0);
    /* Only as many of the newest messages as can show, and a few more: building every message of
     * a long chat took longer than everything else on this screen together. Scrolling to the top
     * brings in older ones. Allow for short text-only rows. */
    int span = (bh - compose_h) / U(28) + 2 + ui.log_extra;
    ui.log_first = r->msg_count > span ? r->msg_count - span : 0;
    for (int i = ui.log_first; i < r->msg_count; i++)
        add_message(log, &r->msgs[i], i > ui.log_first ? &r->msgs[i - 1] : NULL,
                    i+1 < r->msg_count ? &r->msgs[i+1] : NULL, i == ui.effect_index ? ui.effect : -1);
    if (r->msg_count == 0) {
        lv_obj_t *none = plain(log);
        lv_obj_set_size(none, lv_pct(100), LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(none, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_flex_align(none, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
        lv_obj_set_style_pad_row(none, U(4), 0);
        lv_obj_set_style_pad_top(none, compose == PX_COMPOSE_NONE ? U(72) : U(20), 0);
        char no_messages[64];
        snprintf(no_messages, sizeof no_messages, "%s.", px_tr(S_NO_MESSAGES));
        lv_obj_t *tray = plain(none);
        lv_obj_set_size(tray, U(112), U(64));
        lv_obj_align(art(tray, PIXEON_NO_MESSAGES_YET, 0, px_s), LV_ALIGN_RIGHT_MID, 0, 0);
        lv_obj_t *bird = art(tray, PIXEON_SCANNING, pixeon_emoji[PIXEON_SCANNING].poster_frame, px_s + 1);
        lv_obj_align(bird, LV_ALIGN_BOTTOM_LEFT, 0, -U(7));
        replayable(bird, PIXEON_SCANNING);
        if (compose == PX_COMPOSE_NONE) play(bird, PIXEON_SCANNING, lv_tick_elaps(ui.effect_start));
        lv_obj_set_style_text_color(label(none, no_messages), PX_BLACK, 0);
        if (compose==PX_COMPOSE_NONE) {
            lv_obj_t *tip=label(none,px_tr(r->kind==PX_ROOM_DIRECT ? S_EMPTY_DM : S_EMPTY_ROOM));
            lv_obj_set_width(tip,ui.W-U(38));
            lv_label_set_long_mode(tip,LV_LABEL_LONG_MODE_WRAP);
            lv_obj_set_style_text_align(tip,LV_TEXT_ALIGN_CENTER,0);
            lv_obj_set_style_text_color(tip,PX_DARK,0);
        }
    }
    lv_obj_update_layout(log);
    lv_obj_scroll_to_y(log, LV_COORD_MAX, LV_ANIM_OFF);
    if (ui.log_keep > 0) lv_obj_scroll_to_y(log, lv_obj_get_scroll_y(log) - ui.log_keep, LV_ANIM_OFF);   /* older ones were just added above: stay put */
    ui.log_keep = 0;
    lv_obj_add_event_cb(log, older_cb, LV_EVENT_SCROLL_END, NULL);

    /* compose: drawing pad, tools, then the text field and Send */
    lv_obj_t *comp = box(ui.body, K_BAR, NULL);
    lv_obj_set_pos(comp, 0, bh - compose_h);
    lv_obj_set_size(comp, ui.W, compose_h);
    int y = U(1);
    if (invite) {
        snprintf(buf,sizeof buf,"%s  %s",px_tr(S_JOIN_GAME),px_game_title(invite->kind));
        int dw=text_w(px_tr(S_DECLINE))+U(14), jw=ui.W-dw-U(18);
        int pic=text_w(buf)+U(30)<=jw ? game_picture(invite->kind) : -1;
        if (text_w(buf)+U(6)>jw) snprintf(buf,sizeof buf,"%s",px_tr(S_JOIN_GAME));
        void *session=(void *)(uintptr_t)invite->session;
        lv_obj_t *join=button(comp,pic,buf,jw,U(28),BTN_MAIN,current_game_cb,session);
        lv_obj_set_pos(join,U(6),U(4));
        lv_obj_t *decline=button(comp,-1,px_tr(S_DECLINE),dw,U(28),BTN_OUTLINE,game_decline_cb,session);
        lv_obj_set_pos(decline,ui.W-dw-U(6),U(4));
        y+=U(34);
    }
    if (pad_open) {
        lv_obj_t *pad = box(comp, K_PAD, NULL);
        lv_obj_set_pos(pad, 0, y);
        lv_obj_set_size(pad, ui.W, pad_h + U(1));
        pad_place(pad, pad_w, pad_h, (ui.W - pad_w) / 2, 0);
        ui.pad_text = label(pad, ui.text);
        lv_obj_set_pos(ui.pad_text, U(6), U(3));
        lv_obj_set_width(ui.pad_text, ui.W - U(12));
        pad_redraw();
        y += pad_h + U(1);

        tools_row(comp, y, tools_h, true);
        y += tools_h;
    } else if (compose == PX_COMPOSE_EMOJI) {
        build_picker(comp, y, extra_h);
        y += extra_h;
    } else if (compose == PX_COMPOSE_PLAY) {
        chat_games(comp, y, extra_h);
        y += extra_h;
    } else if (compose == PX_COMPOSE_TUNE) {
        build_composer(comp, y, extra_h);
        y += extra_h;
    }
    int keys_y = y + send_h;                      /* the keyboard goes under the text field, where thumbs are */

    lv_obj_t *sendrow = plain(comp);
    lv_obj_set_pos(sendrow, 0, y);
    lv_obj_set_size(sendrow, ui.W, send_h - U(1));
    lv_obj_set_flex_flow(sendrow, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(sendrow, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_hor(sendrow, U(3), 0);
    lv_obj_set_style_pad_column(sendrow, U(2), 0);
    lv_obj_t *dt = button(sendrow, PIXEON_ICON_DRAW_TOGGLE, NULL, U(26), U(29), BTN_FLAT, draw_toggle_cb, NULL);
    ((box_t *)lv_obj_get_user_data(dt))->checked = pad_open; show_state(dt);
    dt = button(sendrow, PIXEON_ICON_EMOJI_BUTTON, NULL, U(26), U(29), BTN_FLAT, emoji_toggle_cb, NULL);
    ((box_t *)lv_obj_get_user_data(dt))->checked = compose == PX_COMPOSE_EMOJI; show_state(dt);
    dt = button(sendrow, PIXEON_MUSIC_NOTE, NULL, U(26), U(29), BTN_FLAT, tune_toggle_cb, NULL);
    ((box_t *)lv_obj_get_user_data(dt))->checked = compose == PX_COMPOSE_TUNE; show_state(dt);
    if ((compose == PX_COMPOSE_NONE || compose == PX_COMPOSE_PLAY) && !ui.text[0] &&
        !ui.tune_len && px_card_is_empty(&ui.card)) {
        dt = button(sendrow, PIXEON_ICON_PLAY, NULL, U(24), U(29), BTN_FLAT, games_toggle_cb, NULL);
        ((box_t *)lv_obj_get_user_data(dt))->checked = compose == PX_COMPOSE_PLAY;
        show_state(dt);
    }
    box_t *fb;
    lv_obj_t *field = box(sendrow, K_FIELD, &fb);
    lv_obj_set_height(field, U(29));
    lv_obj_set_flex_grow(field, 1);
    fb->thin=true;
    fb->checked = compose == PX_COMPOSE_KEYS;      /* a heavier outline while the keyboard is open */
    lv_obj_set_clickable(field, true);
    lv_obj_add_event_cb(field, keys_toggle_cb, LV_EVENT_CLICKED, NULL);
    ui.field_label = label(field, "");
    lv_obj_align(ui.field_label, LV_ALIGN_LEFT_MID, U(5), 0);
    lv_obj_t *send=button(sendrow,PIXEON_ICON_SEND,NULL,U(30),U(29),BTN_MAIN,send_cb,NULL);
    box_t *send_box=lv_obj_get_user_data(send);
    send_box->action=px_tr(S_SEND);
    send_box->thin=true;
    lv_obj_update_layout(sendrow);
    lv_obj_set_width(ui.field_label, lv_obj_get_width(field) - U(10));
    lv_label_set_long_mode(ui.field_label, LV_LABEL_LONG_MODE_CLIP);
    lv_obj_set_height(ui.field_label, LH + 2 * EP);
    lv_obj_set_style_pad_top(ui.field_label, EP, 0);
    text_changed();
    if (compose == PX_COMPOSE_KEYS) build_keys(comp, keys_y, extra_h - U(1));
}

/* ------------------------------------------------------------------ */
/* join a room                                                         */
/* ------------------------------------------------------------------ */

static void (*on_join)(int room_index);
void px_ui_on_join(void (*cb)(int)) { on_join = cb; }

/* A typed name becomes "#name" in the list. Anyone who types the same name derives the same
 * keys from it (PROTOCOL.md): there is nothing to look up and nobody to ask. */
static void join_cb(lv_event_t *e)
{
    (void)e;
    px_model_t *m = px_model();
    char norm[21], name[24];
    if (!px_room_normalise(ui.entry, norm)) return;
    snprintf(name, sizeof name, "#%s", norm);
    name[20] = 0;                                          /* the link layer keys a room by 20 bytes of name */
    int at = -1;
    for (int i = 0; i < m->room_count; i++)
        if (m->rooms[i].kind == PX_ROOM_PUBLIC && !strcasecmp(m->rooms[i].name, name)) at = i;   /* already in it: just open it */
    if (at < 0) {
        at = px_model_add_room(name, PX_ROOM_PUBLIC);
        if (at < 0) { ui.join_note = S_ROOMS_FULL; go_join(); return; }
        if (on_join) on_join(at);
    }
    go_chat(at, PX_COMPOSE_NONE);
}

/* This birb's own Wi-Fi, which is optional: the same screen asks for the network's name, then its password. */
static void (*on_wifi)(const char *ssid, const char *pass);
void px_ui_on_wifi(void (*cb)(const char *, const char *)) { on_wifi = cb; }
static void wifi_open_cb(lv_event_t *e) { (void)e; px_ui_show_wifi(); }
static void (*on_wifi_look)(void);
void px_ui_on_wifi_look(void (*cb)(void)) { on_wifi_look = cb; }
static void wifi_list(void) { ui.form = FORM_WIFI_LIST; ui.entry[0] = 0; go_join(); }
/* Back: from typing, to the list of networks; from the list, to the Menu. */
static void wifi_close_cb(lv_event_t *e) { (void)e; if (ui.form == FORM_WIFI_LIST) go_home(PX_TAB_MENU); else wifi_list(); }
static void wifi_set(const char *ssid, const char *pass)
{
    snprintf(px_model()->wifi, sizeof px_model()->wifi, "%s", ssid);
    px_model()->wifi_state = ssid[0] ? PX_WIFI_JOINING : PX_WIFI_QUIET;
    if (on_wifi) on_wifi(ssid, pass);
    wifi_list();                                           /* where what happens next is shown */
}
static void wifi_forget_cb(lv_event_t *e) { (void)e; wifi_set("", ""); }
static void wifi_ask_pass(const char *name)
{
    snprintf(ui.wifi_name, sizeof ui.wifi_name, "%s", name);
    ui.form = FORM_WIFI_PASS;
    ui.entry[0] = 0;
    ui.key_layer = 0;
    ui.key_shift = false;
    go_join();
}
static void wifi_pick_cb(lv_event_t *e)
{
    int i = (int)(intptr_t)lv_event_get_user_data(e);
    if (i >= 0 && i < px_model()->wifi_found_count) wifi_ask_pass(px_model()->wifi_found[i]);
}
static void wifi_other_cb(lv_event_t *e) { (void)e; ui.form = FORM_WIFI_NAME; ui.entry[0] = 0; ui.key_layer = 0; ui.key_shift = false; go_join(); }
static void wifi_go_cb(lv_event_t *e)
{
    (void)e;
    if (ui.form == FORM_WIFI_PASS) wifi_set(ui.wifi_name, ui.entry);
    else if (ui.entry[0]) wifi_ask_pass(ui.entry);
}

void px_ui_show_wifi(void)
{
    ui.form = FORM_WIFI_LIST;
    ui.wifi_heard = px_model()->wifi_state;
    ui.entry[0] = 0;
    ui.join_note = -1;
    ui.join = false;                                       /* so the screen below counts as newly entered */
    px_model()->wifi_found_count = 0;
    px_model()->wifi_looking = on_wifi_look != NULL;
    if (on_wifi_look) on_wifi_look();
    px_ui_show_join();
}

/* The networks in range, the one in use and how its last visit went. */
static void build_wifi_list(void)
{
    px_model_t *m = px_model();
    int bh = lv_obj_get_height(ui.body);
    lv_obj_t *content = plain(ui.body);
    lv_obj_set_size(content, ui.W, bh);
    lv_obj_update_layout(content);
    lv_obj_t *list = scroll_list(content, 0, bh);
    lv_obj_update_layout(list);

    lv_obj_t *top = plain(list);                           /* the pigeon listening out, and what this is for */
    lv_obj_set_size(top, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(top, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(top, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(top, U(4), 0);
    lv_obj_set_style_pad_ver(top, U(6), 0);
    lv_obj_t *bird = art(top, PIXEON_SCANNING, pixeon_emoji[PIXEON_SCANNING].poster_frame, px_s + 1);
    replayable(bird, PIXEON_SCANNING);
    if (ui.effect == PIXEON_SCANNING) play(bird, ui.effect, lv_tick_elaps(ui.effect_start));
    lv_obj_t *help = label(top, px_tr(S_WIFI_HELP));
    lv_obj_set_width(help, ui.W - U(32));
    lv_label_set_long_mode(help, LV_LABEL_LONG_MODE_WRAP);
    lv_obj_set_style_text_align(help, LV_TEXT_ALIGN_CENTER, 0);

    if (m->wifi[0]) {
        lv_obj_t *g = group(list, px_tr(S_WIFI_IN_USE));
        setting(g, m->wifi, "", NULL);
        if (wifi_state_text()[0]) {                        /* its own line: the words can be long */
            box_t *b;
            lv_obj_t *r = box(g, K_ROW, &b);
            b->cell = true;
            b->rule = true;
            lv_obj_set_size(r, lv_pct(100), LH + U(9));
            lv_obj_t *t = label(r, wifi_state_text());
            lv_obj_align(t, LV_ALIGN_LEFT_MID, U(7), 0);
            if (!wifi_failed()) { lv_obj_set_style_text_color(t, PX_DARK, 0); b->dim = t; }
        }
        setting(g, px_tr(S_FORGET), "", wifi_forget_cb);
    }
    lv_obj_t *g = group(list, px_tr(S_WIFI_PICK));
    for (int i = 0; i < m->wifi_found_count; i++) cell(g, m->wifi_found[i], "", wifi_pick_cb, (void *)(intptr_t)i);
    if (m->wifi_looking) setting(g, px_tr(S_WIFI_LOOKING), "", NULL);
    else if (!m->wifi_found_count) setting(g, px_tr(S_WIFI_NONE), "", NULL);
    setting(g, px_tr(S_WIFI_OTHER), "", wifi_other_cb);
    lv_obj_t *end = plain(list);
    lv_obj_set_size(end, lv_pct(100), U(6));
}

static void welcome_back(lv_event_t *e);
#include "px_city_board.inc"
static void welcome_name(lv_event_t *e);
void px_ui_show_join(void)
{
    bool naming = ui.form == FORM_BIRB;
    bool enter = !ui.join, wifi = !naming && ui.form != FORM_ROOM;
    if (wifi && ui.wifi_heard != px_model()->wifi_state) {     /* the daily visit in the background fails quietly */
        ui.wifi_heard = px_model()->wifi_state;
        if (wifi_failed()) cue(PX_SND_ERROR);
    }
    int greeter = wifi ? PIXEON_SCANNING : PIXEON_WAVE_HELLO;
    if (ui.room != -1 && on_open) on_open(-1);
    ui.room = -1;
    if (ui.play == 1 && on_open) on_open(-1);
    ui.play = 0;
    ui.join = true;
    drop_overlay();
    if (enter) { ui.syllable[0] = 0; ui.effect = greeter; ui.effect_start = lv_tick_get(); ui.key_layer = 0; ui.key_shift = false; }
    ui.pen = ui.ink = NULL;
    ui.pad_img = ui.pad_text = ui.field_label = NULL;
    if (naming) topbar(px_tr(S_NAME), -1, px_ui_welcoming() ? welcome_back : profile_return, NULL);
    else if (wifi) topbar("Wi-Fi", -1, wifi_close_cb, NULL);
    else topbar(px_tr(S_JOIN_TITLE), PIXEON_ICON_PUBLIC_ROOM, close_cb, NULL);
    lv_obj_clean(ui.body);
    if (ui.form == FORM_WIFI_LIST) { build_wifi_list(); return; }

    int bh = lv_obj_get_height(ui.body), row_h = U(28), keys_h = U(4 * 28 + (composing_han() ? 26 : 0) + 1), comp_h = row_h + keys_h;
    lv_obj_t *top = plain(ui.body);                        /* the pigeon that greets you, and what a room is */
    lv_obj_set_size(top, ui.W, bh - comp_h);
    lv_obj_set_flex_flow(top, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(top, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(top, U(8), 0);
    lv_obj_t *bird = art(top, greeter, pixeon_emoji[greeter].poster_frame, px_s * 2);
    replayable(bird, greeter);
    if (ui.effect == greeter) play(bird, ui.effect, lv_tick_elaps(ui.effect_start));
    lv_obj_t *help = label(top, px_tr(naming ? (invalid_name ? S_NAME_HELP : S_BIRB_NAME) : wifi ? S_WIFI_HELP : ui.join_note >= 0 ? (px_str_t)ui.join_note : S_JOIN_HELP));
    lv_obj_set_width(help, ui.W - U(48));
    lv_label_set_long_mode(help, LV_LABEL_LONG_MODE_WRAP);
    lv_obj_set_style_text_align(help, LV_TEXT_ALIGN_CENTER, 0);
    if (wifi) {                                            /* which network the password is for */
        if (ui.form == FORM_WIFI_PASS) lv_obj_set_style_text_color(label(top, ui.wifi_name), PX_BLACK, 0);
    }

    lv_obj_t *comp = box(ui.body, K_BAR, NULL);
    lv_obj_set_pos(comp, 0, bh - comp_h);
    lv_obj_set_size(comp, ui.W, comp_h);
    lv_obj_t *line = plain(comp);
    lv_obj_set_pos(line, 0, U(1));
    lv_obj_set_size(line, ui.W, row_h - U(1));
    lv_obj_set_flex_flow(line, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(line, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_hor(line, U(5), 0);
    lv_obj_set_style_pad_column(line, U(3), 0);
    if (!wifi && !naming) label(line, "#");
    box_t *fb;
    lv_obj_t *field = box(line, K_FIELD, &fb);
    lv_obj_set_height(field, U(24));
    lv_obj_set_flex_grow(field, 1);
    fb->checked = true;                                    /* the keyboard is always up here */
    ui.field_label = label(field, "");
    lv_obj_align(ui.field_label, LV_ALIGN_LEFT_MID, U(5), 0);
    const char *go_text = px_tr(naming ? S_NEXT : !wifi ? S_JOIN_GO : ui.form == FORM_WIFI_NAME ? S_NEXT : S_SAVE);
    lv_obj_t *go = button(line, -1, go_text, text_w(go_text) + U(18), U(24), BTN_MAIN, naming ? welcome_name : wifi ? wifi_go_cb : join_cb, NULL);
    (void)go;
    lv_obj_update_layout(line);
    lv_obj_set_width(ui.field_label, lv_obj_get_width(field) - U(10));
    lv_label_set_long_mode(ui.field_label, LV_LABEL_LONG_MODE_CLIP);
    lv_obj_set_height(ui.field_label, LH + 2 * EP);
    lv_obj_set_style_pad_top(ui.field_label, EP, 0);
    text_changed();
    build_keys(comp, row_h, keys_h - U(1));
}

/* ------------------------------------------------------------------ */
/* full-screen pictures                                                */
/* ------------------------------------------------------------------ */

static lv_obj_t *overlay(void)
{
    stop_motion();
    drop_overlay();
    ui.overlay = box(lv_screen_active(), K_PAPER, NULL);
    lv_obj_set_size(ui.overlay, ui.W, ui.H);
    lv_obj_set_clickable(ui.overlay, true);                /* swallow touches meant for the screen below */
    return ui.overlay;
}

#include "px_status.inc"
#include "px_welcome.h"

/* Startup is one still frame. Quick partial refresh is detected after this paint. */
void px_ui_show_splash(void)
{
    cue(PX_SND_HELLO);
    if (ui.W < ui.H) {
        lv_obj_t *o = overlay();
        lv_obj_t *logo = box(o, K_LOGO, NULL);
        lv_obj_set_size(logo, U(220), U(44));
        lv_obj_align(logo, LV_ALIGN_TOP_MID, 0, U(56));
        lv_obj_align(art(o, PIXEON_SPLASH, 0, ui.W / 120), LV_ALIGN_TOP_MID, 0, U(137));
        lv_obj_t *town = box(o, K_ROOFS, NULL);
        lv_obj_set_size(town, ui.W, U(40));
        lv_obj_align(town, LV_ALIGN_BOTTOM_MID, 0, 0);
        return;
    }
    int aw, ah;
    px_art_size(PIXEON_SPLASH_LANDSCAPE, 0, &aw, &ah);
    int mul = LV_MAX(1, LV_MIN(ui.W / aw, ui.H / ah));
    lv_obj_t *o = overlay();
    lv_obj_t *pic = art(o, PIXEON_SPLASH_LANDSCAPE, 0, mul);
    lv_obj_center(pic);
    lv_obj_t *mark = plain(pic);
    lv_obj_set_pos(mark, 425 * mul, 140 * mul);
    lv_obj_set_size(mark, 355 * mul, 200 * mul);
    lv_obj_t *name = box(mark, K_LOGO, NULL);
    lv_obj_set_size(name, 355 * mul, 55 * mul);
    lv_obj_center(name);
}

#if LV_USE_QRCODE
/* The viewer's open setup SSID produces 34 bytes, exactly version 4-H.
 * Keep the grid intact around the finder marks and leave four white modules
 * on all sides. Only the central 9 x 9 data modules carry the pigeon. */
static void setup_code_draw(lv_event_t *e)
{
    const uint8_t *qr = lv_event_get_user_data(e);
    lv_layer_t *l = lv_event_get_layer(e);
    lv_area_t a;
    lv_obj_get_coords(lv_event_get_target_obj(e), &a);
    int n = qrcodegen_getSize(qr), unit = lv_area_get_width(&a) / (n + 10);
    int x0 = a.x1 + 5 * unit, y0 = a.y1 + 5 * unit;
    px_fill(l, a.x1, a.y1, a.x2, a.y2, PX_WHITE);
    /* Camera corners sit entirely outside the quiet zone. */
    for (int i = 0; i < 4; ++i) {
        int x = i & 1 ? a.x2 + 1 - 5 * unit : a.x1;
        int y = i & 2 ? a.y2 + 1 - 5 * unit : a.y1;
        int u = x + (i & 1 ? 4 * unit : 0), v = y + (i & 2 ? 4 * unit : 0);
        px_fill(l, x, v, x + 5 * unit - 1, v + unit - 1, PX_BLACK);
        px_fill(l, u, y, u + unit - 1, y + 5 * unit - 1, PX_BLACK);
    }
    for (int y = 0; y < n; ++y) {
        int start = -1;
        for (int x = 0; x <= n; ++x) {
            bool stamp = abs(x - n / 2) <= 4 && abs(y - n / 2) <= 4;
            bool ink = !stamp && x < n && qrcodegen_getModule(qr, x, y);
            if (ink && start < 0) start = x;
            if (!ink && start >= 0) {
                px_fill(l, x0 + start * unit, y0 + y * unit, x0 + x * unit - 1, y0 + (y + 1) * unit - 1, PX_BLACK);
                start = -1;
            }
        }
    }
    int mul = (8 * unit) / 16, offset = (n * unit - 16 * mul) / 2;
    px_art_draw(l, PIXEON_IDEA, PX_ART_SMALL | pixeon_emoji[PIXEON_IDEA].poster_frame,
                x0 + offset, y0 + offset, mul, false);
}

static bool setup_code(lv_obj_t *o, const char *network, int side, int h)
{
    char payload[sizeof "WIFI:T:nopass;S:birb-viewer-0000;;"];
    /* This is the board's generated network, never the user's saved Wi-Fi. */
    if (!network[0] || strpbrk(network, "\\;,:\"")) return false;
    int len = snprintf(payload, sizeof payload, "WIFI:T:nopass;S:%s;;", network);
    if (len < 0 || (size_t)len >= sizeof payload) return false;
    uint8_t tmp[qrcodegen_BUFFER_LEN_FOR_VERSION(4)];
    uint8_t *qr = malloc(sizeof tmp);
    if (!qr) return false;
    if (!qrcodegen_encodeText(payload, tmp, qr, qrcodegen_Ecc_HIGH, 4, 4, qrcodegen_Mask_AUTO, false)) {
        free(qr);
        return false;
    }
    int cells = qrcodegen_getSize(qr) + 10;
    int unit = LV_MIN(side - U(14), h - U(58)) / cells;
    if (unit < 3) { free(qr); return false; }
    int size = unit * cells;
    lv_obj_t *code = plain(o);
    lv_obj_set_size(code, size, size);
    lv_obj_set_pos(code, (side - size) / 2, (h - size - U(13)) / 2);
    lv_obj_add_event_cb(code, setup_code_draw, LV_EVENT_DRAW_MAIN, qr);
    lv_obj_add_event_cb(code, free_img_cb, LV_EVENT_DELETE, qr);
    return true;
}
#endif

void px_ui_nest_info(void)
{
    if(ui.prof->role!=PX_ROLE_VIEWER) return;
    if(wall_info){ show_viewer(ui.room); return; }
    wall_info=true;
    lv_obj_t *o=overlay();
    wall_hit(o,-1);
    int side=ui.W*2/5;
    lv_obj_t *town=box(o,K_ROOFS,NULL);
    lv_obj_set_size(town,side,U(40)); lv_obj_align(town,LV_ALIGN_BOTTOM_LEFT,0,0);
    lv_obj_t *bird=plain(o);
    lv_obj_set_size(bird,side-U(8),side-U(8));
    lv_obj_add_event_cb(bird,wall_bird,LV_EVENT_DRAW_MAIN,NULL);
    lv_obj_align(bird,LV_ALIGN_BOTTOM_LEFT,U(4),-U(34));
    lv_obj_align(wall_nest(o),LV_ALIGN_TOP_LEFT,U(10),U(10));
    lv_obj_set_pos(viewer_text(o,px_model()->name,side-U(50),px_font_reading(true)),U(45),U(12));
    viewer_divider(o,side,ui.H);
    int x=side+U(14), w=ui.W-x-U(12);
    char counts[60];
    snprintf(counts,sizeof counts,"%u   ·   %s %u",wall.peers,px_tr(S_ROOMS),px_model()->room_count);
    const char *values[]={wall.address[0]?wall.address:px_tr(S_WALL_LOCAL),wall.ip,counts,px_tr(wall.linked?S_WALL_ON:S_WALL_OFF)};
    const char *keys[]={"Nest","IP",px_tr(S_PEOPLE),"Flock"};
    for(int i=0;i<4;i++){
        int y=U(12)+i*(ui.H-U(40))/4;
        lv_obj_set_pos(label(o,keys[i]),x,y);
        lv_obj_set_pos(viewer_text(o,values[i][0]?values[i]:"—",w,px_font_reading(true)),x,y+LH+U(2));
    }
    lv_obj_align(label(o,px_tr(S_WALL_HELP)),LV_ALIGN_BOTTOM_LEFT,side+U(14),-U(9));
    lv_obj_align(label(o,px_tr(ui.prof->touch?S_DONE:S_VIEW_GREEN)),LV_ALIGN_BOTTOM_RIGHT,-U(14),-U(9));
}

static void viewer_setup(lv_obj_t *o, const char *network, const char *address)
{
    wall_info=false;
    lv_obj_set_clickable(o,false);
    wall_hit(o,-4);
    int side = ui.W * 11 / 25, footer = LH + U(12), h = ui.H - footer;
    bool scan = false;
#if LV_USE_QRCODE
    scan = setup_code(o, network, side, h);
#endif
    if (!scan) side = ui.W / 4;
    lv_obj_t *town = box(o, K_ROOFS, NULL);
    int roof = U(40);
    lv_obj_set_size(town, side, roof);
    lv_obj_set_pos(town, 0, h - roof);
    lv_obj_t *logo = box(o, K_LOGO, NULL);
    lv_obj_set_size(logo, U(71), U(11));
    lv_obj_set_pos(logo, (side - U(71)) / 2, U(scan ? 7 : 16));
    if (!scan) {
        int mul = side / 32 - 1;
        lv_obj_set_pos(art(o, PIXEON_IDEA, pixeon_emoji[PIXEON_IDEA].poster_frame, mul),
                       (side - 32 * mul) / 2, (h - 32 * mul) / 2);
    }
    viewer_divider(o, side, h);
    int x = side + U(14), w = ui.W - x - U(12);
    lv_obj_set_pos(wall_nest(o),x,U(7));
    lv_obj_set_pos(viewer_text(o, px_tr(scan ? S_VIEW_SETUP : S_SETUP_TITLE), w-U(35), px_font_reading(true)), x+U(35), U(10));
    int top = U(36), step = (h - top - U(6)) / 2;
    for (int i = 0; i < 2; ++i) {
        lv_obj_t *cell = box(o, K_BUBBLE, NULL);
        lv_obj_set_size(cell, w, step - U(7));
        lv_obj_set_pos(cell, x, top + i * step);
        lv_obj_t *num = plain(cell);
        lv_obj_set_size(num, U(19), U(19));
        lv_obj_set_style_bg_color(num, PX_BLACK, 0);
        lv_obj_set_style_bg_opa(num, LV_OPA_COVER, 0);
        lv_obj_set_style_text_color(num, PX_WHITE, 0);
        int pad=LV_MAX(U(9),(step-U(80))/2);
        lv_obj_set_pos(num, U(8), pad);
        lv_obj_center(label(num, i ? "2" : "1"));
        px_str_t prompt = scan ? (i ? S_VIEW_OPEN : S_VIEW_SCAN) : (i ? S_SETUP_OPEN : S_SETUP_JOIN);
        lv_obj_t *line = label(cell, px_tr(prompt));
        lv_obj_set_width(line, w - U(44));
        lv_obj_set_pos(line, U(33), pad);
        lv_obj_t *value = viewer_text(cell, i ? address : network, w - U(44), px_font_reading(true));
        lv_obj_align(value, LV_ALIGN_BOTTOM_LEFT, U(33), -pad);
    }
    lv_obj_t *bar = box(o, K_BAR, NULL);
    lv_obj_set_size(bar, ui.W, footer);
    lv_obj_set_pos(bar, 0, h);
    lv_obj_center(label(bar, px_tr(ui.prof->touch ? S_NEST_TOUCH : S_WALL_BUTTONS)));
}

/* A board with no touch screen is set up from a web page it serves: where to find that page. */
void px_ui_show_setup(const char *network, const char *address)
{
    lv_obj_t *o = overlay();
    if (ui.prof->role == PX_ROLE_VIEWER) { viewer_setup(o, network, address); return; }
    lv_obj_t *col = plain(o);
    lv_obj_set_size(col, LV_MIN(ui.W - U(40), U(300)), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(col, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(col, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(col, U(6), 0);
    lv_obj_center(col);
    icon(col, PIXEON_ICON_MENU);
    const char *lines[] = { px_tr(S_SETUP_TITLE), px_tr(S_SETUP_JOIN), network, px_tr(S_SETUP_OPEN), address, px_tr(S_SETUP_LEAVE) };
    for (int i = 0; i < 6; i++) {
        bool value = i == 2 || i == 4;
        lv_obj_t *box_ = value ? card(col) : col;
        lv_obj_t *t = label(box_, lines[i]);
        lv_obj_set_width(t, value ? LV_SIZE_CONTENT : lv_pct(100));
        lv_label_set_long_mode(t, LV_LABEL_LONG_MODE_WRAP);
        lv_obj_set_style_text_align(t, LV_TEXT_ALIGN_CENTER, 0);
        if (value) {
            lv_obj_set_width(box_, LV_SIZE_CONTENT);
            lv_obj_set_style_margin_left(box_, 0, 0);
            lv_obj_set_style_pad_left(box_, U(8), 0);
            lv_obj_set_style_pad_right(box_, U(10), 0);
        }
    }
}

/* ---- lock screen ---- */

static void do_unlock(void *unused)
{
    (void)unused;
    if (!ui.locked) return;
    drop_overlay();
    if(brightness) light_set(brightness,warmth);
    cue(PX_SND_HELLO);
    if (ui.play==PLAY_FIELD) fld_refresh();
    if (on_open && ui.room>=0 && !ui.play) on_open(ui.room);
    px_ui_refresh();
}
static void unlock_cb(lv_event_t *e) { (void)e; lv_async_call(do_unlock, NULL); }
void px_ui_unlock(void) { do_unlock(NULL); }

/* Swipes. Sideways on a home tab: the tab beside it. To the right on a screen with a back button: back.
 * Either way on the lock screen: wake. Up and down belong to the lists, the drawing pad keeps every stroke,
 * and nothing goes back while the pad, the whiteboard or the tune keys are open. */
static void swipe_cb(lv_event_t *e)
{
    static const int order[] = { PX_TAB_CHATS, PX_TAB_PEOPLE, PX_TAB_PLAY, PX_TAB_MENU };
    (void)e;
    lv_indev_t *in = lv_indev_active();
    lv_dir_t dir = in ? lv_indev_get_gesture_dir(in) : LV_DIR_NONE;
    if(status_sheet){
        if(dir==LV_DIR_TOP) {
            lv_indev_wait_release(in);
            lv_async_call(status_close,(void *)(intptr_t)-1);
        }
        return;
    }
    if ((dir != LV_DIR_LEFT && dir != LV_DIR_RIGHT) || ui.prof->role == PX_ROLE_VIEWER) return;
    if (ui.play==PLAY_FIELD && fd.page==F_EDIT && !ui.locked && !ui.overlay) return;
    lv_indev_wait_release(in);                              /* a sweep is never also a tap on whatever it began on */
    if (ui.locked) { lv_async_call(do_unlock, NULL); return; }

    if (ui.overlay) return;
    if (ui.play==PLAY_FIELD && ui.back) {
        if (dir==LV_DIR_RIGHT) fld_back(NULL);
        return;
    }
    if (ui.play==PLAY_STUDIO && ui.back) {
        if (st.screen==ST_MAIN) {
            int n=st.song.steps/8;
            st.page=(st.page+n+(dir==LV_DIR_LEFT?1:-1))%n;
            lv_obj_invalidate(st.grid);lv_obj_invalidate(st.overview);
        } else if (dir==LV_DIR_RIGHT) st_back(NULL);
        return;
    }
    if (ui.play == PLAY_CITY && ui.back) { city_step(dir == LV_DIR_LEFT ? 1 : -1); return; }
    if (ui.back) {
        /* Not while something is being drawn or composed: a stroke that starts beside the paper must not throw it away. */
        bool making = ui.play == PLAY_PAGE || (ui.room >= 0 && (ui.compose == PX_COMPOSE_PAD || ui.compose == PX_COMPOSE_TUNE));
        if (dir == LV_DIR_RIGHT && !making) lv_obj_send_event(ui.back, LV_EVENT_CLICKED, NULL);
        return;
    }
    if (ui.room != -1 || ui.join || ui.play) return;
    for (int i = 0; i < 4; i++) {
        if (order[i] != ui.tab) continue;
        int to = i + (dir == LV_DIR_LEFT ? 1 : -1);
        if (to < 0 || to > 3) return;
        go_home(order[to]);
        return;
    }
}

#include "px_sleep.inc"

static void show_lock(bool announce)
{
    if(brightness) light_set(0,warmth);
    if (ui.play==PLAY_STUDIO) st_stop();
    if (ui.play==PLAY_FIELD) { fld_stop(); fd.state=0; }
    fld_keep_draft();
    if (px_ui_welcoming()) return;
    if (ui.menu == S_NEST_SETUP) { memset(&setup,0,sizeof setup); ui.menu = S_DEVICE; }
    px_model_t *m = px_model();
    char buf[32];
    if (ui.prof->role == PX_ROLE_VIEWER) return;
    bool entering = !ui.locked;
    if (entering && on_open && (ui.room>=0 || ui.play==PLAY_GAME)) on_open(-1);
    lv_obj_t *o = overlay();
    ui.locked = true;
    ui.lock_unread = unread_total();
    if (announce && entering) cue(PX_SND_SLEEP);
    lv_obj_add_event_cb(o, unlock_cb, LV_EVENT_CLICKED, NULL);

    /* the plate along the bottom: whose birb, what is waiting, and how to get in */
    int plate_h = U(46), top = ui.H - plate_h - U(6);
    if (m->lock_pic == PX_LOCKPIC_MINE && m->lock_card) {
        int pw = LV_MIN(ui.W, top * PX_PAGE_W / PX_PAGE_H) & ~3;
        int ph = pw * PX_PAGE_H / PX_PAGE_W;
        lv_obj_set_pos(card_image(o, m->lock_card, pw, ph), (ui.W - pw) / 2, (top - ph) / 2);
    } else {
        sleep_display(o,entering && announce,hello_visitor(m));
    }
    lv_obj_t *plate = box(o, K_BUBBLE, NULL);
    lv_obj_set_size(plate, ui.W - U(12), plate_h);
    lv_obj_set_pos(plate, U(6), top);
    if (m->lock_name) {
        lv_obj_t *who = plain(plate);
        lv_obj_set_size(who, LV_SIZE_CONTENT, U(18));
        center_row(who, U(4));
        face(who, px_model()->outfit);
        lv_obj_set_style_text_color(label(who, m->name), PX_BLACK, 0);
        lv_obj_set_pos(who, U(8), U(4));
    }
    if (ui.lock_unread) {
        lv_obj_t *mail = plain(plate);
        lv_obj_set_size(mail, LV_SIZE_CONTENT, U(18));
        center_row(mail, U(3));
        icon(mail, PIXEON_ENVELOPE);
        snprintf(buf, sizeof buf, px_tr(S_N_NEW), ui.lock_unread);
        lv_obj_set_style_text_color(label(mail, buf), PX_BLACK, 0);
        lv_obj_align(mail, LV_ALIGN_TOP_RIGHT, -U(10), U(4));
    }
    lv_obj_t *hint = label(plate, px_tr(S_TAP_WAKE));
    lv_obj_set_style_text_color(hint, PX_DARK, 0);
    lv_obj_align(hint, LV_ALIGN_BOTTOM_MID, -U(1), -U(7));
}

void px_ui_show_lock(void) { show_lock(true); }
void px_ui_restore_lock(void) { show_lock(false); }

/* What stays on the glass while the device sleeps. */
void px_ui_show_sleep(void)
{
    if (ui.play==PLAY_STUDIO) st_stop();
    if (ui.play==PLAY_FIELD) { fld_stop(); fd.state=0; }
    fld_keep_draft();
    cue(PX_SND_SLEEP);
    if (ui.prof->role==PX_ROLE_HANDHELD && ui.H>ui.W) {
        sleep_display(overlay(),true,NULL);
        return;
    }
    int id = ui.W > ui.H ? PIXEON_SLEEP_LANDSCAPE : PIXEON_SLEEP, aw, ah;
    px_art_size(id, 0, &aw, &ah);
    lv_obj_center(art(overlay(), id, 0, LV_MAX(1, LV_MIN(ui.W / aw, ui.H / ah))));
}

/* ------------------------------------------------------------------ */

static const void *emoji_glyph_cb(const lv_font_t *font, uint32_t cp, uint32_t next, int32_t *ofs_y, void *user)
{
    (void)next; (void)user;
    const lv_image_dsc_t *img = px_art_glyph(cp, px_s);
    if (img) *ofs_y = font->line_height - font->base_line - (int32_t)img->header.h - (font->line_height - (int32_t)img->header.h) / 2;
    return img;
}

/* Points the emoji font's fallback at the text font for the chosen weight. */
static void use_font(void)
{
    px_font_set_bold(px_model()->bold_text);
    ui.font->line_height = px_font()->line_height;
    ui.font->base_line = px_font()->base_line;
    ui.font->fallback = px_font();
    if (ui.prof->role == PX_ROLE_VIEWER) {
        const lv_font_t *large = px_font_reading(px_model()->bold_text);
        if (!ui.reading) ui.reading = lv_imgfont_create(1, emoji_glyph_cb, NULL);
        ui.reading->line_height = large->line_height;
        ui.reading->base_line = large->base_line;
        ui.reading->fallback = large;
    }
}

void px_ui_init(const px_profile_t *profile)
{
    ui.prof = profile;
    ui.W = profile->width;
    ui.H = profile->height;
    px_s = profile->scale;
    px_greys = profile->grey_levels;

    /* Emoji are an image font placed in front of the text font, so they work in every label. */
    px_art_init(lv_display_get_default(), profile->grey_levels < 4);
    if (!ui.font) ui.font = lv_imgfont_create(1, emoji_glyph_cb, NULL);
    use_font();

    lv_obj_t *scr = lv_screen_active();
    lv_obj_remove_style_all(scr);
    lv_obj_set_scrollable(scr, false);
    lv_obj_set_gesture_bubble(scr,false);    /* swipes anywhere end up here */
    lv_obj_remove_event_cb(scr, swipe_cb);
    lv_obj_add_event_cb(scr, swipe_cb, LV_EVENT_GESTURE, NULL);
    for (lv_indev_t *in = lv_indev_get_next(NULL); in; in = lv_indev_get_next(in))
        lv_indev_set_gesture_min_distance(in, (uint8_t)LV_MIN(255, ui.W / 5));   /* a deliberate sweep, not a wobbly tap */
    lv_obj_set_style_text_font(scr, ui.font, 0);
    lv_obj_set_style_text_color(scr, PX_BLACK, 0);

    lv_obj_t *paper = box(scr, K_PAPER, NULL);
    lv_obj_set_size(paper, ui.W, ui.H);
    lv_obj_set_clickable(paper, profile->role != PX_ROLE_VIEWER);                     /* so a swipe that starts on bare paper is still a swipe */

    ui.bar = box(scr, K_MENUBAR, NULL);
    if(profile->role==PX_ROLE_HANDHELD){
        lv_obj_set_clickable(ui.bar,true);
        pull_target(ui.bar);
    }
    lv_obj_set_size(ui.bar, ui.W, TOP);
    ui.body = plain(scr);
    lv_obj_set_pos(ui.body, 0, TOP);
    lv_obj_set_size(ui.body, ui.W, ui.H - TOP);
    lv_obj_update_layout(scr);

    px_ui_show_home(PX_TAB_CHATS);
}

/* ------------------------------------------------------------------ */
/* test access: what is on screen, by name                             */
/* ------------------------------------------------------------------ */

static const char *kind_name(kind_t k)
{
    switch (k) {
    case K_BUTTON: return "button";
    case K_SCENE:  return "poke";
    case K_ROW:    return "row";
    case K_SWATCH: return "swatch";
    case K_FIELD:  return "field";
    case K_SPEECH:
    case K_BUBBLE: return "bubble";
    case K_SCROLL: return "scroll";
    default:       return "area";
    }
}

static bool is_label(const lv_obj_t *o) { return lv_obj_check_type(o, &lv_label_class); }

/* First text, and first picture, at or under an object. */
static void describe(lv_obj_t *o, const char **text, int *icon_id)
{
    if (is_label(o)) { if (!*text && lv_label_get_text(o)[0]) *text = lv_label_get_text(o); return; }
    box_t *b = lv_obj_get_user_data(o);
    if (b && b->kind == K_CITY_SPRITE && !*text) *text = city_sprite_name(b->icon);
    if (b && b->kind == K_ICON && *icon_id < 0) *icon_id = b->icon;
    uint32_t n = lv_obj_get_child_count(o);
    for (uint32_t i = 0; i < n; i++) describe(lv_obj_get_child(o, (int32_t)i), text, icon_id);
}

/* The name a test uses for a tappable object: its text, else its picture's id, else what it is. */
static void name_of(lv_obj_t *o, char *out, size_t cap)
{
    const char *text = NULL;
    int icon_id = -1;
    box_t *b = lv_obj_get_user_data(o);
    if(b && b->action) { snprintf(out,cap,"%s",b->action); return; }
    if(o==ui.bar){out[0]=0;return;}
    if(o==unread_group) {snprintf(out,cap,"unread");return;}
    if(o==ui.overlay && !px_ui_welcoming()) {snprintf(out,cap,"overlay");return;}
    if(lv_obj_get_parent(o)==ui.bar && !ui.back && o!=unread_group && (!battery_icon || o!=lv_obj_get_parent(battery_icon))) {
        snprintf(out,cap,"profile");return;
    }
    if (battery_icon && o==lv_obj_get_parent(battery_icon)) {snprintf(out,cap,"battery");return;}
    if (o == ui.overlay && px_ui_welcoming()) { snprintf(out, cap, "welcome"); return; }
    describe(o, &text, &icon_id);
    if (ui.play==PLAY_FIELD && fd.page==F_LAKE && b && b->kind==K_BUTTON && icon_id==PIXEON_ICON_NEXT_ROOM) text=T("Change spot");
    static const char *const glyph_names[PX_IC_COUNT] = { "up", "down", "shift", "backspace", "play", "rest", "length-1", "length-2", "length-4", "whiteboard" };
    if (b && b->key) text = !b->glyph ? b->cap : glyph_names[b->glyph - 1];
    if (b && b->kind == K_TUNE) text = "tune";
    if (b && b->kind==K_BUTTON && b->icon==ST_TILE) text="studio";
    if (ui.play==PLAY_STUDIO && o==st.grid) text="roll";
    if (ui.play==PLAY_STUDIO && o==st.overview) text="overview";
    if (b && b->kind == K_CITY_MAP) text = "city-map";
    if (b && b->kind == K_BUTTON && lv_obj_get_child_count(o) == 1) {      /* a button showing only a drawn symbol */
        box_t *g = lv_obj_get_user_data(lv_obj_get_child(o, 0));
        if (g && g->kind == K_GLYPH) text = glyph_names[g->icon];
    }
    if (text) snprintf(out, cap, "%s", text);
    else if (icon_id >= 0 && icon_id < PIXEON_ASSET_COUNT) snprintf(out, cap, "%s", pixeon_emoji[icon_id].id);
    else if (o == ui.pad_img) snprintf(out, cap, "pad");
    else if (lv_obj_check_type(o, &lv_image_class)) snprintf(out, cap, "picture");
    else if (b && b->kind == K_SWATCH) snprintf(out, cap, "shade-%d", b->shade);
    else snprintf(out, cap, "%s", b ? kind_name(b->kind) : "area");
    for (char *p = out; *p; p++) if (*p == '\n' || *p == '"') *p = ' ';
}

typedef struct {
    px_ui_dump_fn out; void *ctx;          /* dumping */
    const char *want; int nth; bool exact, found; int x, y;   /* finding */
} walk_t;

static bool contains_nocase(const char *hay, const char *needle)
{
    size_t n = strlen(needle);
    for (; *hay; hay++) {
        size_t i = 0;
        while (i < n && hay[i] && tolower((unsigned char)hay[i]) == tolower((unsigned char)needle[i])) i++;
        if (i == n) return true;
    }
    return n == 0;
}

static void walk(lv_obj_t *o, walk_t *w)
{
    if (lv_obj_is_hidden(o)) return;
    lv_area_t a;
    lv_obj_get_coords(o, &a);
    bool shown = lv_obj_is_visible(o);
    bool tappable = lv_obj_is_clickable(o) && o != lv_screen_active() &&
                    !(lv_obj_check_type(o,&lv_obj_class) && lv_obj_is_scrollable(o));    /* the screen itself is not a target */
    if (shown && (tappable || is_label(o))) {
        /* the part of it that is really on screen: lists clip their rows */
        lv_area_t v = a;
        for (lv_obj_t *p = lv_obj_get_parent(o); p; p = lv_obj_get_parent(p)) {
            lv_area_t pa;
            lv_obj_get_coords(p, &pa);
            v.x1 = LV_MAX(v.x1, pa.x1); v.y1 = LV_MAX(v.y1, pa.y1);
            v.x2 = LV_MIN(v.x2, pa.x2); v.y2 = LV_MIN(v.y2, pa.y2);
            if (v.x1 > v.x2 || v.y1 > v.y2) { shown = false; break; }
        }
        if (shown) {
            char name[96], line[160];
            box_t *b = is_label(o) ? NULL : lv_obj_get_user_data(o);
            if (tappable) name_of(o, name, sizeof name);
            else { snprintf(name, sizeof name, "%s", lv_label_get_text(o)); for (char *p = name; *p; p++) if (*p == '\n' || *p == '"') *p = ' '; }
            if (w->out && name[0]) {
                snprintf(line, sizeof line, "%s %d %d %d %d \"%s\"%s%s", tappable ? "TAP" : "TXT",
                         (int)v.x1, (int)v.y1, (int)lv_area_get_width(&v), (int)lv_area_get_height(&v), name,
                         tappable ? (b ? " " : "") : "", tappable && b ? (b->checked ? "on" : kind_name(b->kind)) : "");
                w->out(line, w->ctx);
            }
            if (w->want && tappable && !w->found && (w->exact ? !strcasecmp(name, w->want) : contains_nocase(name, w->want)) && w->nth-- == 0) {
                w->found = true;
                w->x = (v.x1 + v.x2) / 2; w->y = (v.y1 + v.y2) / 2;
            }
        }
    }
    uint32_t n = lv_obj_get_child_count(o);
    for (uint32_t i = 0; i < n; i++) walk(lv_obj_get_child(o, (int32_t)i), w);
}

void px_ui_dump(px_ui_dump_fn out, void *ctx)
{
    static const char *const compose[] = { "none", "pad", "emoji", "keys", "tune", "play" };
    char line[160];
    walk_t w = { .out = out, .ctx = ctx };
    int gi = px_ui_open_game();
    if (ui.locked) snprintf(line, sizeof line, "SCREEN lock unread=%d", ui.lock_unread);
    else if (status_sheet) snprintf(line,sizeof line,"SCREEN status");
    else if (ui.overlay) snprintf(line, sizeof line, "SCREEN picture");
    else if (ui.play == PLAY_PAGE) snprintf(line, sizeof line, "SCREEN whiteboard room=%d strokes=%d ink=%d", ui.page_room, (int)ui.page.seg_count, 1000 - ink_used(&ui.page));
    else if (ui.play == PLAY_VIEW) snprintf(line, sizeof line, "SCREEN page");
    else if (ui.play == PLAY_FIELD) snprintf(line,sizeof line,"SCREEN field app=%d panel=%d phase=%d frame=%d playing=%d entries=%d",fd.app,fd.page,fd.state,fd.frame,fd.playing,fld_count(0,228)+fishing_seen());
    else if (ui.play == PLAY_STUDIO) snprintf(line,sizeof line,"SCREEN studio panel=%d lane=%d page=%d bpm=%d playing=%d",st.screen,st.lane,st.page,st.song.bpm,st.playing);
    else if (ui.play == PLAY_CITY) snprintf(line, sizeof line, "SCREEN city night=%d place=%d line=%d district=%d hat=%d try=%d", city.view.night, lv_obj_is_hidden(city.card) ? -1 : city.who, city.remark, city.view.district, city.view.hat, lv_obj_is_hidden(city.rack)?-1:city.pick);
    else if (ui.play == PLAY_DICE) snprintf(line, sizeof line, "SCREEN dice face=%d", ui.die);
    else if (gi >= 0) {
        const px_game_t *g = &px_model()->games[gi];
        snprintf(line, sizeof line, "SCREEN game %08x state=%d seat=%d turn=%d moves=%d result=%d other=\"%s\"", (unsigned)g->session,
                 g->state, g->seat, g->four.turn, g->four.moves, g->four.state, g->other);
    }
    else if (ui.room < 0) snprintf(line, sizeof line, "SCREEN home tab=%d", ui.tab);
    else snprintf(line, sizeof line, "SCREEN chat room=%d compose=%s tool=%d shade=%d strokes=%d text=\"%s\"",
                  ui.room, compose[ui.compose], ui.tool_width, ui.shade, (int)ui.card.seg_count, ui.text);
    if (ui.room >= 0 && ui.tune_len && !ui.overlay) { out(line, ctx); snprintf(line, sizeof line, "TUNE notes=%d step_ms=%d", ui.tune_len, ui.tune_tempo * 5); }
    out(line, ctx);
    /* The comparison number is public. Never dump a typed registration PIN. */
    if (px_ui_config_open() && (setup.phase==PX_SETUP_COMPARE ||
                              (setup.phase==PX_SETUP_KEY && !setup.registration))) {
        snprintf(line,sizeof line,"SETUP %.6s",setup.detail);
        out(line,ctx);
    }
    walk(status_sheet?status_sheet:lv_screen_active(), &w);
}

bool px_ui_find(const char *name, int nth, int *x, int *y)
{
    walk_t w = { .want = name, .nth = nth, .exact = true };                /* a whole name wins over part of one */
    walk(status_sheet?status_sheet:lv_screen_active(), &w);
    if (!w.found) { w = (walk_t){ .want = name, .nth = nth }; walk(status_sheet?status_sheet:lv_screen_active(), &w); }
    if (w.found) { *x = w.x; *y = w.y; }
    return w.found;
}
