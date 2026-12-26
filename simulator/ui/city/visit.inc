/* Big City is local to Play. Only a confirmed hat is saved locally. */
#include "big_city_lvgl.h"
#include "words.inc"

enum { CITY_BADGE = -2, CITY_SWATCH = 100 };
static struct {
    bc_view_t view;
    lv_obj_t *map, *card, *portrait, *title, *counter, *line, *time_icon;
    lv_obj_t *district, *rack, *model, *choice, *page, *slots[8], *talk;
    int who, remark, pick;
    unsigned visited;
} city;

static const char *city_sprite_name(int id)
{
    if (id == CITY_BADGE) return "big-city";
    if (id >= CITY_SWATCH) return bc_name(id-CITY_SWATCH);
    if (id>=BC_GUEST) return guests[id-BC_GUEST].name;
    return id == BC_PLAYER ? "fitting" : city_names[id];
}

static void city_sprite_draw(lv_event_t *e)
{
    lv_obj_t *o = lv_event_get_target_obj(e);
    box_t *b = lv_obj_get_user_data(o);
    lv_layer_t *layer = lv_event_get_layer(e);
    lv_area_t area;
    lv_obj_get_coords(o, &area);
    int frame = o == motion.obj ? motion.cuts[motion.step].frame : 0;
    bool swatch = b->icon >= CITY_SWATCH;
    int size = b->icon == CITY_BADGE ? 32 : (swatch ? 23 : 40);
    bool inverted = lv_color_brightness(lv_obj_get_style_text_color(o, LV_PART_MAIN)) > 127;
    for (int y = 0; y < (swatch ? 13 : size); y++) {
        int start = 0, last = -1;
        for (int x = 0; x <= size; x++) {
            int v = swatch ? bc_hat(b->icon-CITY_SWATCH,x,y,px_greys==2 || inverted)
                  : b->icon == CITY_BADGE ? bc_icon(size,x,y,px_greys == 2 || inverted)
                  : bc_portrait(b->icon,frame,city.pick,x,y,px_greys == 2);
            if (v == last) continue;
            if (last >= 0) {
                uint8_t c = inverted ? 255 - last : last;
                px_fill(layer, area.x1 + start*b->mul, area.y1 + y*b->mul,
                        area.x1 + x*b->mul - 1, area.y1 + (y+1)*b->mul - 1, lv_color_make(c,c,c));
            }
            start = x;
            last = v;
        }
    }
}

static lv_obj_t *city_sprite(lv_obj_t *parent, int id)
{
    box_t *b;
    lv_obj_t *o = box(parent, K_CITY_SPRITE, &b);
    b->icon = id;
    b->mul = px_s * (id == BC_PLAYER ? 3 : id == CITY_BADGE ? 1 : 2);
    int side = b->mul * (id == CITY_BADGE ? 32 : 40);
    if (id >= CITY_SWATCH) lv_obj_set_size(o,U(46),U(26));
    else lv_obj_set_size(o,side,side);
    lv_obj_add_event_cb(o, city_sprite_draw, LV_EVENT_DRAW_MAIN, NULL);
    return o;
}

/* Use the same one-shot timer and cancellation path as the app's emoji.
 * Slow panels get the resting pose. */
static void city_animate(lv_obj_t *o)
{
    static const pixeon_cut_t talk[] = {{0,240},{1,220},{2,220},{3,200},{4,200},{5,320},{6,220},{7,220},{0,260}};
    static const pixeon_cut_t wave[] = {{0,400},{3,400},{5,400},{0,400}};
    if (motion.obj) {
        lv_obj_invalidate(motion.obj);
        stop_motion();
    }
    if (!ui.prof->fast_partial) return;
    const pixeon_cut_t *cuts = ui.prof->smooth ? talk : wave;
    motion.count = ui.prof->smooth ? sizeof talk / sizeof *talk : sizeof wave / sizeof *wave;
    motion.cuts = cuts;
    motion.step = 0;
    motion.id = ((box_t *)lv_obj_get_user_data(o))->icon;
    motion.timer = lv_timer_create(anim_cb, LV_MAX(cuts[0].delay_ms, px_motion_floor_ms), NULL);
    if (motion.timer) motion.obj = o;
    lv_obj_invalidate(o);
}

static void city_map_draw(lv_event_t *e)
{
    city.view.frame = motion.obj == city.map ? motion.cuts[motion.step].frame : 0;
    bc_draw_event(e);
}

static void city_close(void)
{
    if (motion.obj && motion.obj!=city.map) stop_motion();
    lv_obj_set_hidden(city.rack,true);
    lv_obj_set_hidden(city.card, true);
}

