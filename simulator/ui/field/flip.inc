// Copyright (c) 2026 Kayden D'Mello | SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
static const int fld_stickers[] = {PIXEON_WAVE_HELLO,
                                   PIXEON_LOVE,
                                   PIXEON_LOL,
                                   PIXEON_HMMM,
                                   PIXEON_HEART,
                                   PIXEON_STAR,
                                   PIXEON_SUN,
                                   PIXEON_MUSIC_NOTE,
                                   PIXEON_FIELD_PLAYER,
                                   PIXEON_FIELD_PLAYER + 1,
                                   PIXEON_FIELD_PLAYER + 2,
                                   PIXEON_FIELD_PLAYER + 3};
static px_film_t *fld_film(void)
{
    return fd.received ? fd.incoming : fd.film;
}
static void fld_reset(int side, bool starter)
{
    px_film_t *f = fd.film;
    memset(f, 0, sizeof *f);
    f->side = side;
    f->speed = 2;
    f->n = starter ? 8 : 1;
    fd.score = (px_song_t){0};
    fd.sound = 0;
    fd.frame = 0;
    fd.undo = false;
    fd.zoom = fd.pan = 0;
    if (starter) {
        for (int j = 0; j < 8; j++) {
            if (!px_art_stamp(PIXEON_WAVE_HELLO, j, f->frame[j], 32)) {
                for (int y = 8; y < 15; y++) {
                    for (int x = 0; x < 6; x++) {
                        px_dot(f->frame[j], y * 32 + 3 * j + x, 3);
                    }
                }
            }
        }
    }
}
static void fld_snapshot(void)
{
    memcpy(fd.undo_data, fd.film->frame[fd.frame], 1024);
    fd.undo_frame = fd.frame;
    fd.undo = true;
}
static void fld_insert(bool copy)
{
    px_film_t *f = fd.film;
    if (f->n == 16) {
        fld_note("16 frames full");
        return;
    }
    int i = ++fd.frame;
    memmove(f->frame + i + 1, f->frame + i, (f->n - i) * 1024);
    if (copy) {
        memcpy(f->frame[i], f->frame[i - 1], 1024);
    } else {
        memset(f->frame[i], 0, 1024);
    }
    f->n++;
    fd.undo = false;
}
static void fld_movie(lv_event_t *e)
{
    px_film_t *f = fld_film();
    if (!f) {
        return;
    }
    lv_area_t a;
    lv_obj_get_coords(lv_event_get_target_obj(e), &a);
    lv_layer_t *l = lv_event_get_layer(e);
    int s = f->side, index = fd.frame % f->n;
    bool edit = fd.page == F_EDIT;
    int side = edit && fd.zoom ? s / 2 : s, dx = side * (edit && fd.zoom ? (fd.pan % 2) : 0),
        dy = side * (edit && fd.zoom ? (fd.pan / 2) : 0);
    int mul = lv_area_get_width(&a) / side;
    lv_color_t tones[] = {PX_WHITE, PX_LIGHT, PX_DARK, PX_BLACK};
    for (int y = 0; y < side; y++) {
        int prev = -1, from = 0;
        for (int x = 0; x <= side; x++) {
            int c = -1;
            if (x < side) {
                int pos = (y + dy) * s + x + dx;
                c = px_ink(f->frame[index], pos);
                bool ghost = !c && edit && fd.onion && index && px_ink(f->frame[index - 1], pos);
                if (ghost) {
                    c = 1;
                }
                if (px_greys == 2 && c > 0 && c < 3) {
                    c = (((x + y * 3) & 3) < (c == 1 ? 1 : 3)) ? 3 : 0;
                }
            }
            if (prev != c) {
                if (prev >= 0) {
                    px_fill(l, a.x1 + from * mul, a.y1 + y * mul, a.x1 + x * mul - 1,
                            a.y1 + (y + 1) * mul - 1, tones[prev]);
                }
                from = x;
                prev = c;
            }
        }
    }
}
static void fld_pen(lv_event_t *e)
{
    if (!fd.film || fd.page != F_EDIT || fd.pending || !lv_indev_active()) {
        return;
    }
    lv_point_t pt;
    lv_indev_get_point(lv_indev_active(), &pt);
    lv_area_t a;
    lv_obj_get_coords(fd.stage, &a);
    int s = fd.film->side, side = fd.zoom ? s / 2 : s;
    int x = pt.x - a.x1, y = pt.y - a.y1;
    if (x < 0 || y < 0 || x >= U(192) || y >= U(192)) {
        return;
    }
    x = x * side / U(192) + (fd.zoom ? (fd.pan % 2) * side : 0);
    y = y * side / U(192) + (fd.zoom ? (fd.pan / 2) * side : 0);
    if (lv_event_get_code(e) == LV_EVENT_PRESSED) {
        fld_snapshot();
        fd.lastx = x;
        fd.lasty = y;
    } else if (x == fd.lastx && y == fd.lasty) {
        return;
    }
    int count = LV_MAX(abs(x - fd.lastx), abs(y - fd.lasty));
    if (!count) {
        count = 1;
    }
    for (int i = 0; i <= count; i++) {
        int u = fd.lastx + (x - fd.lastx) * i / count, v = fd.lasty + (y - fd.lasty) * i / count;
        for (int j = 0; j < fd.brush; j++) {
            for (int k = 0; k < fd.brush; k++) {
                if (u + j < s && v + k < s) {
                    px_dot(fd.film->frame[fd.frame], (v + k) * s + u + j, fd.ink);
                }
            }
        }
    }
    fd.lastx = x;
    fd.lasty = y;
    lv_obj_invalidate(fd.stage);
}
static void fld_canvas(int y, bool edit)
{
    lv_obj_t *o = fd.stage = plain(fd.panel);
    lv_obj_set_size(o, U(192), U(192));
    lv_obj_set_pos(o, U(24), U(y));
    lv_obj_set_style_outline_width(o, U(1), 0);
    lv_obj_set_style_outline_color(o, PX_BLACK, 0);
    lv_obj_add_event_cb(o, fld_movie, LV_EVENT_DRAW_MAIN, NULL);
    if (edit) {
        lv_obj_set_clickable(o, true);
        lv_obj_add_event_cb(o, fld_pen, LV_EVENT_PRESSED, NULL);
        lv_obj_add_event_cb(o, fld_pen, LV_EVENT_PRESSING, NULL);
    }
}
static void fld_editor(void)
{
    px_film_t *f = fd.film;
    const char *tones[] = {"Rub", "Light", "Grey", "Ink"};
    fld_button(A_PREV, "Prev", 5, 3, 52, 29, false);
    fld_button(A_NEXT, px_lang() ? "Next frame" : "Next", 183, 3, 52, 29, false);     /* a short word: the button is narrow */
    fld_text(120, 9, "Frame  %d / %d", fd.frame + 1, f->n);
    fld_canvas(40, true);
    for (int i = 0; i < 4; i++) {
        fld_button(A_INK + i, tones[i], 5 + i * 58, 240, 55, 29, fd.ink == i);
    }
    fld_button(A_UNDO, "Undo", 5, 274, 55, 29, false);
    fld_button(A_DUP, "Copy", 63, 274, 55, 29, false);
    fld_button(A_BLANK, "Add", 121, 274, 55, 29, false);
    fld_button(fd.zoom ? A_PAN : A_TOOLS, fd.zoom ? "Pan" : "Tools", 179, 274, 55, 29, false);
    if (fd.note[0]) {
        fld_text(120, 312, "%s", fd.note);
    } else {
        fld_text(120, 312, "%d px   /   %s   /   %s", f->side, T(fd.onion ? "Onion" : "Clean"),
                 T(fd.score.bpm ? "Music" : "Silent"));
    }
    fld_button(fd.zoom ? A_TOOLS : A_STAMP, fd.zoom ? "Tools" : "Stamp", 5, 339, 68, 36, false);
    fld_button(A_PLAY, "Play", 77, 339, 70, 36, false);
    fld_button(A_SHARE, "Send", 151, 339, 83, 36, true);
}
static void fld_tools(void)
{
    char buf[40];
    px_film_t *f = fd.film;
    fld_text(120, 6, "Frame tools");
    fld_button(A_MIRROR, "Mirror", 6, 31, 73, 33, false);
    fld_button(A_FLIPY, "Flip", 83, 31, 73, 33, false);
    fld_button(A_DELETE, "Delete", 160, 31, 73, 33, false);
    fld_button(A_CLEAR, "Clear", 6, 71, 73, 33, false);
    fld_button(A_BRUSH, fd.brush == 1 ? "Pen 1" : "Pen 2", 83, 71, 73, 33, false);
    fld_button(A_ZOOM, fd.zoom ? "Fit" : "Zoom", 160, 71, 73, 33, false);
    snprintf(buf, sizeof buf, "%d ms", f->speed * 100);
    fld_button(A_SPEED, buf, 6, 112, 111, 34, false);
    fld_button(A_BOUNCE, f->bounce ? "Ping pong" : "Loop", 121, 112, 112, 34, false);
    fld_button(A_ONION, fd.onion ? "Onion on" : "Onion off", 6, 153, 111, 34, false);
    snprintf(buf, sizeof buf,
             T(fd.sound == 4 ? "Music attached" : fd.sound ? "Studio %c" : "Add music"),
             'A' + fd.sound - 1);
    fld_button(A_SOUND, buf, 121, 153, 112, 34, false);
    fld_button(A_SAVE, "Save", 6, 205, 73, 34, false);
    fld_button(A_LOAD, "Load", 83, 205, 73, 34, false);
    fld_button(A_NEW, "New", 160, 205, 73, 34, false);
    fld_text(120, 253, "One saved flipbook on this birb");
    fld_text(120, 278, "%s", fd.note[0] ? fd.note : T("Music cycles saved Studio songs"));
    fld_button(A_BACK, "Done", 6, 334, 227, 37, true);
}
/* Slot 1 is the flipbook saved on purpose. Slot 2 is the working draft, kept when the birb locks, because a
 * nap restarts it and would otherwise lose the drawing. 0 for failure, -1 for a film too detailed to keep. */
