// Copyright (c) 2026 Kayden D'Mello | SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
static void fld_send(void)
{
    if (fd.committing || fd.page != F_SEND) {
        return;
    }
    px_model_t *m = px_model();
    px_room_t *r = fd.room >= 0 && fd.room < m->room_count ? m->rooms + fd.room : NULL;
    if (!r || r->kind != fd.kind || r->face != fd.face || strcmp(r->name, fd.recipient)) {
        fld_pop();
        return;
    }
    px_card_t *c = malloc(sizeof *c);
    if (!c) {
        fld_note("Out of memory");
        return;
    }
    px_card_clear(c);
    char buf[92];
    if (fd.app == 3) {
        c->field_len = px_film_encode(fd.film, c->field, FIELD_MAX);
        if (!c->field_len) {
            free(c);
            fld_note("Too detailed. Simplify frames.");
            return;
        }
        snprintf(buf, sizeof buf, T("Flipbook  /  %d frames"), fd.film->n);
        if (fd.score.bpm) {
            int tempo;
            c->song = fd.score;
            c->tune_len = px_song_fallback(&c->song, c->tune, &tempo);
            c->tune_tempo = tempo;
        }
    } else {
        c->field_len = px_find_encode(&fd.item, c->field);
        if (fd.item.kind == FIELD_FISH) {
            px_fish_t f = px_fish(fd.item.id, fd.item.seed);
            if (modern(fd.item) && f.grams >= 10000) {
                snprintf(buf,sizeof buf,T("%s  /  %d.%d cm\n%lu.%lu kg, released"),item_name(fd.item),
                         f.size/10,f.size%10,(unsigned long)f.grams/1000,(unsigned long)f.grams/100%10);
            } else {
                snprintf(buf,sizeof buf,T(fd.item.id==PX_BOOT ? "%s  /  %d.%d cm\n%lu g" : "%s  /  %d.%d cm\n%lu g, released"),
                         item_name(fd.item), f.size/10, f.size%10, (unsigned long)f.grams);
            }
        } else {
            snprintf(buf, sizeof buf, "%s  /  %s", T(fld_plantable(fd.item.id) ? "Garden gift" : "Discovery"),
                     item_name(fd.item));
        }
    }
    px_card_set_text(c, buf);
    fd.committing = true;
    px_msg_t *msg = px_model_add_msg(r);
    msg->card = c;
    msg->own = true;
    msg->face = m->face;
    snprintf(msg->name, sizeof msg->name, "%s", m->name);
    msg->status = PX_MSG_QUEUED;
    submit_card(fd.room, msg);
    if (msg->status == PX_MSG_FAILED) {
        cue(PX_SND_FAILED);
    }
    go_chat(fd.room, PX_COMPOSE_NONE);
}
static void fld_confirm(void)
{
    fld_text(120, 12, "Send to");
    fld_text(120, 39, "%s", fd.recipient);
    fld_text(120, 61, "%s", T(st_room_type(fd.kind)));
    if (fd.app == 3) {
        fld_img(PIXEON_FIELD_PLAYER + 3, 0, 60, 96, 3);
        fld_text(120, 234, "%d frames   /   %s", fd.film->n, T(fd.score.bpm ? "Studio song" : "Silent"));
    } else {
        fld_panorama(87);
        fld_text(120, 234, "%s", item_name(fd.item));
    }
    fld_text(120, 257, "%s", fd.note);
    fld_button(A_BACK, "Change chat", 7, 286, 226, 34, false);
    fld_pair(337, A_CANCEL, "Cancel", A_SEND, "Send");
}
static void fld_chats(void)
{
    px_model_t *m = px_model();
    lv_obj_t *list = scroll_list(ui.body, 0, lv_obj_get_height(ui.body));
    lv_obj_update_layout(list);
    lv_obj_t *g = group(list, T(m->room_count ? "Choose a chat" : "No chats yet"));
    for (int i = 0; i < m->room_count; i++) {
        px_room_t *r = m->rooms + i;
        lv_obj_t *left;
        row(g, &left, r->name, T(st_room_type(r->kind)), fld_act, (void *)(intptr_t)(A_ROOMSEL + i));
        lv_obj_center(
            r->kind == PX_ROOM_DIRECT
                ? face(left, room_portrait(r))
                : icon(left, r->kind == PX_ROOM_GROUP ? PIXEON_ICON_PRIVATE_GROUP : PIXEON_ICON_PUBLIC_ROOM));
    }
}
static void fld_timer(lv_timer_t *t)
{
    if (ui.play != PLAY_FIELD || fd.clock != t || fd.pending || ui.overlay || ui.locked) {
        return;
    }
    /* Nobody has touched the screen for a while: the scenery holds still and a film stops, so a birb left
     * open (or carried, which keeps it from locking) does not go on refreshing the panel. */
    uint32_t untouched = lv_display_get_inactive_time(NULL);
    if (fd.page == F_WATCH) {
        if (untouched > 60000) {
            fld_stop();
            fld_refresh();
            return;
        }
    } else if (untouched > 20000 && !(fd.page == F_LAKE && fd.state != 0)) {
        lv_timer_pause(t);
        return;
    }
    fd.tick++;
    if (fd.app==4) {
        if (fd.stage) lv_obj_invalidate(fd.stage);
        if (fd.page==B_ROUTE && fd.tick>=12) lv_timer_pause(t);
        return;
    }
    if (fd.page == F_LAKE) {
        uint32_t elapsed = lv_tick_elaps(fd.start);
        if (fd.state == 1 && elapsed >= fd.wait) {
            fd.state = 2;
            cue(PX_SND_DELIVERED);
            fd.start = lv_tick_get();
            fld_refresh();
            return;
        }
        if (fd.state == 2 && elapsed > (ui.prof->fast_partial ? 4800 : 8200)) {
            fd.state = 0;
            fld_lost();
            fld_note("It got away. Try again.");
            fld_refresh();
            return;
        }
        if (fd.state==3) {
            fishing_move(PX_REEL_IDLE);
            return;
        }
        if (fd.tick % 3 || !ui.prof->fast_partial) {
            return;
        }
    } else if (fd.page == F_WATCH) {
        px_film_t *f = fld_film();
        if (f->n > 1) {
            if (f->bounce &&
                ((fd.frame == 0 && fd.direction < 0) || (fd.frame == f->n - 1 && fd.direction > 0))) {
                fd.direction = -fd.direction;
            }
            fd.frame = (fd.frame + fd.direction + f->n) % f->n;
        }
    } else if (fd.page == F_GARDEN && fd.tick % 4) {
        return;
    } else if (fd.page != F_GARDEN && fd.item.kind != FIELD_FISH && fd.tick % 3 && fd.tick % 18 != 14 &&
               fd.tick % 18 != 15) {
        return;
    }
    if (fd.stage) {
        lv_obj_invalidate(fd.stage);
    }
}
static void fld_act(lv_event_t *e)
{
    int id = (int)(intptr_t)lv_event_get_user_data(e);
    if (fd.pending || ui.play != PLAY_FIELD || fd.committing) {
        return;
    }
    flick.ready=false;
    fd.note[0] = 0;
    if (id >= A_ROOMSEL && id < A_ROOMSEL + PX_ROOMS_TOTAL) {
        fd.room = id - A_ROOMSEL;
        if (fd.room >= px_model()->room_count) {
            return;
        }
        px_room_t *r = px_model()->rooms + fd.room;
        fd.face = r->face;
        fd.kind = r->kind;
        snprintf(fd.recipient, sizeof fd.recipient, "%s", r->name);
        fld_push(F_SEND);
        return;
    }
    if (id >= A_CAT && id < A_CAT + 8) {
        fd.filter = 0;
        fd.offset = 0;
        fd.cat = id - A_CAT;
        fld_push(F_INDEX);
        return;
    }
    if (id >= A_SPEC && id < A_SPEC + 228) {
        int i = id - A_SPEC;
        if (fd.page==F_FISH_GUIDE && px_new_catch(i)) {
            if (!creel.best[i-PX_CATCH_BASE].seed) return;
            fd.item=creel.best[i-PX_CATCH_BASE];
            fd.fresh=false;
            fld_push(F_DETAIL);
            return;
        }
        if (!fld_has(fj.seen, i)) {
            return;
        }
        fd.item = i < 64 ? fld_best(i) : (px_find_t){FIELD_GIFT, i, 0, 0, fld_random(), fj.date[i], 0};
        fd.fresh = false;
        fld_push(F_DETAIL);
        return;
    }
    if (id >= A_BEST && id < A_BEST + 4) {
        fd.item=fishing_record(id-A_BEST);
        if (!fd.item.seed) return;
        fd.fresh = false;
        fld_push(F_DETAIL);
        return;
    }
    if (id >= A_PLOT && id < A_PLOT + 3) {
        fd.plot = id - A_PLOT;
        fld_refresh();
        return;
    }
    switch (id) {
    case A_BACK:
        fld_back(NULL);
        return;
    case A_NEXT:
    case A_PREV: {
        int dir = id == A_PREV ? -1 : 1;
        if (fd.page==F_FISH_GUIDE) {
            fd.guide_at+=dir*6;
        } else if (fd.page == F_INDEX) {
            int ids[228];
            int n = fld_index_ids(ids);
            fd.offset += dir * 6;
            if (fd.offset < 0) {
                fd.offset = LV_MAX(0, (n - 1) / 6 * 6);
            }
        } else if (fd.page == F_CROP) {
            fd.choice = fld_choose(fd.choice, dir);
        } else {
            fd.frame = (fd.frame + fd.film->n + dir) % fd.film->n;
        }
        break;
    }
    case A_PREV_WATER:
    case A_LOCATION:
        fd.place = (fd.place + (id==A_LOCATION?1:PX_WATERS-1)) % PX_WATERS;
        break;
    case A_BAIT:
        fd.bait = (fd.bait + 1) % 4;
        break;
    case A_FLICKS:
        creel.touch_only=!creel.touch_only;
        fishing_save();
        break;
    case A_CHALLENGE:
        if (!modern(fd.item) || fd.item.id==PX_BOOT) return;
        fd.target=fd.item;
        fd.place=fd.item.place;
        fd.state=0;
        fd.received=false;
        fd.depth=0;
        fd.page=F_LAKE;
        break;
    case A_CAST:
        fishing_cast();
        return;
    case A_STRIKE:
        fishing_strike();
        return;
    case A_REEL:
    case A_EASE:
        if (fd.state==3) fishing_move(id==A_REEL ? PX_REEL_PULL : PX_REEL_EASE);
        return;
    case A_NICK:
        fd.item.nickname = (fd.item.nickname + 1) % 12;
        break;
    case A_RELEASE:
        fld_release();
        break;
    case A_RECORD:
        fld_push(F_RECORD);
        return;
    case A_BOARD:
        fd.board = fd.source < 0 ? 0 : fd.source;
        fld_push(F_BOARD);
        return;
    case A_SORT:
        fd.sort = (fd.sort + 1) % 4;
        break;
    case A_WEEK:
        fd.week = !fd.week;
        break;
    case A_ROOM:
        fd.board++;
        break;
    case A_GUIDE_FILTER:
        fd.favourites=!fd.favourites;
        fd.guide_at=0;
        break;
    case A_OPENBOOK:
        fd.guide_at=0;
        fd.favourites=false;
        fld_push(fd.app==0 ? F_FISH_GUIDE : F_BOOK);
        return;
    case A_TIME:
        fj.phase = (fj.phase + 1) % 4;
        fld_save();
        break;
    case A_SEASON:
        fj.season = (fj.season + 1) % 4;
        fld_save();
        break;
    case A_PLANT:
        fd.choice = fld_choose(fj.plot[fd.plot], 1);
        fld_push(F_CROP);
        return;
    case A_CHOICE:
        fj.plot[fd.plot] = fd.choice;
        fj.growth[fd.plot] = 0;
        fld_note("Planted. Water to grow.");
        fld_save();
        fld_pop();
        return;
    case A_CARE:
        if (fj.growth[fd.plot] < 3) {
            fld_grow(fd.plot);
            fld_note("Watered!");
            fld_save();
        } else {
            fd.item = (px_find_t){FIELD_GIFT, fj.plot[fd.plot], 0, 0, fld_random(), fld_day(), 0};
            fd.fresh = false;
            fld_push(F_DETAIL);
            return;
        }
        break;
    case A_SCOUT:
        fld_scout();
        return;
    case A_FAV:
        if (modern(fd.item)) {
            creel.favourite[fd.item.id-PX_CATCH_BASE]^=1;
            fishing_save();
            break;
        }
        fj.fav[fd.item.id / 8] ^= 1u << (fd.item.id % 8);
        fld_save();
        break;
    case A_FAVLIST:
    case A_RECENT:
        fd.offset = 0;
        fd.filter = id == A_FAVLIST ? 1 : 2;
        fld_push(F_INDEX);
        return;
    case A_ACCEPT:
        if (fd.item.kind == FIELD_GIFT && fld_plantable(fd.item.id)) {
            fld_collect(fd.item.id, true);
            fld_note("Ready to plant");
            fld_save();
        }
        break;
    case A_SHARE:
        fld_stop();
        fd.committing = false;
        if (fd.app == 3) {
            uint8_t *tmp = malloc(FIELD_MAX);
            bool fits = tmp && px_film_encode(fd.film, tmp, FIELD_MAX);
            free(tmp);
            if (!fits) {
                fld_note("Too detailed. Simplify frames.");
                fd.page = F_EDIT;
                fd.depth = 0;
                break;
            }
        }
        fld_push(F_CHAT);
        return;
    case A_CANCEL:
        if (fd.depth > 1) {
            fd.depth--;
        }
        fld_pop();
        return;
    case A_SEND:
        fld_send();
        if (fd.committing) {
            return;
        }
        break;
    default:
        fld_edit_action(id);
        break;
    }
    fld_refresh();
}
static bool fishing_header(void)
{
    return fd.app==0 && (fd.page==F_LAKE || fd.page==F_FISH_GUIDE || fd.page==F_CATCH ||
                         fd.page==F_RECEIVE || fd.page==F_DETAIL || fd.page==F_BOARD || fd.page==F_RECORD);
}
static void fld_render(void)
{
    bool play = fd.playing;
    fld_stop();
    fd.pending = false;
    ui.pad_img = ui.pad_text = ui.field_label = ui.tune_strip = ui.ink_left = NULL;
    lv_obj_clean(ui.body);
    fd.playing = play && fd.page == F_WATCH;
    if (fd.app==4) { bp_render(); return; }
    const char *title = fd.page == F_BOOK || fd.page == F_INDEX || fd.page==F_FISH_GUIDE ? "Field Guide"
                        : fd.page == F_BOARD                    ? "Chat scores"
                        : fd.page == F_RECORD                   ? "Records"
                                                                : fld_titles[fd.app];
    if(fd.app==0 && fd.page==F_LAKE)title="Fishing";
    if(fd.app==0 && fd.page==F_CATCH)title="Your catch";
    topbar(T(title), -1, fld_back, NULL);
    if (fd.page == F_CHAT) {
        fld_chats();
        return;
    }
    fd.panel = plain(ui.body);
    if (fd.page==F_FISH_GUIDE || fd.page==F_LAKE) {
        lv_obj_set_size(fd.panel,ui.W,lv_obj_get_height(ui.body));
        lv_obj_update_layout(fd.panel);
    } else lv_obj_set_size(fd.panel, U(240), U(fishing_header()?356:382));
    lv_obj_center(fd.panel);
    lv_obj_add_event_cb(fd.panel, fld_deleted, LV_EVENT_DELETE, NULL);
    switch (fd.page) {
    case F_LAKE:
        fld_lake();
        break;
    case F_FISH_GUIDE:
        fishing_guide();
        break;
    case F_RECORD:
        fld_records();
        break;
    case F_BOARD:
        fld_board();
        break;
    case F_GARDEN:
        fld_garden();
        break;
    case F_BOOK:
        fld_book();
        break;
    case F_CROP:
        fld_plant();
        break;
    case F_INDEX:
        fld_index();
        break;
    case F_CATCH:
    case F_RECEIVE:
    case F_DETAIL:
        fld_detail();
        break;
    case F_SEND:
        fld_confirm();
        break;
    case F_EDIT:
        fld_editor();
        break;
    case F_STAMP:
        fld_stamp_page();
        break;
    case F_WATCH:
        fld_watch_page();
        break;
    case F_TOOLS:
        fld_tools();
        break;
    case F_NEW:
        fld_text(120, 90, "Start a blank flipbook?");
        fld_text(120, 125, "Replaces the current draft");
        fld_pair(190, A_RESIZE, "32 x 32", A_YES, "64 x 64");
        fld_button(A_BACK, "Cancel", 6, 307, 228, 34, false);
        break;
    case F_REPLACE:
        fld_text(120, 84,
                 fd.after == A_SAVE   ? "Save this flipbook?"
                 : fd.after == A_LOAD ? "Load saved flipbook?"
                                      : "Remix this flipbook?");
        fld_text(120, 120, fd.after == A_SAVE ? "Replaces the saved copy" : "Replaces the current draft");
        fld_pair(237, A_BACK, "Cancel", A_REPLACE, "Continue");
        break;
    }
}
static void fld_open(int app, int room)
{
    fld_stop();
    fld_init();
    if (app==0) fishing_load();
    else fld_today();
    fd.target=(px_find_t){0};
    flick.ready=false;
    if (fd.place>=PX_WATERS) fd.place=0;
    fd.source = room;
    fd.app = app;
    fd.page = app;
    fd.depth = fd.state = fd.frame = fd.tick = 0;
    fd.pending = fd.received = fd.committing = false;
    fd.note[0] = 0;
    if (ui.room != -1 && on_open) {
        on_open(-1);
    }
    ui.room = -1;
    ui.join = false;
    ui.play = PLAY_FIELD;
    drop_overlay();
}
void px_ui_show_field(int app)
{
    if (ui.prof->role != PX_ROLE_HANDHELD || app < 0 || app > 4) {
        return;
    }
    if (app == 3 && !fd.film) {
        fd.film = calloc(1, sizeof *fd.film);
        if (!fd.film) {
            return;
        }
        fld_reset(32, true);
        fld_reel(2, false);                     /* the draft this birb was working on before it last slept */
    }
    fld_open(app, -1);
    if (app==4) bp_open();
    fld_refresh();
}
static void fld_enter(lv_event_t *e)
{
    px_ui_show_field((int)(intptr_t)lv_event_get_user_data(e));
}
static void fld_read(lv_event_t *e)
{
    px_card_t *c = lv_event_get_user_data(e);
    px_find_t item;
    if (!c || !c->field_len) {
        return;
    }
    if (c->field[0] == FIELD_FLIP) {
        if (!fd.incoming) {
            fd.incoming = malloc(sizeof *fd.incoming);
        }
        if (!fd.incoming || !px_film_decode(c->field, c->field_len, fd.incoming)) {
            return;
        }
        fd.in_score = c->song;
        fld_open(3, ui.room);
        fd.page = F_WATCH;
        fd.playing = true;
        fd.direction = 1;
    } else {
        if (!px_find_decode(c->field, c->field_len, &item)) {
            return;
        }
        fld_open(item.kind == FIELD_FISH ? 0 : 1, ui.room);
        fd.item = item;
        fd.page = F_RECEIVE;
    }
    fd.received = true;
    fld_refresh();
}
static void fld_mini_draw(lv_event_t *e)
{
    lv_area_t a;
    lv_obj_get_coords(lv_event_get_target_obj(e), &a);
    const px_fish_t *fish = lv_event_get_user_data(e);
    fld_fish_draw(lv_event_get_layer(e), a.x1, a.y1, lv_area_get_width(&a) / 64, *fish, 0);
}
static void fld_mini_free(lv_event_t *e)
{
    free(lv_event_get_user_data(e));
}
static lv_obj_t *fld_mini(lv_obj_t *parent, px_find_t item, int scale)
{
    lv_obj_t *o = plain(parent);
    lv_obj_set_size(o, 64 * scale, 40 * scale);
    px_fish_t *f = malloc(sizeof *f);
    if (f) {
        *f = px_fish(item.id, item.seed);
        lv_obj_add_event_cb(o, fld_mini_draw, LV_EVENT_DRAW_MAIN, f);
        lv_obj_add_event_cb(o, fld_mini_free, LV_EVENT_DELETE, f);
    }
    return o;
}
static void fld_message(lv_obj_t *bub, px_card_t *c, bool viewing)
{
    px_find_t a;
    bool film = c->field[0] == FIELD_FLIP, fish = c->field[0] == FIELD_FISH;
    if (!film && !px_find_decode(c->field, c->field_len, &a)) {
        return;
    }
    if (viewing) {
        if (!px_pack_ok()) return;
        if (fish) fld_mini(bub, a, px_s + 1);
        else art(bub, film ? PIXEON_FIELD_PLAYER + 3 : PIXEON_FIELD_LIFE + a.id - 64, 0, px_s);
    } else {
        lv_obj_t *o = button(bub, -1,
                             T(film ? "Watch" : fish ? "Catch" : "Discover"),
                             U(152), U(46), BTN_OUTLINE, fld_read, c);
        fld_fit(T(film ? "Watch" : fish ? "Catch" : "Discover"), U(140) - 64);
        if (px_pack_ok()) {
            lv_obj_t *img =
                fish ? fld_mini(o, a, px_s)
                     : art(o, film ? PIXEON_FIELD_PLAYER + 3 : PIXEON_FIELD_LIFE + a.id - 64, 0, px_s);
            lv_obj_move_to_index(img, 0);
        }
    }
}
#ifdef PX_PACK_FILE
/* Simulator only: draw every screen of the field apps in each of its states, in the language in use, so
 * that the tests see every phrase where it is drawn. Leaves the journal full; call it last. */
