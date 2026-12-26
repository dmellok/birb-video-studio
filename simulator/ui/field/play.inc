// Copyright (c) 2026 Kayden D'Mello | SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
/* Four local tools with one explicitly confirmed card composer. Included from px_app.c */
#include <time.h>
#include <stdarg.h>
#include "words.inc"
enum {
    F_LAKE,
    F_GARDEN,
    F_BOOK,
    F_EDIT,
    F_CATCH,
    F_DETAIL,
    F_INDEX,
    F_RECORD,
    F_BOARD,
    F_CROP,
    F_TOOLS,
    F_STAMP,
    F_WATCH,
    F_CHAT,
    F_SEND,
    F_RECEIVE,
    F_NEW,
    F_REPLACE,
    F_FISH_GUIDE
};
enum {
    A_BACK = 1,
    A_LOCATION,
    A_PREV_WATER,
    A_BAIT,
    A_CAST,
    A_STRIKE,
    A_REEL,
    A_EASE,
    A_RELEASE,
    A_NICK,
    A_SHARE,
    A_RECORD,
    A_BOARD,
    A_SORT,
    A_ROOM,
    A_WEEK,
    A_OPENBOOK,
    A_FAV,
    A_PREV,
    A_NEXT,
    A_CARE,
    A_SCOUT,
    A_TIME,
    A_PLANT,
    A_CHOICE,
    A_ACCEPT,
    A_CANCEL,
    A_SEND,
    A_PLAY,
    A_DUP,
    A_BLANK,
    A_UNDO,
    A_CLEAR,
    A_MIRROR,
    A_ONION,
    A_DELETE,
    A_TOOLS,
    A_STAMP,
    A_SPEED,
    A_BOUNCE,
    A_SOUND,
    A_RESIZE,
    A_NEW,
    A_SAVE,
    A_LOAD,
    A_REMIX,
    A_REPLACE,
    A_BRUSH,
    A_STOP,
    A_FAVLIST,
    A_RECENT,
    A_YES,
    A_SEASON,
    A_FLIPY,
    A_ZOOM,
    A_PAN,
    A_FLICKS,
    A_CHALLENGE,
    A_GUIDE_FILTER,
    A_INK = 100,
    A_STICKER = 140,
    A_PLOT = 170,
    A_CAT = 180,
    A_SPEC = 300,
    A_ROOMSEL = 600,
    A_BEST = 650
};
static const char *const fld_titles[] = {"Gone Fishing", "Pocket Garden", "Field Guide", "Flipbook"};
static const char *const fld_waters[] = {"Duck Pond",  "Railway Bridge", "Mossy Creek",
                                         "Breakwater", "Moonlight Lake", "The Deep"};
static const char *const fld_bait[] = {"Crumb", "Worm", "Lure", "Fly"};
static const char *const fld_category[] = {
    "Fish",       "Flowers",        "Mushrooms", "Beetles", "Butterflies & moths",
    "Other bugs", "Trees & shrubs", "Visitors"};
static const int fld_start[] = {0, 64, 100, 132, 156, 176, 200, 216, 228};
static const char *const fld_pet[] = {"",       "Pip",   "Buttons", "Gus",    "Miso",  "Captain",
                                      "Pickle", "Socks", "Sprout",  "Noodle", "Toast", "Dumpling"};
static const char *const fld_adj[] = {"Dappled", "Moon",  "Silver", "Velvet",
                                      "Honey",   "Cloud", "Pepper", "Dusky"};