static void city_back(lv_event_t *e)
{
    if (!lv_obj_is_hidden(city.card) || !lv_obj_is_hidden(city.rack)) city_close();
    else play_back_cb(e);
}

static void city_go(int district)
{
    if (district!=city.view.district && (city.visited & (1u<<district)))
        city.view.guest[district]^=1;
    city.visited|=1u<<district;
    city.view.district = district;
    ((box_t *)lv_obj_get_user_data(city.map))->icon = district;
    lv_label_set_text(city.district,city_word(CITY_DISTRICT+district));
    lv_obj_invalidate(city.map);
}

static void city_visit(int who, int remark)
{
    bool guest=who>=BC_GUEST;
    if (!guest && city.view.district != bc_district(who)) city_go(bc_district(who));
    city.who = who;
    city.remark = remark;
    char title[80], count[12];
    const char *line;
    if (guest) {
        const guest_t *g=&guests[who-BC_GUEST];
        snprintf(title,sizeof title,"%s  /  %s",g->name,g->species[px_lang()]);
        snprintf(count,sizeof count,"%d / 2",1+city.view.guest[city.view.district]);
        line=g->lines[remark][px_lang()];
    } else {
        snprintf(title,sizeof title,"%s  /  %s",city_names[who],city_places[who][px_lang()]);
        snprintf(count,sizeof count,"%d / %d",who+1,BC_RESIDENTS);
        line=city_lines[who][remark][px_lang()];
    }
    lv_label_set_text(city.title, title);
    lv_label_set_text(city.counter, count);
    lv_label_set_text(city.line,line);
    box_t *b = lv_obj_get_user_data(city.portrait);
    b->icon = who;
    lv_label_set_text(city.talk,city_word(who==BC_HATS_SHOP ? CITY_RACK : CITY_TALK));
    bool lower = who==BC_POST || who==BC_CAFE || who==BC_ARCADE || who==BC_BAKERY || who==BC_LIGHT;
    lv_obj_align(city.card, lower ? LV_ALIGN_BOTTOM_MID : LV_ALIGN_TOP_MID, 0, lower ? -U(39) : U(12));
    lv_obj_set_hidden(city.card, false);
    city_animate(city.portrait);
}

static void city_toggle_time(void)
{
    city.view.night ^= 1;
    ((box_t *)lv_obj_get_user_data(city.time_icon))->icon = city.view.night ? PIXEON_SUN : PIXEON_MOON;
    lv_obj_invalidate(city.time_icon);
    lv_obj_invalidate(city.map);
}

/* Try-ons are temporary until Wear is tapped. */
static void city_fit(int pick)
{
    city.pick=pick;
    int page=(pick-1)/8;
    char name[48], number[16];
    snprintf(name,sizeof name,"%s   /   %02d",bc_name(pick),pick);
    snprintf(number,sizeof number,"%d / 8",page+1);
    lv_label_set_text(city.choice,name);
    lv_label_set_text(city.page,number);
    for (int i=0;i<8;i++) {
        lv_obj_t *slot=city.slots[i];
        int id=page*8+i+1;
        box_t *b=lv_obj_get_user_data(slot);
        b->checked=id==pick;
        lv_obj_t *item=lv_obj_get_child(slot,0);
        ((box_t *)lv_obj_get_user_data(item))->icon=CITY_SWATCH+id;
        show_state(slot);
    }
    lv_obj_invalidate(city.model);
    city_animate(city.model);
}

static void city_dress(void)
{
    lv_obj_set_hidden(city.card,true);
    lv_obj_set_hidden(city.rack,false);
    city_fit(city.view.hat ? city.view.hat : 1);
}

static void city_step(int dir)
{
    if (!lv_obj_is_hidden(city.rack)) city_fit(1+(city.pick-1+dir*8+BC_HAT_COUNT)%BC_HAT_COUNT);
    else if (!lv_obj_is_hidden(city.card) && city.who>=BC_GUEST) {
        city.view.guest[city.view.district]^=1;
        lv_obj_invalidate(city.map);
        city_visit(bc_guest(&city.view),0);
    }
    else if (!lv_obj_is_hidden(city.card)) city_visit((city.who+dir+BC_RESIDENTS)%BC_RESIDENTS,0);
    else {
        city_go((city.view.district+dir+BC_DISTRICTS)%BC_DISTRICTS);
        city_animate(city.map);
    }
}