static uint32_t fld_draft_sum;
static uint32_t fld_sum(const uint8_t *p, size_t n)
{
    uint32_t sum = 2166136261u;
    while (n--) {
        sum = (sum ^ *p++) * 16777619u;
    }
    return sum;
}
static int fld_reel(int slot, bool save)
{
    fld_reel_t *r = calloc(1, sizeof *r);
    int ok = 0;
    if (r && fld_io && save) {
        size_t len = px_film_encode(fd.film, r->data, FIELD_MAX), need = sizeof r->score + len;
        r->score = fd.score;
        uint32_t sum = fld_sum((const uint8_t *)r, need);
        if (!len) {
            ok = -1;
        } else if (slot == 2 && sum == fld_draft_sum) {
            ok = 1;                                         /* the draft has not changed since it was kept */
        } else if (fld_io(slot, r, need, true) == need) {
            ok = 1;
            if (slot == 2) {
                fld_draft_sum = sum;
            }
        }
    } else if (r && fld_io) {
        size_t n = fld_io(slot, r, sizeof *r, false);
        if (n > sizeof r->score && n <= sizeof *r && px_film_decode(r->data, n - sizeof r->score, NULL)) {
            px_film_decode(r->data, n - sizeof r->score, fd.film);
            fd.frame = 0;
            fd.undo = false;
            fd.zoom = 0;
            fd.score = px_song_valid(&r->score) ? r->score : (px_song_t){0};
            fd.sound = fd.score.bpm ? 4 : 0;
            if (slot == 2) {
                fld_draft_sum = fld_sum((const uint8_t *)r, n);
            }
            ok = 1;
        }
    }
    free(r);
    return ok;
}
static void fld_keep_draft(void)
{
    if (fd.film) {
        fld_reel(2, true);
    }
}
static void fld_library(bool save)
{
    if (!fld_io) {
        fld_note("Storage unavailable");
        return;
    }
    int ok = fld_reel(1, save);
    if (save) {
        fld_note(ok > 0 ? "Flipbook saved" : ok ? "Too detailed. Simplify frames." : "No space. Still in editor.");
    } else {
        fld_note(ok > 0 ? "Loaded" : "No saved flipbook");
    }
}
static void fld_watch_page(void)
{
    px_film_t *f = fld_film();
    px_song_t *song = fd.received ? &fd.in_score : &fd.score;
    fld_text(120, 12, "%d frames   /   %s", f->n, T(f->bounce ? "Ping pong" : "Loop"));
    fld_canvas(52, false);
    fld_text(120, 262, "%s",
             T(song->bpm ? (st_enabled() ? "Studio soundtrack" : "Sound muted") : "Silent flipbook"));
    fld_pair(300, A_BACK, fd.received ? "Chat" : "Edit", fd.playing ? A_STOP : A_PLAY,
             fd.playing ? "Stop" : "Play");
    if (fd.received) {
        fld_button(A_REMIX, "Remix", 7, 341, 226, 34, false);
    } else {
        fld_button(A_SHARE, "Send", 7, 341, 226, 34, true);
    }
    if (fd.playing) {
        if (song->bpm && st_enabled()) {
            on_studio(song, true);
        }
        fld_watch(LV_MAX(f->speed * 100, ui.prof->fast_partial ? 100 : 650));
    }
}
static void fld_stamp_page(void)
{
    fld_text(120, 12, "Stamp this frame");
    for (int i = 0; i < 12; i++) {
        lv_obj_t *b = fld_button(A_STICKER + i, NULL, 9 + i % 3 * 75, 44 + i / 3 * 68, 70, 62, false);
        int id = fld_stickers[i];
        art(b, id, fd.frame % LV_MAX(1, pixeon_emoji[id].frame_count), px_s);
    }
    fld_text(120, 329, "Pigeon poses follow the frame");
}
static void fld_edit_action(int id)
{
    px_film_t *f = fd.film;
    uint8_t *p = f ? f->frame[fd.frame] : NULL;
    if (id >= A_INK && id < A_INK + 4) {
        fd.ink = id - A_INK;
    }
    if (id >= A_STICKER && id < A_STICKER + 12) {
        fld_snapshot();
        int sticker = fld_stickers[id - A_STICKER];
        if (!px_art_stamp(sticker, fd.frame % LV_MAX(1, pixeon_emoji[sticker].frame_count), p, f->side)) {
            fld_note("Stamp unavailable");
        }
        fld_pop();
        return;
    }
    switch (id) {
    case A_ONION:
        fd.onion = !fd.onion;
        break;
    case A_ZOOM:
        fd.zoom = !fd.zoom;
        fd.pan = 0;
        fld_pop();
        return;
    case A_PAN:
        fd.pan = (fd.pan + 1) % 4;
        break;
    case A_BRUSH:
        fd.brush = 3 - fd.brush;
        break;
    case A_SAVE:
    case A_LOAD:
    case A_REMIX:
        fd.after = id;
        fld_push(F_REPLACE);
        return;
    case A_REPLACE:
        if (fd.after == A_REMIX) {
            if (!fd.film) {
                fd.film = calloc(1, sizeof *fd.film);
            }
            if (!fd.film) {
                fld_note("Out of memory");
                return;
            }
            memcpy(fd.film, fd.incoming, sizeof *fd.film);
            fd.frame = fd.depth = fd.zoom = 0;
            fd.score = fd.in_score;
            fd.sound = fd.score.bpm ? 4 : 0;
            fd.received = fd.undo = false;
            fd.page = F_EDIT;
        } else {
            fld_library(fd.after == A_SAVE);
            fld_pop();
            return;
        }
        break;
    case A_NEW:
        fld_push(F_NEW);
        return;
    case A_RESIZE:
    case A_YES:
        fld_reset(id == A_YES ? 64 : 32, false);
        fd.page = F_EDIT;
        fd.depth = 0;
        break;
    case A_SOUND: {
        int old = fd.sound;
        fd.score = (px_song_t){0};
        fd.sound = 0;
        for (int i = old; i < 3; i++) {
            px_song_t temp = {0};
            if (st_io && st_io(i, &temp, false) && px_song_valid(&temp)) {
                fd.sound = i + 1;
                fd.score = temp;
                break;
            }
        }
        if (!old && !fd.sound) {
            fld_note("Save a song in Studio first");
        }
        break;
    }
    case A_BOUNCE:
        f->bounce ^= 1;
        break;
    case A_SPEED:
        f->speed = f->speed >= 5 ? 1 : f->speed + 1;
        break;
    case A_DUP:
    case A_BLANK:
        fld_insert(id == A_DUP);
        break;
    case A_DELETE:
        if (f->n == 1) {
            fld_snapshot();
            memset(p, 0, 1024);
        } else {
            f->n--;
            if (fd.frame < f->n) {
                memmove(p, p + 1024, (f->n - fd.frame) * 1024);
            }
            if (fd.frame >= f->n) {
                fd.frame = f->n - 1;
            }
            fd.undo = false;
        }
        fld_pop();
        return;
    case A_UNDO:
        if (fd.undo) {
            fd.frame = fd.undo_frame;
            memcpy(f->frame[fd.frame], fd.undo_data, 1024);
            fd.undo = false;
        } else {
            fld_note("Draw to undo");
        }
        break;
    case A_CLEAR:
    case A_MIRROR:
    case A_FLIPY:
        fld_snapshot();
        memset(p, 0, 1024);
        if (id != A_CLEAR) {
            for (int y = 0; y < f->side; y++) {
                for (int x = 0; x < f->side; x++) {
                    px_dot(p, y * f->side + x,
                           px_ink(fd.undo_data, (id == A_MIRROR ? y : f->side - 1 - y) * f->side +
                                                    (id == A_MIRROR ? f->side - 1 - x : x)));
                }
            }
        }
        fld_pop();
        return;
    case A_STAMP:
        if (px_pack_ok()) {
            fld_push(F_STAMP);
        } else {
            fld_note("Art pack unavailable");
        }
        break;
    case A_TOOLS:
        fld_push(F_TOOLS);
        return;
    case A_PLAY:
        if (fd.page != F_WATCH) {
            fld_push(F_WATCH);
        }
        fd.playing = true;
        fd.frame = 0;
        fd.direction = 1;
        break;
    case A_STOP:
        fld_stop();
        break;
    }
}