static const char *const fld_species[][8] = {
    {NULL}, /* Fish use their own 16 families below. */
    {"Daisy", "Rose", "Lily", "Poppy", "Aster", "Orchid", "Bell", "Flax"},
    {"Morel", "Inkcap", "Milkcap", "Bolete", "Parasol", "Bonnet", "Puffball", "Button"},
    {"Chafer", "Weevil", "Scarab", "Ladybird", "Rhino", "Stag", "Longhorn", "Click"},
    {"Skipper", "Blue", "Swallowtail", "Admiral", "Emperor", "Moth", "Cabbage", "Silkwing"},
    {"Snail", "Looper", "Bee", "Hoverfly", "Slug", "Grub", "Dragonfly", "Jumper"},
    {"Pine", "Birch", "Willow", "Juniper", "Apple", "Plum", "Spruce", "Maple"},
    {"Hare", "Fox", "Vole", "Rabbit", "Kitten", "Mouse", "Bunny", "Lynx"}};
/* "Moon Koi": the variety goes before the name, joined the German way or the Chinese way, or after it. */
static void fld_variety(char *out, size_t cap, const char *variety, const char *kind)
{
    int lang = px_lang();
    if (lang == 1 || lang == 2 || lang == 4) {
        snprintf(out, cap, "%s %s", T(kind), T(variety));
    } else {
        snprintf(out, cap, lang == 3 ? "%s-%s" : lang == 5 ? "%s%s" : "%s %s", T(variety), T(kind));
    }
}
static int fld_cat(int id)
{
    int i = 0;
    while (i < 7 && id >= fld_start[i + 1]) {
        i++;
    }
    return i;
}
static const char *fld_name(int id)
{
    static char name[48];
    int cat = fld_cat(id), n = id - fld_start[cat];
    if (cat == 0) {
        static const char *const families[] = {
            "Koi", "Reef Shark", "Seahorse", "Catfish", "Sailfish", "Puffer", "Bannerfish", "Ray",
            "Eel", "Betta", "Hammerhead", "Mudskipper", "Lionfish", "Sawfish", "Sunfish", "Angler"
        };
        fld_variety(name, sizeof name, fld_adj[n / 8], families[n % 16]);
    } else {
        fld_variety(name, sizeof name, fld_adj[n / 8], fld_species[cat][n % 8]);
    }
    return name;
}
static const char *const fld_clues[] = {"Try another bait",  "Mix two beds",  "Try showers",
                                        "Check a tree",      "Grow flowers",  "Look after rain",
                                        "Explore in winter", "Visit at night"};
static const char *const fld_lore[] = {"Bites best when you look away.",  "Keeps a little rain for the bees.",
                                       "Lives under yesterday's leaves.", "Polishes its coat on wet grass.",
                                       "Navigates by the garden lights.", "Very busy. Plans unclear.",
                                       "An excellent place for a nap.",   "Pretends it was never here."};
