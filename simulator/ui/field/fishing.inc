// Copyright (c) 2026 Kayden D'Mello | SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
/* Kept apart from journal1. In particular, an old 0..63 catch never turns
 * into a new species after an update. Received cards do not fill the guide. */
#include "creel.h"
static px_creel_t creel;
static const char *const fishing_spots[] = {"Freshwater","Koi pond","Coastal","Open ocean","Deep sea"};
static bool fishing_loaded, fishing_sensor;
static px_flick_t flick;
static bool modern(px_find_t a) { return a.kind == FIELD_FISH && px_new_catch(a.id); }
static const char *item_name(px_find_t a)
{
    return modern(a) ? T(px_catch_name(a.id)) : fld_name(a.id);
}
static bool catch_ok(px_find_t a)
{
    return !a.seed || (modern(a) && a.nickname<12 && a.place<PX_WATERS &&
                      (a.id==PX_BOOT || px_catch_water(a.id)==a.place));
}
static void fishing_load(void)
{
    if (fishing_loaded) return;
    fishing_loaded=true;
    bool ok=fld_io && fld_io(5,&creel,sizeof creel,false)==sizeof creel && creel.version==1
            && catch_ok(creel.latest) && catch_ok(creel.tiny) && catch_ok(creel.rare);
    for (int i=0; ok && i<=PX_SPECIES; i++) {
        px_find_t a=creel.best[i];
        ok=catch_ok(a) && (!a.seed || a.id==PX_CATCH_BASE+i);
    }
    if (!ok) {
        memset(&creel,0,sizeof creel);
        creel.version=1;
    }
}
static void fishing_save(void)
{
    if (fld_io && fld_io(5,&creel,sizeof creel,true)!=sizeof creel)
        fld_note("Storage full. In memory only.");
}
static int fishing_seen(void)
{
    int n=0;
    for (int i=0;i<PX_SPECIES;i++) n+=!!creel.best[i].seed;
    return n;
}
static void fld_lost(void)
{
    fd.state=0;
    cue(PX_SND_LOSE);
    if (creel.streak) { creel.streak=0; fishing_save(); }
}
static int fld_score(px_find_t a, int metric)
{
    if (!a.seed) return 0;
    px_fish_t f=px_fish(a.id,a.seed);
    switch (metric) {
        case 1: return 20000 - f.size;
        case 2: return f.stars*20000 + f.size;
        case 3: return a.streak;
        default: return f.size;
    }
}
static void fld_land(void)
{
    fd.state=0;
    fd.released=false;
    px_find_t best=creel.best[fd.item.id-PX_CATCH_BASE];
    fd.fresh=!best.seed;
    fd.record=fld_score(fd.item,0)>fld_score(best,0);
    cue(PX_SND_WIN);
    fld_push(F_CATCH);
}
static void fld_release(void)
{
    if (fd.released || !modern(fd.item) || fd.page!=F_CATCH) return;
    fd.released=true;
    if (fd.record) creel.best[fd.item.id-PX_CATCH_BASE]=fd.item;
    creel.latest=fd.item;
    if (fd.item.id==PX_BOOT) {
        fld_note("Logged!");
    } else {
        if (creel.total<65535) creel.total++;
        creel.streak=fd.item.streak;
        creel.longest=LV_MAX(creel.longest,creel.streak);
        if (fld_score(fd.item,1)>fld_score(creel.tiny,1)) creel.tiny=fd.item;
        if (fld_score(fd.item,2)>fld_score(creel.rare,2)) creel.rare=fd.item;
        fld_note("Released safely. Logged!");
    }
    fishing_save();
}
static bool wrist(void) { return fishing_sensor && !creel.touch_only; }
void px_ui_fishing_motion(bool available)
{
    fishing_sensor=available;
    flick.ready=false;
}
bool px_ui_fishing_active(void)
{
    bool active=wrist() && ui.play==PLAY_FIELD && fd.app==0 && fd.page==F_LAKE &&
                !fd.pending && !ui.locked && !ui.overlay && fd.panel &&
                (fd.state || lv_display_get_inactive_time(NULL)<20000);
    if (!active) flick.ready=false;
    return active;
}
static void fishing_cast(void)
{
    fd.note[0]=0;
    fd.state=1;
    fd.start=lv_tick_get();
    fd.wait=1400+fld_random()%1900;
    cue(PX_SND_SENT);
    fld_refresh();
}
static void fishing_strike(void)
{
    if (fd.state==1) {
        fld_note("Too early. Wait for a bite.");
        fld_lost();
    } else if (fd.state==2) {
        int id=fd.target.seed ? fd.target.id : px_catch_pick(fd.place,fd.bait,fld_random());
        fd.item=(px_find_t){FIELD_FISH,id,fd.place,0,fld_random(),fld_day(),
                  id==PX_BOOT ? 0 : LV_MIN(65535,creel.streak+1)};
        fd.state=3;
        px_reel_start(&fd.reel,id,fd.item.seed,lv_tick_get());
        cue(PX_SND_PIECE);
    }
    fld_refresh();
}
static void fishing_meter(lv_event_t *e)
{
    lv_layer_t *l=lv_event_get_layer(e);
    lv_area_t a;
    lv_obj_get_coords(lv_event_get_target_obj(e),&a);
#define BAR(x,y,w,h,c) px_fill(l,a.x1+U(x),a.y1+U(y),a.x1+U((x)+(w))-1,a.y1+U((y)+(h))-1,c)
    int span=lv_area_get_width(&a)/px_s-12;
    BAR(4,12,span+4,32,PX_BLACK);
    BAR(6,14,span,28,PX_WHITE);
    for(int i=6+span*35/100;i<6+span*75/100;i+=4) BAR(i,14,2,28,PX_BLACK);
    int x=6+span*fd.reel.tension/100;
    BAR(x-4,14,9,28,PX_WHITE);
    BAR(x-2,12,5,32,PX_BLACK);
    for(int k=0;k<9;k++) BAR(x-8+k,k,17-2*k,1,PX_BLACK);
    BAR(4,103,span+4,8,PX_BLACK);
    BAR(6,105,span,4,PX_WHITE);
    if(fd.reel.progress) BAR(6,105,span*fd.reel.progress/100,4,PX_BLACK);
#undef BAR
}
static const char *tension_word(int t);
static void fishing_move(int action)
{
    int was=fd.reel.tension;
    int result=px_reel_move(&fd.reel,action,lv_tick_get());
    if (result==PX_LANDED) { fld_land(); return; }
    if (result!=PX_FIGHTING) {
        fld_note(result==PX_SNAPPED?"Line snapped! Give slack.":"Slack line. Fish escaped.");
        fld_lost();
        fld_refresh();
        return;
    }
    if (action==PX_REEL_PULL) {
        cue(PX_SND_PIECE);
        char buf[64];
        snprintf(buf,sizeof buf,"%d%%",fd.reel.progress);
        lv_label_set_text(fd.progress_label,buf);
        if (fd.stage && ui.prof->fast_partial) lv_obj_invalidate(fd.stage);
    }
    if (tension_word(was)!=tension_word(fd.reel.tension))
        lv_label_set_text(fd.tension_label,tension_word(fd.reel.tension));
    if (was!=fd.reel.tension || action) lv_obj_invalidate(fd.meter);
}
void px_ui_fishing_sample(const int mg[3])
{
    if (!px_ui_fishing_active()) return;
    for (lv_indev_t *in=lv_indev_get_next(NULL);in;in=lv_indev_get_next(in))
        if (lv_indev_get_state(in)==LV_INDEV_STATE_PRESSED) { flick.ready=false; return; }
    /* Track the resting angle while waiting, so a quick strike registers
     * as soon as the float dips. Ignore movement before the bite. */
    if (!px_flick_sample(&flick,mg,lv_tick_get(),fd.state==3) || fd.state==1) return;
    lv_display_trigger_activity(lv_display_get_default());
    if (!fd.state) fishing_cast();
    else if (fd.state==2) fishing_strike();
    else if (fd.state==3) fishing_move(PX_REEL_PULL);
}
static const char *tension_word(int t)
{
    return t<35?T("Slack"):px_tr(t>75?S_EASE_OFF:S_TARGET);
}
static void fish_key(lv_obj_t *o)
{
    lv_obj_t *t=lv_obj_get_child(o,0);
    lv_obj_set_style_text_align(t,LV_TEXT_ALIGN_CENTER,0);
    title_style(t,lv_obj_get_style_width(o,0)-U(8),false);
}
static void fish_option(int action,const char *name,const char *value,const char *key,int x,int y,int w)
{
    lv_obj_t *o=button(fd.panel,-1,NULL,U(w),U(46),BTN_FLAT,fld_act,(void *)(intptr_t)action);
    box_t *b=lv_obj_get_user_data(o);
    b->thin=true;
    b->action=key;
    lv_obj_set_layout(o,LV_LAYOUT_NONE);
    lv_obj_set_pos(o,U(x),U(y));
    lv_obj_t *t=label(o,T(name));
    fit_line(t,U(w-10));lv_obj_set_pos(t,U(7),U(5));
    t=label(o,value);
    title_style(t,U(w-26),false);lv_obj_set_pos(t,U(7),U(22));
    lv_obj_align(icon(o,PIXEON_ICON_NEXT_ROOM),LV_ALIGN_RIGHT_MID,-U(4),0);
}
static void fld_lake(void)
{
    char buf[72];
    /* Keep the scene pixel-perfect. Share spare height between the sky,
     * the control group and the bottom actions. */
    int w=lv_obj_get_width(fd.panel)/px_s, h=lv_obj_get_height(fd.panel)/px_s;
    int extra=h-362, mid=extra/2, lower=extra*3/4;
    int half=(w-23)/2;
    fld_panorama(8+extra/4);
    if (fd.state && !fd.clock) fld_watch(180);
    if (fd.state==1 || fd.state==2) {
        strong(st_text(fd.panel,T(fd.state==1?"Watch the float...":"A bite! Hook it now!"),120,178+mid));
        fld_text(120,212+mid,wrist()?"Flick or tap at the bite":"Tap when the float dips");
        strong(fld_button(A_STRIKE,fd.state==1?"Waiting":"Strike",8,250+lower,w-16,54,fd.state==2));
        fld_button(A_BACK,"Wind in",(w-134)/2,h-43,134,35,false);
    } else if (fd.state==3) {
        lv_obj_t *t=label(fd.panel,px_tr(S_TENSION));
        lv_obj_set_pos(t,U(10),U(158+mid));
        fd.tension_label=label(fd.panel,tension_word(fd.reel.tension));
        title_style(fd.tension_label,U(w/2-8),false);
        lv_obj_set_style_text_align(fd.tension_label,LV_TEXT_ALIGN_RIGHT,0);
        lv_obj_align(fd.tension_label,LV_ALIGN_TOP_RIGHT,-U(10),U(155+mid));
        fd.meter=plain(fd.panel);
        lv_obj_set_pos(fd.meter,U(8),U(182+mid));
        lv_obj_set_size(fd.meter,U(w-16),U(111));
        lv_obj_add_event_cb(fd.meter,fishing_meter,LV_EVENT_DRAW_MAIN,NULL);
        lv_obj_align(label(fd.panel,T("Slack")),LV_ALIGN_TOP_LEFT,U(12),U(233+mid));
        strong(st_text(fd.panel,T("Keep in stripes"),120,233+mid));
        lv_obj_align(label(fd.panel,T("Snap")),LV_ALIGN_TOP_RIGHT,-U(12),U(233+mid));
        snprintf(buf,sizeof buf,"%d%%",fd.reel.progress);
        fd.progress_label=label(fd.panel,buf);
        lv_obj_set_style_text_font(fd.progress_label,px_heading(false),0);
        lv_obj_align(fd.progress_label,LV_ALIGN_TOP_RIGHT,-U(11),U(263+mid));
        lv_obj_t *progress=label(fd.panel,T("Reeled in"));strong(progress);
        lv_obj_set_pos(progress,U(11),U(265+mid));
        fish_key(fld_button(A_EASE,"Give slack",8,h-58,half,48,false));
        fish_key(fld_button(A_REEL,"Reel",15+half,h-58,w-23-half,48,true));
    } else {
        if(fd.target.seed) {
            int size=px_fish(fd.target.id,fd.target.seed).size;
            fld_text(120,152+mid,"%s   /   %d.%d cm",item_name(fd.target),size/10,size%10);
        } else {
            lv_obj_t *prev=button(fd.panel,PIXEON_ICON_PREVIOUS_ROOM,NULL,U(38),U(37),BTN_FLAT,fld_act,(void *)(intptr_t)A_PREV_WATER);
            lv_obj_set_pos(prev,U(7),U(146+mid));
            lv_obj_t *spot=button(fd.panel,-1,T(fishing_spots[fd.place]),U(w-92),U(37),BTN_FLAT,fld_act,(void *)(intptr_t)A_LOCATION);
            fish_key(spot);
            lv_obj_set_pos(spot,U(46),U(146+mid));
            lv_obj_t *next=button(fd.panel,PIXEON_ICON_NEXT_ROOM,NULL,U(38),U(37),BTN_FLAT,fld_act,(void *)(intptr_t)A_LOCATION);
            lv_obj_set_pos(next,U(w-45),U(146+mid));
        }
        int y=fd.note[0]?181:192;
        if (fd.target.seed) fld_button(A_BACK,"Back to chat",8,y+mid,w-16,46,false);
        else {
            fish_option(A_BAIT,"Bait",T(fld_bait[fd.bait]),T("Bait"),8,y+mid,fishing_sensor?half:w-16);
            if(fishing_sensor)fish_option(A_FLICKS,"Wrist flicks",px_tr(wrist()?S_ON:S_OFF),
                    T(wrist()?"Flicks on":"Flicks off"),15+half,y+mid,w-23-half);
        }
        if(fd.note[0]) fld_text(120,230+mid,"%s",fd.note);
        fish_key(fld_button(A_CAST,"Cast line",8,h-110,w-16,49,true));
        lv_obj_t *footer=box(fd.panel,K_BAR,NULL);
        lv_obj_set_size(footer,ui.W,U(52));
        lv_obj_align(footer,LV_ALIGN_BOTTOM_MID,0,0);
        const int actions[]={A_OPENBOOK,A_RECORD,A_BOARD};
        const char *names[]={"Field Guide","Records","Chat scores"};
        const int pics[]={-1,PIXEON_STAR,PIXEON_TOOL_SCORES};
        for(int i=0;i<3;i++) {
            lv_obj_t *o=button(footer,-1,NULL,ui.W/3,U(48),BTN_FLAT,fld_act,(void *)(intptr_t)actions[i]);
            ((box_t*)lv_obj_get_user_data(o))->action=T(names[i]);
            lv_obj_set_pos(o,i*ui.W/3,U(3));
            lv_obj_set_flex_flow(o,LV_FLEX_FLOW_COLUMN);
            if(i) icon(o,pics[i]);
            else launcher_icon(o,ICON_BOOK_SMALL);
            lv_obj_t *t=label(o,i==2 && !px_lang()?"Scores":T(names[i]));
            if(!px_lang()) strong(t);
            lv_obj_set_width(t,ui.W/3-U(2));
            lv_obj_set_style_text_align(t,LV_TEXT_ALIGN_CENTER,0);
        }
    }
}
static void fishing_guide(void)
{
    int ids[PX_SPECIES+1], n=0;
    /* Caught species first, in catalogue order. The boot is a secret. */
    for(int pass=0;pass<2;pass++) for(int i=0;i<=PX_SPECIES;i++) {
        bool seen=creel.best[i].seed!=0;
        if(seen!=(pass==0) || (!seen && i==PX_SPECIES)) continue;
        if(!fd.favourites || (creel.favourite[i] && seen)) ids[n++]=i;
    }
    if(fd.guide_at>=n) fd.guide_at=0;
    if(fd.guide_at<0) fd.guide_at=n?(n-1)/6*6:0;
    int w=lv_obj_get_width(fd.panel), h=lv_obj_get_height(fd.panel);
    char count[48];
    snprintf(count,sizeof count,T("%d of %d"),fishing_seen(),PX_SPECIES);
    lv_obj_t *total=label(fd.panel,count);title_style(total,w/2-U(16),false);
    lv_obj_set_pos(total,U(10),U(12));
    lv_obj_t *filter=button(fd.panel,PIXEON_STAR,T(fd.favourites?"All fish":"Favourites"),w/2-U(5),U(40),
                            fd.favourites?BTN_MAIN:BTN_FLAT,fld_act,(void *)(intptr_t)A_GUIDE_FILTER);
    strong(filter);
    lv_obj_set_pos(filter,w/2,U(2));
    if(!n) fld_text(120,151,"Mark a discovery as a favourite");
    for(int j=0;j<6 && fd.guide_at+j<n;j++) {
        int i=ids[fd.guide_at+j],id=PX_CATCH_BASE+i;
        px_find_t a=creel.best[i];
        px_tile_rect_t tile=tile_rect(w,h,U(45),U(52),2,3,j);
        lv_obj_t *o=button(fd.panel,-1,NULL,tile.w,tile.h,BTN_FLAT,fld_act,(void *)(intptr_t)(A_SPEC+id));
        ((box_t*)lv_obj_get_user_data(o))->thin=true;
        lv_obj_set_pos(o,tile.x,tile.y);
        lv_obj_set_layout(o,LV_LAYOUT_NONE);
        if(!a.seed) lv_obj_set_clickable(o,false);
        px_fish_t f=px_fish(id,a.seed);
        if(px_pack_ok()) {
            int col=!a.seed?PX_ART_SILHOUETTE:f.feature?f.feature-1:f.variant*4;
            int mul=px_s+px_s/2;
            lv_obj_t *pic=art(o,(a.seed && f.feature?PIXEON_RARE_CATCH:PIXEON_CATCH)+i,col,mul);
            lv_obj_align(pic,LV_ALIGN_CENTER,0,-U(a.seed?14:8));
        }
        const char *name=a.seed?item_name(a):T(fishing_spots[px_catch_water(id)]);
        ((box_t*)lv_obj_get_user_data(o))->action=name;
        lv_obj_t *t=label(o,name);
        if(a.seed)strong(t);
        fit_line(t,tile.w-U(6));
        lv_obj_align(t,LV_ALIGN_BOTTOM_MID,0,-U(a.seed && id!=PX_BOOT?18:6));
        if(a.seed){
            snprintf(count,sizeof count,"%d.%d cm",f.size/10,f.size%10);
            if(id!=PX_BOOT)lv_obj_align(label(o,count),LV_ALIGN_BOTTOM_MID,0,-U(4));
        }
        if(a.seed && creel.favourite[i]) lv_obj_align(icon(o,PIXEON_STAR),LV_ALIGN_TOP_LEFT,U(4),U(3));
    }
    lv_obj_align(bar_line(fd.panel,w,px_s),LV_ALIGN_BOTTOM_MID,0,-U(47));
    if(n<=6){
        lv_obj_t *back=button(fd.panel,-1,T("Back"),w,U(44),BTN_FLAT,fld_act,(void*)(intptr_t)A_BACK);
        lv_obj_align(back,LV_ALIGN_BOTTOM_MID,0,0);
        return;
    }
    snprintf(count,sizeof count,"%d / %d",fd.guide_at/6+1,(n+5)/6);
    lv_obj_t *page=label(fd.panel,count);
    lv_obj_set_style_text_font(page,px_heading(false),0);
    lv_obj_align(page,LV_ALIGN_BOTTOM_MID,0,-U(15));
    for(int j=0;j<2;j++) {
        lv_obj_t *o=button(fd.panel,j?PIXEON_ICON_NEXT_ROOM:PIXEON_ICON_PREVIOUS_ROOM,NULL,w/3,U(46),
                           BTN_FLAT,fld_act,(void *)(intptr_t)(j?A_NEXT:A_PREV));
        ((box_t*)lv_obj_get_user_data(o))->action=T(j?"Next":"Previous");
        lv_obj_align(o,j?LV_ALIGN_BOTTOM_RIGHT:LV_ALIGN_BOTTOM_LEFT,0,0);
    }
}