enum { VISIT_NEXT, VISIT_PREVIOUS, VISIT_CHAT, VISIT_CLOSE, VISIT_HATS, VISIT_TIME,
       VISIT_WEAR, VISIT_OFF, VISIT_LINE, VISIT_TRY, VISIT_SLOT=20 };
static void city_action(lv_event_t *e)
{
    int action=(int)(intptr_t)lv_event_get_user_data(e);
    switch (action) {
    case VISIT_NEXT: city_step(1); break;
    case VISIT_PREVIOUS: city_step(-1); break;
    case VISIT_CHAT:
        if (city.who==BC_HATS_SHOP) { city_dress(); break; }
        /* fall through */
    case VISIT_LINE: if (city.who<BC_GUEST) cue(PX_SND_COO); city_visit(city.who,!city.remark); break;
    case VISIT_CLOSE: city_close(); break;
    case VISIT_HATS: city_dress(); break;
    case VISIT_TIME: city_close(); city_toggle_time(); lv_obj_invalidate(city.map); break;
    case VISIT_WEAR:
    case VISIT_OFF:
        px_model()->city_hat=city.view.hat=action==VISIT_OFF ? 0 : city.pick;
        city_close();
        lv_obj_invalidate(city.map);
        break;
    case VISIT_TRY: city_animate(city.model); break;
    default: city_fit(1+8*((city.pick-1)/8)+action-VISIT_SLOT); break;
    }
}

static lv_obj_t *city_btn(lv_obj_t *parent,int id,const char *word,int x,int y,int w,int h,int style)
{
    int pic=id==VISIT_NEXT ? PIXEON_ICON_NEXT_ROOM : id==VISIT_PREVIOUS ? PIXEON_ICON_PREVIOUS_ROOM : -1;
    lv_obj_t *o=button(parent,pic,word,U(w),U(h),style,city_action,(void *)(intptr_t)id);
    lv_obj_set_pos(o,U(x),U(y));
    return o;
}

static void city_make_rack(void)
{
    lv_obj_t *rack=city.rack=box(ui.body,K_BUBBLE,NULL);
    lv_obj_set_size(rack,U(232),U(364));
    lv_obj_center(rack);
    lv_obj_set_hidden(rack,true);
    lv_obj_set_clickable(rack,true);
    lv_obj_t *title=label(rack,city_places[BC_HATS_SHOP][px_lang()]);
    lv_obj_set_pos(title,U(12),U(10));
    city_btn(rack,VISIT_CLOSE,city_word(CITY_CLOSE),163,6,60,26,BTN_FLAT);
    city.model=city_sprite(rack,BC_PLAYER);
    lv_obj_align(city.model,LV_ALIGN_TOP_MID,0,U(22));
    lv_obj_set_clickable(city.model,true);
    lv_obj_add_event_cb(city.model,city_action,LV_EVENT_CLICKED,(void *)(intptr_t)VISIT_TRY);
    city.choice=label(rack,"");
    lv_obj_align(city.choice,LV_ALIGN_TOP_MID,0,U(138));
    for (int i=0;i<8;i++) {
        lv_obj_t *slot=city.slots[i]=city_btn(rack,VISIT_SLOT+i,NULL,8+i%4*55,165+i/4*45,51,41,BTN_OUTLINE);
        city_sprite(slot,CITY_SWATCH+1+i);
    }
    city_btn(rack,VISIT_PREVIOUS,NULL,8,257,52,29,BTN_FLAT);
    city_btn(rack,VISIT_NEXT,NULL,171,257,52,29,BTN_FLAT);
    city.page=label(rack,"");
    lv_obj_align(city.page,LV_ALIGN_TOP_MID,0,U(264));
    city_btn(rack,VISIT_OFF,city_word(CITY_OFF),10,305,101,39,BTN_OUTLINE);
    city_btn(rack,VISIT_WEAR,city_word(CITY_WEAR),119,305,101,39,BTN_MAIN);
}

static void city_tap(lv_event_t *e)
{
    if (!lv_indev_active()) return;
    lv_point_t point;
    lv_area_t rect;
    lv_indev_get_point(lv_indev_active(),&point);
    lv_obj_get_coords(lv_event_get_target_obj(e),&rect);
    int x = (point.x-rect.x1)/px_s, y = (point.y-rect.y1)/px_s;
    int place = bc_hit(&city.view,x,y);
    if (place==BC_PLAYER) city_dress();
    else if (place >= 0) city_visit(place,0);
    else if (!lv_obj_is_hidden(city.card)) city_close();
    else if (y < 50) city_toggle_time();
}