typedef struct {
    uint32_t version, seed[64], turn;
    uint16_t date[FIELD_COUNT], last_day, streak, longest, total;
    uint8_t seen[29], fav[29], recent[6], plot[3], growth[3], place[64], nick[64], gift[29], phase, season;
    uint16_t record_day[64], run[64];
    px_find_t latest, tiny, rare;
} fld_journal_t;
typedef struct {
    px_song_t score;
    uint8_t data[FIELD_MAX];
} fld_reel_t;
static size_t (*fld_io)(int, void *, size_t, bool);
void px_ui_field_store(size_t (*fn)(int, void *, size_t, bool))
{
    fld_io = fn;
}
static fld_journal_t fj;
static struct {
    int app, page, source, place, bait, state, plot, choice, cat, offset, filter, sort,
        board, room, kind, after;
    int history[12], depth, frame, ink, brush, direction, sound, undo_frame, lastx, lasty, zoom, pan;
    bool fresh, record, released, week, playing, onion, undo, received, committing, loaded, pending;
    uint32_t start, wait, tick;
    px_reel_t reel;
    px_find_t target;
    lv_obj_t *meter, *progress_label, *tension_label;
    int guide_at;
    bool favourites;
    uint16_t face;
    char recipient[24], note[72];
    px_find_t item;
    px_film_t *film, *incoming;
    uint8_t undo_data[1024];
    px_song_t score, in_score;
    lv_obj_t *panel, *stage;
    lv_timer_t *clock;
} fd;
static uint16_t fld_day(void)
{
    time_t now = time(NULL);
    return now >= 1704067200 && now < ((int64_t)65535 * 86400) ? (uint16_t)(now / 86400) : 0;
}
static bool fld_has(const uint8_t *bits, int id)
{
    return (bits[id / 8] >> (id % 8)) & 1;
}
static void fld_set(uint8_t *bits, int id)
{
    bits[id / 8] |= 1u << (id % 8);
}
static int fld_count(int a, int b)
{
    int n = 0;
    for (int i = a; i < b; i++) {
        n += fld_has(fj.seen, i);
    }
    return n;
}
static void fld_note(const char *s)
{
    snprintf(fd.note, sizeof fd.note, "%s", T(s));
}
static void fld_save(void)
{
    if (fld_io && fld_io(0, &fj, sizeof fj, true) != sizeof fj) {
        fld_note("Storage full. In memory only.");
    }
}
static void fld_collect(int id, bool gift)
{
    fd.fresh = !fld_has(fj.seen, id);
    if (fd.fresh) {
        fld_set(fj.seen, id);
        fj.date[id] = fld_day();
        if (gift) {
            fld_set(fj.gift, id);
        }
    }
    if (!gift) {
        fj.gift[id / 8] &= ~(1u << (id % 8));
    }
    int last = 5;
    for (int i = 0; i < 6; i++) {
        if (fj.recent[i] == id) {
            last = i;
            break;
        }
    }
    memmove(fj.recent + 1, fj.recent, last);
    fj.recent[0] = id;
}
static void fld_init(void)
{
    if (fd.loaded) {
        return;
    }
    fd.loaded = true;
    bool ok = fld_io && fld_io(0, &fj, sizeof fj, false) == sizeof fj && fj.version == 1 && fj.phase < 4 &&
              fj.season < 4;
    for (int j = 0; j < 3; j++) {
        if (fj.plot[j] < 64 || fj.plot[j] >= 228 || fj.growth[j] > 3) {
            ok = false;
        }
    }
    for (int j = 0; j < 64; j++) {
        if (fj.place[j] > 5 || fj.nick[j] > 11) {
            ok = false;
        }
    }
    if (!ok) {
        memset(&fj, 0, sizeof fj);
        fj.version = 1;
        memset(fj.recent, 255, sizeof fj.recent);
        fj.plot[0] = 64;
        fj.plot[1] = 100;
        fj.plot[2] = 200;
        for (int i = 0; i < 3; i++) {
            fj.growth[i] = 3;
            fld_collect(fj.plot[i], false);
        }
        fj.last_day = fld_day();
        fj.turn = lv_tick_get() ^ (uint32_t)px_model()->face;
    }
    fd.ink = 3;
    fd.brush = 1;
    fd.onion = true;
}
static uint32_t field_noise;
void px_ui_field_seed(uint32_t seed) { field_noise=seed; }
static unsigned fld_random(void)
{
    uint32_t n = field_noise ^ lv_rand(1, 0x7fffffff) ^ (fj.turn++ * 2654435761u);
    return n ? n : 1;
}
static int fld_phase(void)
{
    time_t now = time(NULL);
    struct tm *tm = fld_day() ? localtime(&now) : NULL;
    return (fj.phase + (tm ? ((tm->tm_hour + 18) % 24) / 6 : 0)) % 4;
}
static int fld_season(void)
{
    time_t now = time(NULL);
    struct tm *tm = fld_day() ? localtime(&now) : NULL;
    return (fj.season + (tm ? ((tm->tm_mon + 1) / 3) % 4 : 0)) % 4;
}
static void fld_grow(int i)
{
    if (fj.growth[i] < 3 && ++fj.growth[i] == 3) {
        fld_collect(fj.plot[i], false);
    }
}
static void fld_today(void)
{
    uint16_t day = fld_day();
    if (day && day != fj.last_day) {
        int elapsed = fj.last_day && day > fj.last_day ? LV_MIN(3, day - fj.last_day) : 0;
        while (elapsed-- > 0) {
            for (int i = 0; i < 3; i++) {
                fld_grow(i);
            }
        }
        fj.last_day = day;
        fld_save();
    }
}
static void fld_act(lv_event_t *e);
/* A phrase wider than its place is a translation to shorten: the simulator's tests count them. */
static int fld_tight;
static void fld_fit(const char *text, int room)
{
    if (text && text_w(text) > room) {
        fld_tight++;
#ifdef PX_PACK_FILE
        fprintf(stderr, "too wide in %s by %d: %s\n", px_lang_code(px_lang()), text_w(text) - room, text);
#endif
    }
}
int px_ui_field_tight(void) { return fld_tight; }
const char *px_ui_field_word(const char *english) { return fld_tr(english); }
static void fld_text(int x, int y, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    char buf[120];
    vsnprintf(buf, sizeof buf, T(fmt), ap);
    va_end(ap);
    fld_fit(buf, U(2 * LV_MIN(x, 240 - x)));
    st_text(fd.panel, buf, x, y);
}
static lv_obj_t *fld_button(int id, const char *text, int x, int y, int w, int h, bool main)
{
    text = T(text);
    int room=U(w-8);
    lv_obj_t *o =
        button(fd.panel, -1, text, U(w), U(h), main ? BTN_MAIN : BTN_OUTLINE, fld_act, (void *)(intptr_t)id);
    /* Tighten short captions only when the 1x font needs the extra space. */
    if(px_s==1 && text_w(text)>room) {
        lv_point_t size;
        lv_text_get_size(&size,text,ui.font,-1,0,LV_COORD_MAX,LV_TEXT_FLAG_NONE);
        if(size.x<=room) lv_obj_set_style_text_letter_space(o,-1,0);
        else fld_fit(text,room);
    } else fld_fit(text,room);
    lv_obj_set_pos(o, U(x), U(y));
    return o;
}
static void fld_pair(int y, int id, const char *name, int other, const char *second)
{
    fld_button(id, name, 6, y, 112, 35, false);
    fld_button(other, second, 122, y, 112, 35, true);
}
static void fld_img(int id, int frame, int x, int y, int scale)
{
    lv_obj_t *o = art(fd.panel, id, frame, U(scale));
    lv_obj_set_pos(o, U(x), U(y));
}
static void fld_stop(void)
{
    if (fd.playing && on_studio) {
        on_studio(NULL, false);
    }
    fd.playing = false;
    if (fd.clock) {
        lv_timer_delete(fd.clock);
        fd.clock = NULL;
    }
}
static void fld_deleted(lv_event_t *e)
{
    (void)e;
    fld_stop();
    fd.stage = fd.panel = fd.meter = fd.progress_label = fd.tension_label = NULL;
    if (ui.play != PLAY_FIELD && fd.incoming) {
        free(fd.incoming);
        fd.incoming = NULL;
    }
}
static void fld_refresh(void)
{
    if (!fd.pending) {
        fd.pending = true;
        go_play();
    }
}
static void fld_push(int p)
{
    if (fd.depth >= 12) {
        return;
    }
    fd.history[fd.depth++] = fd.page;
    fd.page = p;
    fld_refresh();
}
static void fld_pop(void)
{
    if (fd.depth) {
        fd.page = fd.history[--fd.depth];
        fld_refresh();
    } else if (fd.source >= 0 && fd.source < px_model()->room_count) {
        go_chat(fd.source, PX_COMPOSE_NONE);
    } else {
        go_home(PX_TAB_PLAY);
    }
}
static void fld_back(lv_event_t *e)
{
    (void)e;
    fld_stop();
    fd.note[0] = 0;
    if (fd.page == F_CATCH && !fd.released) {
        fld_note("Release your catch first");
        fld_refresh();
        return;
    }
    if (fd.page == F_LAKE && fd.state) {
        fd.state = 0;
        fld_refresh();
        return;
    }
    fld_pop();
}
static void fld_fish_draw(lv_layer_t *l, int x, int y, int scale, px_fish_t f, int pose)
{
    if (px_new_catch(f.body)) {
        int index = f.body - PX_CATCH_BASE;
        int art_id = (f.feature ? PIXEON_RARE_CATCH : PIXEON_CATCH) + index;
        int column = f.feature ? f.feature - 1 : 4 * f.variant + pose % 4;
        px_art_draw(l, art_id, column, x, y, scale, false);
        return;
    }
    /* A whole pose keeps the tail, dorsal fin and mouth on the body even
     * through a turn. Only eyes, spots and rare adornments are overlaid. */
    int shape = f.body % 16;
    int phase = pose % 4;
    px_art_draw(l, PIXEON_FIELD_BODY + f.body, 4 * f.variant + phase, x, y, scale, false);
    px_art_draw(l, PIXEON_FIELD_MARK + shape, f.mark, x, y, scale, false);
    int look = pose % 19 == 14 ? 10 : f.eye;
    int eye = look < 8 ? PIXEON_FIELD_EYE : PIXEON_FIELD_WINK;
    px_art_draw(l, eye + shape, look % 8, x, y, scale, false);
    if (f.stars >= 3) {
        px_art_draw(l, PIXEON_FIELD_FEATURE + shape, f.feature, x, y, scale, false);
    }
}
static void fld_scene(lv_event_t *e)
{
    lv_layer_t *l = lv_event_get_layer(e);
    lv_area_t a;
    lv_obj_get_coords(lv_event_get_target_obj(e), &a);
    int x = a.x1, y = a.y1, beat = (fd.tick / 4) % 4;
#define FA(pic, fr, u, v, m) px_art_draw(l, pic, fr, x + U(u), y + U(v), U(m), false)
#define FR(u, v, w, h, c) px_fill(l, x + U(u), y + U(v), x + U((u) + (w)) - 1, y + U((v) + (h)) - 1, c)
    if (fd.page == F_LAKE) {
        FA(PIXEON_FIELD_SCENE + ((int[]){2, 0, 3, 4, 5})[fd.place], 0, 0, 0, 1);
        if (fd.state) {
            int progress = fd.state == 3 ? fd.reel.progress : 0;
            int bx = 138 - progress * 44 / 100;
            int yy = fd.state == 2 ? 100 : 87 + beat % 2 * 2;
            for (int i = 76; i <= bx; i++) {
                FR(i, 21 - LV_MIN(i - 76, bx - i) / 3, 1, 1, PX_BLACK);
            }
            FR(bx, 21, 1, yy - 21, PX_BLACK);
            FR(bx - 3, yy, 7, 10, PX_BLACK);
            FR(bx - 2, yy + 4, 5, 4, PX_WHITE);
            FR(bx - 10, yy + 10, 21, 1, PX_BLACK);
            FR(bx - 8, yy + 12, 17, 1, PX_WHITE);
            if (fd.state == 2) {
                FR(bx + 11, yy - 15, 3, 10, PX_BLACK);
                FR(bx + 11, yy - 3, 3, 3, PX_BLACK);
            }
            if (fd.state == 2 || progress) {
                for (int sign = -1; sign <= 1; sign += 2) {
                    FR(bx + sign * 8, yy + 3, 2, 3, PX_WHITE);
                    FR(bx + sign * 11, yy, 2, 2, PX_WHITE);
                    FR(bx + sign * 17, yy + 5, 2, 2, PX_WHITE);
                }
            }
        }
        FA(PIXEON_FIELD_PLAYER, beat, 1, 1, 2);
        for (int i = 0; i < 3; i++) {
            int j = (int)(fd.tick % 16);
            FR(98 + i * 32 + j / 3, 115 - i * 17, 8, 1, PX_WHITE);
        }
    } else if (fd.page == F_GARDEN) {
        int phase = fld_phase();
        FA(PIXEON_FIELD_SCENE + (phase == 3 ? 8 : phase == 1 ? 7 : 6), 0, 0, 0, 1);
        FA(PIXEON_FIELD_PLAYER + 1, beat, 37 + (int)(fd.tick / 6 % 25), 7, 1);
        for (int j = 0; j < 3; j++) {
            int n = fj.growth[j];
            int u = 37 + 72 * j;
            if (!n) {
                FR(u - 2, 105, 6, 4, PX_BLACK);
                FR(u, 106, 2, 1, PX_WHITE);
            } else if (n < 3) {
                FR(u, 108 - 9 * n, 2, 9 * n, PX_BLACK);
                FR(u - 4, 106 - 8 * n, 5, 4, PX_BLACK);
                FR(u + 2, 109 - 7 * n, 5, 4, PX_BLACK);
            } else {
                FA(PIXEON_FIELD_LIFE + fj.plot[j] - 64, 0, u - 32, 48, 2);
            }
            if (j == fd.plot) {
                FR(u - 30, 126, 60, 2, PX_BLACK);
                FR(u - 3, 128, 6, 2, PX_BLACK);
            }
        }
        int moth = phase == 3 ? 105 : 95;
        FA((beat % 2 ? PIXEON_FIELD_SKITTER - 68 : PIXEON_FIELD_LIFE) + moth, 0, 118 + beat * 3, 8 + beat, 1);
    } else if (fd.item.kind == FIELD_FISH) {
        int shift = (int)(fd.tick / 3 % 16);
        shift = shift < 8 ? shift : 15 - shift;
        fld_fish_draw(l, x + U(7 + shift), y + U(2 + beat), U(3), px_fish(fd.item.id, fd.item.seed), fd.tick);
        for (int j = 0; j < 3; j++) {
            int u = 203 + 5 * j, v = 43 - j * 13 - beat;
            FR(u, v, 4, 1, PX_BLACK);
            FR(u, v + 5, 4, 1, PX_BLACK);
            FR(u - 1, v + 1, 1, 4, PX_BLACK);
            FR(u + 4, v + 1, 1, 4, PX_BLACK);
        }
        FR(188, 120, 12, 1, PX_DARK);
        FR(24, 126, 19, 1, PX_DARK);
    } else {
        int id = fd.item.id;
        bool bug = id >= FIELD_BEETLE && id < FIELD_TREE;
        int motion = fd.tick % 18 == 14 ? 2 : ((fd.tick % 6 >= 3) ? 1 : 0);
        if (bug && motion) {
            FA(PIXEON_FIELD_SKITTER + id - FIELD_BEETLE, motion - 1, 46, 0, 4);
        } else {
            FA(PIXEON_FIELD_LIFE + id - 64, 0, 46, 0, 4);
        }
    }
#undef FA
#undef FR
}
static void fld_timer(lv_timer_t *t);
static void fld_watch(int ms)
{
    fd.clock = lv_timer_create(fld_timer, ms, NULL);
}
static void fld_panorama(int y)
{
    if (!px_pack_ok()) {
        fld_text(120, y + 52, "Art pack unavailable");
        return;
    }
    lv_obj_t *o = fd.stage = plain(fd.panel);
    lv_obj_set_size(o, U(220), U(132));
    lv_obj_align(o,LV_ALIGN_TOP_MID,0,U(y));
    lv_obj_add_event_cb(o, fld_scene, LV_EVENT_DRAW_MAIN, NULL);
    if (ui.prof->fast_partial && (fd.page == F_LAKE || fd.page == F_GARDEN || fd.item.kind == FIELD_FISH ||
                                  (fd.item.id >= FIELD_BEETLE && fd.item.id < FIELD_TREE))) {
        fld_watch(fd.item.kind == FIELD_FISH && fd.page != F_LAKE ? 220 : 180);
    }
}
#include "fishing.inc"
#include "nature.inc"
#include "flip.inc"
#include "../post/post.inc"
#include "share.inc"
