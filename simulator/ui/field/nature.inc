// Copyright (c) 2026 Kayden D'Mello | SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
static px_find_t fld_best(int id)
{
    return (px_find_t){FIELD_FISH, id, fj.place[id], fj.nick[id], fj.seed[id], fj.record_day[id], fj.run[id]};
}
static const char *const fld_ranks[] = {"Longest", "Smallest", "Rarest", "Streak"};
static void fld_stat(px_find_t a, int metric, char *buf, size_t n)
{
    px_fish_t f = px_fish(a.id, a.seed);
    if (metric == 3) {
        snprintf(buf, n, T(a.streak == 1 ? "%d release" : "%d releases"), a.streak);
    } else if (metric == 2) {
        snprintf(buf, n, T(f.stars == 1 ? "%d star" : "%d stars"), f.stars);
    } else {
        snprintf(buf, n, T("%d.%d cm"), f.size / 10, f.size % 10);
    }
}
static px_find_t fishing_record(int j)
{
    if (j==1) return creel.tiny;
    if (j==2) return creel.rare;
    if (j==3) return creel.latest;
    px_find_t a={0};
    for (int i=0;i<PX_SPECIES;i++)
        if (fld_score(creel.best[i],0)>fld_score(a,0)) a=creel.best[i];
    return a;
}
static void fld_records(void)
{
    fld_img(PIXEON_FIELD_PLAYER, 0, 80, 4, 2);
    fld_text(120, 91, "%d released   /   %d species", creel.total, fishing_seen());
    fld_text(120, 115, "Longest streak   %d", creel.longest);
    if (!creel.total) fld_text(120, 204, "Release a fish to start a record");
    for (int j=0;j<4;j++) {
        px_find_t a=fishing_record(j);
        if (!a.seed) continue;
        char val[32],buf[80];
        fld_stat(a, j==3 ? 0 : j, val, sizeof val);
        snprintf(buf,sizeof buf,"%s     %s",T(j==3 ? "Last catch" : fld_ranks[j]),val);
        fld_button(A_BEST+j,buf,10,136+j*43,220,38,false);
    }
    fish_key(fld_button(A_BOARD, "Chat scores", 7, 307, 226, 42, true));
}
static void fld_board(void)
{
    px_model_t *m = px_model();
    if (!m->room_count) {
        fld_text(120, 155, "No chats yet");
        return;
    }
    fd.board %= m->room_count;
    px_room_t *r = m->rooms + fd.board;
    fld_text(120, 9, "Shared catches");
    lv_obj_set_pos(button(fd.panel, -1, r->name, U(228), U(36), BTN_OUTLINE, fld_act, (void *)(intptr_t)A_ROOM), U(6),
                   U(35));                                              /* a chat's name is never translated */
    fld_button(A_SORT, fld_ranks[fd.sort], 6, 79, 111, 35, false);
    fld_button(A_WEEK, fd.week ? "This week" : "Recent", 122, 79, 111, 35, false);
    struct rank {
        uint16_t face;
        const char *name;
        px_find_t a;
    } top[PX_MSGS_MAX];
    int count = 0;
    for (int j = r->msg_count - 1; j >= 0; j--) {
        px_msg_t *msg = r->msgs + j;
        px_find_t a;
        if (!msg->card || msg->covered || msg->status == PX_MSG_FAILED ||
            !px_find_decode(msg->card->field, msg->card->field_len, &a) || a.kind != FIELD_FISH || a.id==PX_BOOT) {
            continue;
        }
        if (fd.week && (!fld_day() || !a.day || (a.day + 3) / 7 != (fld_day() + 3) / 7)) {
            continue;
        }
        int n = 0;
        while (n < count && (top[n].face != msg->face || strcmp(top[n].name, msg->name))) {
            n++;
        }
        if (n < count && fld_score(a, fd.sort) <= fld_score(top[n].a, fd.sort)) {
            continue;
        }
        if (n == count) {
            count++;
        }
        top[n] = (struct rank){msg->face, msg->name, a};
    }
    for (int i = 0; i < LV_MIN(count, 6); i++) {
        for (int j = i + 1; j < count; j++) {
            if (fld_score(top[j].a, fd.sort) > fld_score(top[i].a, fd.sort)) {
                struct rank t = top[j];
                top[j] = top[i];
                top[i] = t;
            }
        }
        char val[30];
        fld_stat(top[i].a, fd.sort, val, sizeof val);
        fld_text(120, 138 + i * 29, "%d.   %s     %s", i + 1, top[i].name, val);
    }
    if (!count) {
        fld_text(120, 203, fd.week && !fld_day() ? "Clock unavailable" : "No catches shared here yet");
    }
    fld_text(120, 310, "Best per birb in chat history");
    fld_text(120, 333, "Tap chat or category to cycle");
}
static void fld_garden(void)
{
    const char *phases[] = {"Morning", "Showers", "Golden hour", "Night"};
    const char *seasons[] = {"Summer", "Autumn", "Winter", "Spring"};
    fld_button(A_TIME, phases[fld_phase()], 7, 3, 110, 30, false);
    fld_button(A_SEASON, seasons[fld_season()], 121, 3, 112, 30, false);
    fld_panorama(40);
    for (int j = 0; j < 3; j++) {
        char buf[16];
        snprintf(buf, sizeof buf, T("Bed %d"), j + 1);
        fld_button(A_PLOT + j, buf, 7 + j * 76, 178, 73, 30, j == fd.plot);
    }
    int i = fd.plot, id = fj.plot[i];
    const char *stage[] = {"Seed", "Sprout", "Budding", "Grown"};
    fld_text(120, 219, "%s   /   %s", fld_name(id), T(stage[fj.growth[i]]));
    fld_text(120, 242, "%s", fd.note[0] ? fd.note : T("Search for bugs and mushrooms"));
    fld_pair(270, A_PLANT, "Plant", A_CARE, fj.growth[i] < 3 ? "Water" : "Inspect");
    fld_pair(310, A_OPENBOOK, "Field Guide", A_SCOUT, "Explore");
    fld_text(120, 354, "%d of 164 discoveries", fld_count(64, 228));
}
static bool fld_plantable(int n)
{
    return (n >= 64 && n < 132) || (n >= 200 && n < 216);
}
static int fld_choose(int from, int delta)
{
    for (int j = 0; j < 164; j++) {
        from = 64 + ((from - 64 + 164 + delta) % 164);
        if (fld_plantable(from) && fld_has(fj.seen, from)) {
            return from;
        }
    }
    return 64;
}
static void fld_scout(void)
{
    unsigned r = fld_random();
    int rolls[] = {1, 2, 3, 4, 5, 6, 7, 2, 3, 4, 5, 1};
    int c = rolls[r % 12], phase = fld_phase(), season = fld_season();
    if ((r >> 8) % 3 == 0) {
        c = (int[]){3, 2, 4, 7}[phase];
    } else if ((r >> 9) % 4 == 0) {
        c = (int[]){4, 2, 6, 1}[season];
    } else if (r % 5 == 0) {
        c = (int[]){3, 4, 5, 3, 4, 7, 3, 2}[fld_cat(fj.plot[fd.plot])];
    }
    int id = fld_start[c] + (r >> 12) % (fld_start[c + 1] - fld_start[c]);
    if (c == 4 && phase == 3) {
        id = 166 + (r >> 16) % 10;
    }
    /* Cross-pollination biases a find towards a new flower. */
    if ((r % 7) == 0 && fj.plot[0] != fj.plot[1] && fj.growth[0] == 3 && fj.growth[1] == 3) {
        id = 64 + (fj.plot[0] + fj.plot[1] + (r >> 10)) % 36;
    }
    fd.item = (px_find_t){FIELD_GIFT, id, 0, 0, r, fld_day(), 0};
    fld_collect(id, false);
    fld_save();
    fld_push(F_DETAIL);
}
static void fld_book(void)
{
    fld_img(PIXEON_FIELD_PLAYER + 2, 0, 12, 4, 1);
    fld_text(141, 6, "Natural history");
    fld_text(141, 27, "%d / 228 collected", fld_count(0, 228));
    for (int i = 0; i < 8; i++) {
        int a = fld_start[i], b = fld_start[i + 1];
        char buf[60];
        snprintf(buf, sizeof buf, "%s    %d / %d", T(fld_category[i]), fld_count(a, b), b - a);
        lv_obj_t *o = fld_button(A_CAT + i, buf, 7, 54 + i * 34, 226, 31, false);
        /* The natural history thumbnail has a fixed pixel size, even on
         * the compact panel. Keep the label when it cannot fit beside it. */
        int pic=i ? PIXEON_FIELD_LIFE + a - 64 : PIXEON_FIELD_PLAYER;
        if (px_pack_ok()) {
            int iw,ih;
            px_art_size(pic,0,&iw,&ih);
            if(ih>U(29) || text_w(buf)+iw>U(214)) continue;
            lv_obj_t *img = art(o,pic,0,1);
            lv_obj_move_to_index(img, 0);
        }
    }
    fld_pair(336, A_FAVLIST, "Favourites", A_RECENT, "Recent");
}
static int fld_index_ids(int *ids)
{
    int n = 0;
    if (fd.filter == 2) {
        for (int i = 0; i < 6; i++) {
            if (fj.recent[i] < 228) {
                ids[n++] = fj.recent[i];
            }
        }
    } else {
        for (int i = 0; i < 228; i++) {
            if (fd.filter ? fld_has(fj.fav, i) : fld_cat(i) == fd.cat) {
                ids[n++] = i;
            }
        }
    }
    return n;
}
static lv_obj_t *fld_mini(lv_obj_t *parent, px_find_t item, int scale);
static void fld_index(void)
{
    int ids[228], n = fld_index_ids(ids);
    if (fd.offset >= n) {
        fd.offset = 0;
    }
    fld_text(120, 11, "%s   /   %d",
             T(fd.filter == 1 ? "Favourites" : fd.filter == 2 ? "Recent" : fld_category[fd.cat]),
             n);
    if (!n) {
        fld_text(120, 144, "Mark a discovery as a favourite");
    }
    for (int j = 0; j < 6 && fd.offset + j < n; j++) {
        int i = ids[fd.offset + j];
        bool found = fld_has(fj.seen, i);
        char buf[48];
        if (found) {
            snprintf(buf, sizeof buf, "%s%s", fld_has(fj.fav, i) ? "* " : "", fld_name(i));
        } else {
            snprintf(buf, sizeof buf, "%03d    ?   %s", i + 1,
                     T(i < 64 ? fld_waters[LV_MIN(5, i / 10)] : fld_clues[fld_cat(i)]));
        }
        lv_obj_t *o = fld_button(A_SPEC + i, buf, 6, 42 + 48 * j, 228, 44, false);
        if (found && px_pack_ok() && text_w(buf)+64<=U(216)) {
            lv_obj_t *img =
                i < 64 ? fld_mini(o, fld_best(i), 1) : art(o, PIXEON_FIELD_LIFE + i - 64, 0, px_s);
            lv_obj_move_to_index(img, 0);
        }
    }
    if (n > 6) {
        fld_pair(337, A_PREV, "Previous", A_NEXT, "Next");
    } else {
        fld_button(A_BACK, "Back", 6, 337, 228, 35, false);
    }
}
static void fld_detail(void)
{
    px_find_t a = fd.item;
    int i = a.id;
    bool fish = a.kind == FIELD_FISH, catching = fd.page == F_CATCH, received = fd.page == F_RECEIVE;
    bool own = modern(a) ? creel.best[i-PX_CATCH_BASE].seed!=0 : fld_has(fj.seen, i);
    if(modern(a) && catching && !fd.released && i!=PX_BOOT){
        px_fish_t f=px_fish(i,a.seed);
        fld_panorama(7);
        lv_obj_t *name=st_text(fd.panel,item_name(a),120,142);
        title_style(name,U(224),true);
        lv_obj_set_style_text_align(name,LV_TEXT_ALIGN_CENTER,0);
        fld_text(120,172,"%s%s%s",T(fishing_spots[a.place]),a.nickname?" / ":"",fld_pet[a.nickname]);
        lv_obj_t *rule=plain(fd.panel);
        lv_obj_set_size(rule,U(240),px_s);
        lv_obj_set_y(rule,U(197));
        lv_obj_add_event_cb(rule,dots,LV_EVENT_DRAW_MAIN,(void *)(intptr_t)U(12));
        lv_obj_set_pos(label(fd.panel,T("Length")),U(12),U(214));
        char length[32];
        snprintf(length,sizeof length,"%d.%d cm",f.size/10,f.size%10);
        lv_obj_t *measure=label(fd.panel,length);
        lv_obj_set_style_text_font(measure,px_heading(true),0);
        lv_obj_align(measure,LV_ALIGN_TOP_RIGHT,-U(12),U(209));
        const char *result=fd.target.seed?(fld_score(a,0)>fld_score(fd.target,0)?"You beat the catch!":"Try for a longer one"):
                            fd.fresh?"New species!":fd.record?"Personal best!":"What a catch!";
        fld_text(120,241,"%s",fd.note[0]?fd.note:T(result));
        fld_text(120,271,"Release to log and share");
        fish_key(fld_button(A_NICK,"Nickname",8,298,96,48,false));
        fish_key(fld_button(A_RELEASE,"Release",110,298,122,48,true));
        return;
    }
    fld_text(120, 6, "%s", item_name(a));
    if (modern(a) && fd.page==F_DETAIL && px_pack_ok()) {
        px_fish_t f=px_fish(i,a.seed);
        int pic=(f.feature?PIXEON_RARE_CATCH:PIXEON_CATCH)+i-PX_CATCH_BASE;
        lv_obj_t *sprite=art(fd.panel,pic,f.feature?f.feature-1:f.variant*4,px_s);
        lv_obj_align(sprite,LV_ALIGN_TOP_MID,0,U(71));
    } else fld_panorama(28);
    if (fish) {
        px_fish_t f = px_fish(i, a.seed);
        char stars[24];
        snprintf(stars, sizeof stars, T(f.stars == 1 ? "%d star" : "%d stars"), f.stars);
        if (modern(a) && f.feature) snprintf(stars,sizeof stars,"%s",T(f.feature==1?"Albino":"Melanistic"));
        if (modern(a) && f.grams >= 10000) {
            fld_text(120,163,"%d.%d cm   %lu.%lu kg   %s",f.size/10,f.size%10,
                     (unsigned long)f.grams/1000,(unsigned long)f.grams/100%10,stars);
        } else {
            fld_text(120, 163, "%d.%d cm    %lu g    %s", f.size / 10, f.size % 10, (unsigned long)f.grams, stars);
        }
        fld_text(120, 186, "%s%s%s", T(modern(a) ? fishing_spots[a.place] : fld_waters[a.place]), a.nickname ? "   /   " : "", fld_pet[a.nickname]);
    } else {
        fld_text(120, 167, "%s   /   No. %03d", T(fld_category[fld_cat(i)]), i + 1);
        fld_text(120, 190, "%s", T(fld_lore[fld_cat(i)]));
    }
    if (modern(a) && i==PX_BOOT) {
        fld_text(120,215,"One size fits none.");
    } else if (catching && fd.target.seed) {
        fld_text(120,215,fld_score(a,0)>fld_score(fd.target,0) ? "You beat the catch!" : "Try for a longer one");
    } else if (catching) {
        fld_text(120, 215, "%s",
                 T(fd.released ? "Back in the water"
                   : fd.fresh  ? "New species!"
                   : fd.record ? "Personal best!"
                               : "What a catch!"));
    } else if (received) {
        fld_text(120, 215, "%s",
                 T(fish               ? "Catch and release"
                   : fld_plantable(i) ? "A gift for your garden"
                                      : "Discovery card"));
    } else if (own && (modern(a) ? a.day : fj.date[i])) {
        time_t stamp = (time_t)(modern(a) ? a.day : fj.date[i]) * 86400;
        struct tm *d = gmtime(&stamp);
        if (d) {
            fld_text(120, 215, "%s  %04d-%02d-%02d", T(!modern(a) && fld_has(fj.gift, i) ? "Gifted" : "Found"),
                     1900 + d->tm_year, d->tm_mon + 1, d->tm_mday);
        }
    } else {
        fld_text(120, 215, "%s", T(fish ? fld_lore[0] : "In your field guide"));
    }
    fld_text(120, 239, "%s", fd.note[0] ? fd.note : (!fish && fd.fresh && !received ? T("New discovery!") : ""));
    if (catching && !fd.released) {
        fld_pair(276, A_NICK, "Nickname", A_RELEASE, modern(a) && i==PX_BOOT?"Log boot":"Release");
        fld_text(120, 336, modern(a) && i==PX_BOOT?"Log to share":"Release to log and share");
    } else if (received) {
        if (!fish && fld_plantable(i) && !own) {
            fld_button(A_ACCEPT, "Keep for planting", 7, 274, 226, 38, true);
        } else if (modern(a) && i!=PX_BOOT) {
            fld_pair(274,A_BOARD,"Chat scores",A_CHALLENGE,"Beat this");
        } else if (fish) {
            fld_button(A_BOARD, "Chat scores", 7, 274, 226, 38, true);
        } else {
            fld_text(120, 276, own ? "Already in your guide" : "Look for it in your garden");
        }
        fld_button(A_BACK, "Back to chat", 7, 318, 226, 37, false);
    } else {
        bool favourite=modern(a) ? creel.favourite[i-PX_CATCH_BASE] : fld_has(fj.fav,i);
        fld_pair(274, A_FAV, favourite ? "Unfavourite" : "Favourite", A_SHARE,
                 !fish && fld_plantable(i) ? "Send gift" : "Share");
        fld_button(A_BACK, catching ? "Cast again" : "Back", 7, 318, 226, 38, false);
    }
}
static void fld_plant(void)
{
    fld_text(120, 12, "Choose for bed %d", fd.plot + 1);
    fld_img(PIXEON_FIELD_LIFE + fd.choice - 64, 0, 56, 46, 4);
    fld_text(120, 194, "%s", fld_name(fd.choice));
    fld_pair(228, A_PREV, "Previous", A_NEXT, "Next");
    fld_text(120, 286, "Old plants stay in your guide");
    fld_pair(334, A_BACK, "Cancel", A_CHOICE, "Plant");
}