static void city_make_card(void)
{
    int w = U(228), h = U(158);
    lv_obj_t *card = city.card = box(ui.body,K_BUBBLE,NULL);
    lv_obj_set_size(card,w,h);
    lv_obj_set_clickable(card,true); /* blank parts of the card shield the map */
    lv_obj_set_hidden(card,true);
    city.title = label(card,"");
    lv_obj_set_pos(city.title,U(10),U(8));
    lv_obj_set_width(city.title,U(166));
    lv_label_set_long_mode(city.title,LV_LABEL_LONG_MODE_DOTS);
    city.counter = label(card,"");
    lv_obj_align(city.counter,LV_ALIGN_TOP_RIGHT,-U(12),U(8));
    city.portrait = city_sprite(card,0);
    lv_obj_set_pos(city.portrait,U(7),U(31));
    lv_obj_set_clickable(city.portrait,true);
    lv_obj_add_event_cb(city.portrait,city_action,LV_EVENT_CLICKED,(void *)(intptr_t)VISIT_LINE);
    city.line = label(card,"");
    lv_obj_set_width(city.line,U(122));
    lv_obj_align(city.line,LV_ALIGN_LEFT_MID,U(94),-U(8));
    lv_obj_set_style_text_color(city.line,PX_BLACK,0);
    static const int act[] = { VISIT_PREVIOUS, VISIT_CHAT, VISIT_NEXT, VISIT_CLOSE };
    const char *words[] = { NULL, city_word(CITY_TALK), NULL, city_word(CITY_CLOSE) };
    const int icons[] = { PIXEON_ICON_PREVIOUS_ROOM,-1,PIXEON_ICON_NEXT_ROOM,-1 };
    const int widths[] = { 30,79,30,57 };
    int left = 8;
    for (int i=0; i<4; i++) {
        lv_obj_t *btn = button(card,icons[i],words[i],U(widths[i]),U(28),i==1 ? BTN_MAIN : BTN_OUTLINE,
                               city_action,(void *)(intptr_t)act[i]);
        if (i==1) city.talk=lv_obj_get_child(btn,0);
        lv_obj_set_pos(btn,U(left),h-U(38));
        left += widths[i]+5;
    }
}

static void show_city(void)
{
    if (ui.prof->role != PX_ROLE_HANDHELD) return;
    if (!bc_ready()) { ui.play = PLAY_NONE; px_ui_show_home(PX_TAB_PLAY); return; }
    if (ui.room != -1 && on_open) on_open(-1);
    ui.room = -1;
    ui.join = false;
    ui.play = PLAY_CITY;
    ui.pad_img = ui.tune_strip = ui.ink_left = NULL;
    drop_overlay();
    topbar("Big City",-1,city_back,NULL);
    lv_obj_clean(ui.body);
    int h = lv_obj_get_height(ui.body);
    int footer = U(36);
    city.view.hat=px_model()->city_hat;
    city.map = box(ui.body,K_CITY_MAP,NULL);
    lv_obj_set_size(city.map,U(BC_WIDTH),U(BC_HEIGHT));
    lv_obj_set_pos(city.map,(ui.W-U(BC_WIDTH))/2,(h-footer-U(BC_HEIGHT))/2);
    lv_obj_set_clickable(city.map,true);
    lv_obj_add_event_cb(city.map,city_map_draw,LV_EVENT_DRAW_MAIN,&city.view);
    lv_obj_add_event_cb(city.map,city_tap,LV_EVENT_CLICKED,NULL);
    lv_obj_t *strip = box(ui.body,K_BAR,NULL);
    lv_obj_set_size(strip,ui.W,footer);
    lv_obj_set_pos(strip,0,h-footer);
    lv_obj_t *nav=plain(strip);
    lv_obj_set_size(nav,U(240),footer);
    lv_obj_center(nav);
    city_btn(nav,VISIT_HATS,city_word(CITY_RACK),0,1,48,34,BTN_FLAT);
    city_btn(nav,VISIT_PREVIOUS,NULL,48,1,30,34,BTN_FLAT);
    city.district=label(nav,"");
    lv_obj_center(city.district);
    city_btn(nav,VISIT_NEXT,NULL,162,1,30,34,BTN_FLAT);
    lv_obj_t *time=city_btn(nav,VISIT_TIME,NULL,194,1,44,34,BTN_FLAT);
    city.time_icon=icon(time,city.view.night ? PIXEON_SUN : PIXEON_MOON);
    city_make_card();
    city_make_rack();
    city_go(city.view.district);
    city_animate(city.map);
}

#ifdef PX_PACK_FILE
void px_ui_test_city(void)
{
    ui.play = PLAY_CITY;
    go_play();
}
#endif