void px_ui_field_tour(void)
{
    px_ui_show_field(3);
    ui.play = PLAY_FIELD;
    fld_stop();
    for (size_t i = 0; i < sizeof fld_words / sizeof fld_words[0]; i++) {     /* nothing is wider than the screen */
        if (!strchr(fld_words[i][0], '%')) {
            fld_fit(T(fld_words[i][0]), U(236));
        }
        const char *text = T(fld_words[i][0]);            /* and every character has a glyph in the font */
        uint32_t at = 0, cp;
        lv_font_glyph_dsc_t g;
        while ((cp = lv_text_encoded_next(text, &at)) != 0) {
            if (cp >= 32 && !lv_font_get_glyph_dsc(px_font(), &g, cp, 0)) {
                fld_tight++;
                fprintf(stderr, "no glyph for U+%04X in: %s\n", (unsigned)cp, text);
            }
        }
    }
    memset(fj.seen, 255, sizeof fj.seen);
    memset(fj.fav, 255, sizeof fj.fav);
    fj.total = 65535;
    fj.longest = fj.streak = 65535;
    for (int i = 0; i < 64; i++) {
        fj.seed[i] = 0x9E3779B9u * (i + 1) | 1;
        fj.nick[i] = 11;
        fj.place[i] = i % 6;
        fj.run[i] = 65535;
    }
    fj.latest = fj.tiny = fj.rare = fld_best(63);
#define SEE(p) do { fd.page = (p); fd.note[0] = 0; fld_render(); fld_stop(); } while (0)
    fd.app = 0;
    for (fd.place = 0; fd.place < PX_WATERS; fd.place++) {
        for (fd.bait = 0; fd.bait < 4; fd.bait++) {
            for (fd.state = 0; fd.state < 4; fd.state++) {
                SEE(F_LAKE);
            }
        }
    }
    fd.state = fd.place = 0;
    for (int i = 0; i <= PX_SPECIES; i++) {
        int id = PX_CATCH_BASE + i;
        fd.item = (px_find_t){FIELD_FISH, id, id == PX_BOOT ? 0 : px_catch_water(id), 11, 991u, 20000, 7};
        creel.best[i] = fd.item;
        creel.favourite[i] = 1;
        SEE(F_RECEIVE);
        SEE(F_DETAIL);
        SEE(F_CATCH);
    }
    fd.favourites = false;
    for (fd.guide_at = 0; fd.guide_at <= PX_SPECIES; fd.guide_at += 6) {
        SEE(F_FISH_GUIDE);
    }
    SEE(F_RECORD);
    for (fd.sort = 0; fd.sort < 4; fd.sort++) {
        fd.week = fd.sort & 1;
        SEE(F_BOARD);
    }
    fd.app = 1;
    for (int k = 0; k < 16; k++) {
        fj.phase = k % 4;
        fj.season = k / 4;
        fd.plot = k % 3;
        fj.growth[fd.plot] = k % 4;
        SEE(F_GARDEN);
    }
    for (int id = 64; id < 228; id++) {
        if (fld_plantable(id)) {
            fd.choice = id;
            SEE(F_CROP);
        }
    }
    fd.app = 2;
    SEE(F_BOOK);
    for (fd.filter = 0; fd.filter < 3; fd.filter++) {
        for (fd.cat = 0; fd.cat < (fd.filter ? 1 : 8); fd.cat++) {
            for (int at = 0; at < 228; at += 6) {       /* the page itself goes back to the top past the end */
                fd.offset = at;
                SEE(F_INDEX);
            }
        }
    }
    memset(fj.seen, 0, sizeof fj.seen);                  /* and the clues for what is not found yet */
    fd.filter = 0;
    for (fd.cat = 0; fd.cat < 8; fd.cat++) {
        fd.offset = 0;
        SEE(F_INDEX);
    }
    for (int pass = 0; pass < 2; pass++) {
        for (int id = 0; id < 228; id++) {
            fd.item = id < 64 ? fld_best(id) : (px_find_t){FIELD_GIFT, id, 0, 0, 7, 20000, 0};
            fd.fresh = fd.record = id & 1;
            fd.released = id & 2;
            fd.app = id < 64 ? 0 : 1;
            SEE(F_DETAIL);
            SEE(F_RECEIVE);
            if (id < 64) {
                SEE(F_CATCH);
            }
            fj.gift[id / 8] ^= 1u << (id % 8);
        }
        memset(fj.seen, 255, sizeof fj.seen);
    }
    fd.released = true;
    fd.kind = PX_ROOM_DIRECT;
    snprintf(fd.recipient, sizeof fd.recipient, "turtle-01");
    for (fd.kind = 0; fd.kind < 3; fd.kind++) {
        SEE(F_SEND);
    }
    fd.app = 3;
    fd.kind = PX_ROOM_DIRECT;
    SEE(F_SEND);
    for (int k = 0; k < 8; k++) {
        fd.zoom = k & 1;
        fd.onion = k & 2;
        fd.brush = 1 + (k & 1);
        fd.film->bounce = k >> 2;
        fd.sound = (int[]){0, 1, 4, 2}[k % 4];
        fd.score.bpm = k & 1 ? 100 : 0;
        SEE(F_EDIT);
        SEE(F_TOOLS);
        SEE(F_WATCH);
    }
    fd.zoom = 0;
    SEE(F_STAMP);
    SEE(F_NEW);
    for (int k = 0; k < 3; k++) {
        fd.after = (int[]){A_SAVE, A_LOAD, A_REMIX}[k];
        SEE(F_REPLACE);
    }
    SEE(F_CHAT);
#undef SEE
    fd.page = F_EDIT;
    fd.depth = 0;
    fld_render();
}
#endif
