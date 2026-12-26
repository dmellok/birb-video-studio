// Copyright (c) 2026 Kayden D'Mello | SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
/* One working score, shared by Play and the chat composer. A draft never
 * piggybacks on an ordinary chat send. Only the final confirmation queues it. */
enum { ST_TILE=-3 };
enum { ST_MAIN, ST_MIX, ST_MAKE, ST_PICK, ST_CONFIRM, ST_SOUND, ST_SONGS };
enum {
    ST_PLAY, ST_LOOP, ST_UNDO, ST_SHARE, ST_TRACK_PANEL, ST_SWITCH, ST_MAKER,
    ST_SLOW, ST_FAST, ST_BACK, ST_CLEAR, ST_WIPE, ST_VARY, ST_COPY, ST_COMMIT,
    ST_CHANGE, ST_HOLD, ST_VOLUME, ST_REGISTER, ST_KEY, ST_SCALE, ST_LENGTH, ST_SWING,
    ST_REDO, ST_FILES, ST_REPLACE, ST_PRESET=40, ST_LANE=50, ST_PATCH=60, ST_ROOM=80, ST_SAVE=90, ST_LOAD=95
};
static const char *const lane_names[]={"Lead","Reply","Bass","Drums"};
static const char *const sounds[]={"Keys","Pluck","Bell","Flute","Bass","Chip","Marimba","Pigeon"};
static const char *const kits[]={"Porch","Brush","Arcade"};
static const char *const scales[]={"Major","Minor","Bright","Blues"};
static const char *const key_names[]={"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};
static const char *const presets[]={"Morning post","Moonlight","Arcade","Coo club"};
static void (*on_studio)(const px_song_t *,bool);
void px_ui_on_studio(void (*fn)(const px_song_t *,bool)) { on_studio=fn; }
static bool (*st_io)(int,px_song_t *,bool);
void px_ui_studio_store(bool (*io)(int,px_song_t *,bool)) { st_io=io; }
#define ST_HISTORY 12
static struct {
    px_song_t song, history[ST_HISTORY], slots[3];
    int replace;
    int size, pos, lane, page, screen, source, room, beat;
    bool loop, playing, committing;
    unsigned timing;
    uint32_t start;
    lv_timer_t *clock;
    lv_obj_t *performer, *play_icon;
    lv_obj_t *grid, *overview, *play, *hint, *bpm;
    char recipient[24];
    uint8_t kind;
    uint16_t face;
} st;
#include "art.inc"
static px_track_t *st_track(void) { return &st.song.tracks[st.lane]; }
static const char *st_name(void) { return st.lane==3 ? kits[st_track()->instrument] : sounds[st_track()->instrument]; }

static void st_note(const char *s)
{
    if (st.hint) lv_label_set_text(st.hint,s);
}
static void st_snapshot(void)
{
    if (st.pos==ST_HISTORY) {
        memmove(st.history,st.history+1,(ST_HISTORY-1)*sizeof(px_song_t));
        --st.pos;
    }
    st.history[st.pos++]=st.song;
    st.size=st.pos;
}
static void st_labels(void)
{
    if (st.play_icon) lv_obj_invalidate(st.play_icon);
    if (st.performer) lv_obj_invalidate(st.performer);
    if (st.play) lv_label_set_text(st.play,st.playing?"Stop":"Play");
    if (st.bpm) lv_label_set_text_fmt(st.bpm,"%d BPM",st.song.bpm);
}
static void st_stop(void)
{
    if (st.clock) { lv_timer_delete(st.clock); st.clock=NULL; }
    st.playing=false;
    st.beat=-1;
    if (on_studio) on_studio(NULL,false);
    st_labels();
    if (st.overview) lv_obj_invalidate(st.overview);
}
static void st_tick(lv_timer_t *clock)
{
    (void)clock;
    uint32_t elapsed=lv_tick_elaps(st.start);
    unsigned step=elapsed*st.song.bpm/15000u;
    if (!st.loop && step>=st.song.steps) { st_stop(); return; }
    int beat=(int)(step%st.song.steps)/4;
    if (st.beat!=beat && ui.prof->fast_partial) {
        st.beat=beat;
        if (st.overview) lv_obj_invalidate(st.overview);
        if (st.performer) lv_obj_invalidate(st.performer);
    }
}
static bool st_audible(void)
{
    uint8_t notes[PX_STEPS];int tempo;
    return px_song_fallback(&st.song,notes,&tempo)>0;
}
static bool st_enabled(void)
{
    return on_studio && px_sound_level(&px_model()->sound,PX_SND_TUNE,false);
}
static void st_start(void)
{
    if (!st_audible()) { st_stop(); st_note("Add a note or turn up a track"); return; }
    if (!st_enabled()) { st_stop();st_note("Enable sound and effects to listen");return; }
    on_studio(&st.song,st.loop);
    unsigned timing=(st.song.steps<<16)|(st.song.bpm<<8)|st.song.swing;
    if (!st.loop || !st.playing || timing!=st.timing) st.start=lv_tick_get();
    st.timing=timing;
    st.playing=true;
    st_labels();
    if (!st.clock) st.clock=lv_timer_create(st_tick,100,NULL);
    if (!st.clock) st_stop();
}
static void st_audition(int cell)
{
    if (!cell || !st_enabled() || !st_track()->level) return;
    px_song_t one=st.song;
    for (int j=0;j<4;j++) memset(one.tracks[j].cells,0,16);
    one.steps=8;
    px_put_cell(&one.tracks[st.lane],0,cell);
    on_studio(&one,false);
}
static void st_changed(void)
{
    if (st.playing) st_start();
    if (st.grid) lv_obj_invalidate(st.grid);
    if (st.overview) lv_obj_invalidate(st.overview);
    st_labels();
}
static void st_screen(int screen)
{
    st.screen=screen;
    go_play();
}
static void st_back(lv_event_t *e)
{
    (void)e;
    if (st.screen==ST_SOUND) { st_screen(ST_MAIN);return; }
    if (st.screen==ST_CONFIRM) { st_stop();st_screen(st.source<0?ST_PICK:ST_MAIN);return; }
    if (st.screen!=ST_MAIN) { st_screen(ST_MAIN);return; }
    st_stop();
    if (st.source>=0 && st.source<px_model()->room_count) go_chat(st.source,PX_COMPOSE_TUNE);
    else go_home(PX_TAB_PLAY);
}
static void st_target(int i)
{
    if (i<0 || i>=px_model()->room_count) return;
    const px_room_t *r=px_model()->rooms+i;
    st.room=i;
    snprintf(st.recipient,sizeof st.recipient,"%s",r->name);
    st.face=r->face; st.kind=r->kind;
    st_screen(ST_CONFIRM);
}
static void st_send(void)
{
    if (st.screen!=ST_CONFIRM || st.committing || !st_audible()) return;
    px_model_t *m=px_model();
    if (st.room<0 || st.room>=m->room_count) { st_screen(ST_PICK);return; }
    px_room_t *r=m->rooms+st.room;
    if (r->kind!=st.kind || r->face!=st.face || strcmp(r->name,st.recipient)) { st_screen(ST_PICK);return; }
    px_card_t *score=malloc(sizeof *score);
    if (!score) { st_note("No space. Your music is still here.");return; }
    st.committing=true;
    st_stop();
    px_card_clear(score);
    int tempo;
    score->tune_len=px_song_fallback(&st.song,score->tune,&tempo);
    score->tune_tempo=tempo;
    score->song=st.song;
    /* Trim out-of-range draft cells when sending a shortened arrangement. */
    for (int j=0;j<4;j++) memset(score->song.tracks[j].cells+st.song.steps/2,0,(32-st.song.steps)/2);
    px_msg_t *msg=px_model_add_msg(r);
    msg->card=score;msg->own=true;msg->face=m->face;
    snprintf(msg->name,sizeof msg->name,"%s",m->name);
    msg->status=PX_MSG_QUEUED;
    submit_card(st.room,msg);
    if (msg->status==PX_MSG_FAILED) cue(PX_SND_FAILED);
    go_chat(st.room,PX_COMPOSE_NONE);
}
static void st_act(lv_event_t *e)
{
    int id=(int)(intptr_t)lv_event_get_user_data(e);
    px_track_t *t=st_track();
    if (id>=ST_LOAD) {
        int slot=id-ST_LOAD;
        if (!px_song_valid(st.slots+slot)) return;
        st_snapshot();st.song=st.slots[slot];st.page=st.lane=0;st_screen(ST_MAIN);return;
    }
    if (id>=ST_SAVE || id==ST_REPLACE) {
        int slot=id==ST_REPLACE ? st.replace : id-ST_SAVE;
        if ((unsigned)slot>=3) return;
        if (!st_audible()) { st_note("Add a note before saving");return; }
        if (id!=ST_REPLACE && st.slots[slot].bpm) { st.replace=slot;st_screen(ST_SONGS);return; }
        if (!st_io || !st_io(slot,&st.song,true)) { st_note("Save failed. Try again.");return; }
        st.slots[slot]=st.song;
        st.replace=-1;st_screen(ST_SONGS);return;
    }
    if (id>=ST_ROOM) { st_target(id-ST_ROOM);return; }
    if (id>=ST_PATCH) {
        st_snapshot();
        t->instrument=id-ST_PATCH;
        if (!st.playing) st_audition(st.lane==3?3:5);
        st_changed(); st_screen(ST_MAIN); return;
    }
    if (id>=ST_LANE) { st.lane=id-ST_LANE;st_screen(st.screen);return; }
    if (id>=ST_PRESET) {
        st_snapshot();st_stop();px_song_make(&st.song,id-ST_PRESET,lv_rand(0,65535));
        st.page=st.lane=0; st_screen(ST_MAIN);st_start();return;
    }
    switch (id) {
    case ST_PLAY:
        if (st.playing) st_stop(); else st_start();
        return;
    case ST_LOOP:
        st.loop=!st.loop;st.timing=0;
        if (st.playing) st_start();
        st_screen(st.screen);return;
    case ST_BACK: st_back(e);return;
    case ST_FILES:
        st_stop();st.replace=-1;
        for (int j=0;j<3;j++)
            if (!st_io || !st_io(j,&st.slots[j],false) || !px_song_valid(&st.slots[j])) st.slots[j].bpm=0;
        st_screen(ST_SONGS);return;
    case ST_MAKER: st_screen(ST_MAKE);return;
    case ST_TRACK_PANEL: st_screen(ST_MIX);return;
    case ST_SWITCH: st_screen(ST_SOUND);return;
    case ST_SHARE:
        if (!st_audible()) { st_note("Add a note or turn up a track");return; }
        st_stop();
        if (st.source>=0) st_target(st.source);else st_screen(ST_PICK);
        return;
    case ST_CHANGE: st_stop();st_screen(ST_PICK);return;
    case ST_COMMIT: st_send();return;
    case ST_UNDO:
    case ST_REDO: {
        if ((id==ST_UNDO && !st.pos) || (id==ST_REDO && st.pos>=st.size)) {
            st_note(id==ST_UNDO?"Nothing to undo":"Nothing to redo");return;
        }
        int index=id==ST_UNDO ? --st.pos : st.pos++;
        px_song_t swap=st.history[index];st.history[index]=st.song;st.song=swap;
        st.page=LV_MIN(st.page,st.song.steps/8-1);
        st_changed();st_screen(ST_MAIN);return;
    }
    case ST_SLOW: case ST_FAST:
        if ((st.song.bpm==60 && id==ST_SLOW) || (st.song.bpm==180 && id==ST_FAST)) return;
        st_snapshot();st.song.bpm=LV_CLAMP(60,st.song.bpm+(id==ST_FAST?4:-4),180);
        st_changed();return;
    default:break;
    }
    st_snapshot();
    int screen=ST_MIX;
    switch (id) {
    case ST_HOLD: t->gate=(t->gate+1)%3;break;
    case ST_VOLUME: t->level=(t->level+1)%5;break;
    case ST_REGISTER: t->octave=(t->octave+1)%3;break;
    case ST_KEY: st.song.key=(st.song.key+1)%12;break;
    case ST_SCALE: st.song.scale=(st.song.scale+1)%4;break;
    case ST_SWING: st.song.swing=(st.song.swing+1)%3;break;
    case ST_LENGTH: st.song.steps=st.song.steps%32+8;st.page=LV_MIN(st.page,st.song.steps/8-1);break;
    case ST_CLEAR: memset(t->cells,0,sizeof t->cells);screen=ST_MAIN;break;
    case ST_WIPE: for (int j=0;j<4;j++) memset(st.song.tracks[j].cells,0,16);screen=ST_MAIN;break;
    case ST_VARY: {
        px_song_vary(&st.song,st.lane,lv_rand(1,65535));
        /* A short page can share a motif with its predecessor. Always give
         * the composer at least one audible, editable change in that case. */
        if (!memcmp(t->cells,st.history[st.pos-1].tracks[st.lane].cells,st.song.steps/2)) {
            int i=st.page*8+lv_rand(0,7),v=px_cell(t,i);
            px_put_cell(t,i,st.lane==3 ? v^4 : 1+v%8);
        }
        screen=ST_MAIN;break;
    }
    case ST_COPY: {
        int to=(st.page+1)%4;
        memcpy(&t->cells[to*4],&t->cells[st.page*4],4);
        if (to*8>=st.song.steps) st.song.steps+=8;
        st.page=to;screen=ST_MAIN;break;
    }
    default:return;
    }
    st_changed();st_screen(screen);
}
static lv_obj_t *st_button(lv_obj_t *p,int id,const char *name,int x,int y,int w,int h,int style)
{
    lv_obj_t *o=button(p,-1,name,U(w),U(h),style,st_act,(void *)(intptr_t)id);
    int pic=-1;
    switch (id) {
    case ST_PLAY:pic=ST_ART_PLAY;break;
    case ST_LOOP:pic=ST_ART_LOOP;break;
    case ST_UNDO:pic=ST_ART_UNDO;break;
    case ST_SHARE:case ST_COMMIT:pic=ST_ART_SEND;break;
    case ST_FILES:pic=ST_ART_FILES;break;
    case ST_TRACK_PANEL:pic=ST_ART_MIX;break;
    case ST_MAKER:pic=ST_ART_WAND;break;
    case ST_SWITCH:pic=st_track()->instrument+(st.lane==3?8:0);break;
    default:
        if (id>=ST_PRESET && id<ST_PRESET+4) pic=ST_ART_PRESET+id-ST_PRESET;
        if (id>=ST_PATCH && id<ST_PATCH+8) pic=id-ST_PATCH+(st.lane==3?8:0);
    }
    if (pic>=0 && px_pack_ok()) {                          /* without the art pack the word stands alone, centred */
        int space=U(w-7)-text_w(name);
        int mul=LV_MIN(px_s,space/st_art_size(pic));
        if (mul>0) {
            lv_obj_t *artwork=st_art(o,pic,mul);
            lv_obj_move_to_index(artwork,0);
            if (id==ST_PLAY) st.play_icon=artwork;
        }
    }
    lv_obj_set_pos(o,U(x),U(y));
    return o;
}
static lv_obj_t *st_text(lv_obj_t *p,const char *s,int x,int y)
{
    lv_obj_t *o=label(p,s);
    lv_obj_align(o,LV_ALIGN_TOP_MID,U(x-120),U(y));
    return o;
}
static void st_draw(lv_event_t *e)
{
    lv_layer_t *l=lv_event_get_layer(e);
    lv_obj_t *obj=lv_event_get_target_obj(e);
    lv_area_t a;lv_obj_get_coords(obj,&a);
    int ox=a.x1,oy=a.y1;
#define ST_RECT(x,y,w,h,c) px_fill(l,ox+U(x),oy+U(y),ox+U((x)+(w))-1,oy+U((y)+(h))-1,c)
    if (obj==st.overview) {
        for (int page=0;page<4;page++) {
            bool active=page==st.page;
            int x=page*58;
            ST_RECT(x,0,56,31,active?PX_BLACK:PX_LIGHT);
            ST_RECT(x+1,1,54,29,active?PX_BLACK:PX_WHITE);
            for (int k=0;k<8;k++) {
                int i=page*8+k;
                for (int j=0;j<4;j++) {
                    const px_track_t *t=st.song.tracks+j;
                    if (i<st.song.steps && t->level && px_cell(t,i))
                        ST_RECT(x+5+k*6,4+j*5,4,3,active?PX_WHITE:PX_BLACK);
                }
            }
            if (8*page>=st.song.steps) ST_RECT(x+21,14,14,2,PX_LIGHT);
            if (st.playing && st.beat/2==page && st.beat>=0)
                ST_RECT(x+4+(st.beat%2)*24,26,23,3,active?PX_WHITE:PX_BLACK);
        }
    } else {
        int rows=st.lane==3?4:8, height=160/rows;
        ST_RECT(0,0,201,161,PX_BLACK);
        for (int col=0;col<8;col++) {
            int v=px_cell(st_track(),st.page*8+col);
            for (int j=0;j<rows;j++) {
                int x=col*25,y=(rows-1-j)*height;
                bool on=rows==4 ? (v&(1<<j))!=0 : v==j+1;
                ST_RECT(x+1,y+1,24,height-1,PX_WHITE);
                if (col==4) ST_RECT(x,y,2,height,PX_BLACK);
                if (on) {
                    lv_area_t note={ox+U(x+3),oy+U(y+3),ox+U(x+23)-1,oy+U(y+height-2)-1};
                    px_rrect(l,&note,2,PX_BLACK);
                    ST_RECT(x+6,y+5,9,1,PX_LIGHT);
                } else if (col%4==0) ST_RECT(x+12,y+height/2,2,2,PX_DARK);
            }
        }
    }
#undef ST_RECT
}
static void st_grid_tap(lv_event_t *e)
{
    lv_indev_t *in=lv_indev_active();
    if (!in) return;
    lv_obj_t *o=lv_event_get_target_obj(e);
    lv_point_t p;lv_area_t a;
    lv_indev_get_point(in,&p);lv_obj_get_coords(o,&a);
    int x=(p.x-a.x1)/px_s,y=(p.y-a.y1)/px_s;
    if (o==st.overview) {
        int page=LV_CLAMP(0,x/58,3);
        if (page>=st.song.steps/8) { st_snapshot();st.song.steps=(page+1)*8;st_changed(); }
        st.page=page;
        lv_obj_invalidate(st.overview);lv_obj_invalidate(st.grid);
        st_note("Tap a square to add or remove");
        return;
    }
    int col=LV_CLAMP(0,x/25,7),i=st.page*8+col;
    int rows=st.lane==3?4:8;
    int key=rows-1-LV_CLAMP(0,y*rows/160,rows-1);
    int old=px_cell(st_track(),i);
    int next=rows==4 ? old^(1<<key) : old==key+1?0:key+1;
    st_snapshot();px_put_cell(st_track(),i,next);
    if (st.playing) st_start(); else if (next) st_audition(rows==4 ? (next & (1<<key)) : next);
    lv_obj_invalidate(st.overview);
    a.x1+=U(col*25);a.x2=a.x1+U(25);
    lv_obj_invalidate_area(o,&a);
    if (!st_track()->level) st_note("Muted track. Open Mix for volume.");
    else if (!st.playing) st_note(st_enabled()?"Tap a square to add or remove":"Sound off. Enable effects to listen.");
}
static lv_obj_t *st_canvas(lv_obj_t *p,int x,int y,int w,int h)
{
    lv_obj_t *o=plain(p);
    lv_obj_set_pos(o,U(x),U(y));lv_obj_set_size(o,U(w),U(h));
    lv_obj_set_clickable(o,true);
    lv_obj_add_event_cb(o,st_draw,LV_EVENT_DRAW_MAIN,NULL);
    lv_obj_add_event_cb(o,st_grid_tap,LV_EVENT_CLICKED,NULL);
    return o;
}
static void st_transport(lv_obj_t *p)
{
    lv_obj_t *play=st_button(p,ST_PLAY,"Play",5,5,48,31,BTN_MAIN);
    st.play=lv_obj_get_child(play,-1);
    st_button(p,ST_LOOP,"Loop",56,5,54,31,st.loop?BTN_MAIN:BTN_OUTLINE);
    st_button(p,ST_UNDO,"Undo",113,5,56,31,BTN_OUTLINE);
    st_button(p,ST_SHARE,px_tr(S_SEND),172,5,63,31,BTN_OUTLINE);
    st_labels();
}
static void st_tabs(lv_obj_t *p,int y)
{
    for (int j=0;j<4;j++) {
        char s[20];
        snprintf(s,sizeof s,"%s%s",lane_names[j],st.song.tracks[j].level?"":" x");
        st_button(p,ST_LANE+j,s,4+58*j,y,56,26,j==st.lane?BTN_MAIN:BTN_FLAT);
    }
}
static void st_editor(lv_obj_t *p)
{
    st_transport(p);
    st.overview=st_canvas(p,5,41,230,31);
    st_tabs(p,77);
    st.grid=st_canvas(p,34,108,201,161);
    int rows=st.lane==3?4:8;
    for (int i=0;i<rows;i++) {
        static const char *const drums[]={"Kick","Snr","Hat","Rim"};
        const char *name=rows==4 ? drums[i] : key_names[px_song_pitch(&st.song,i+1)%12];
        st_text(p,name,17,108+(rows-1-i)*160/rows+80/rows-7);
    }
    st_button(p,ST_SWITCH,st_name(),5,275,76,29,BTN_OUTLINE);
    st_button(p,ST_SLOW,"-",85,275,34,29,BTN_OUTLINE);
    st.bpm=st_text(p,"",157,282);
    st_button(p,ST_FAST,"+",201,275,34,29,BTN_OUTLINE);
    st_labels();
    st.hint=st_text(p,st_enabled()?"Tap a square to add or remove":"Sound off. Enable effects to listen.",120,313);
    st_button(p,ST_TRACK_PANEL,"Mix",5,339,54,35,BTN_OUTLINE);
    st_button(p,ST_FILES,"Songs",62,339,68,35,BTN_OUTLINE);
    st_button(p,ST_MAKER,"Generate",133,339,102,35,BTN_MAIN);
}
static void st_mixer(lv_obj_t *p)
{
    st_transport(p);
    st_tabs(p,44);
    px_track_t *t=st_track();
    char buf[40];
    st_button(p,ST_SWITCH,st_name(),6,81,112,34,BTN_OUTLINE);
    if (t->level) snprintf(buf,sizeof buf,"Volume  %d/4",t->level);
    else snprintf(buf,sizeof buf,"Muted");
    st_button(p,ST_VOLUME,buf,122,81,112,34,BTN_OUTLINE);
    if (st.lane==3) {
        st_text(p,"Stack drum hits in one column",120,131);
    } else {
        const char *const registers[]={"Low","Mid","High"}, *const gates[]={"Short","Two","Four"};
        snprintf(buf,sizeof buf,"Pitch  %s",registers[t->octave]);
        st_button(p,ST_REGISTER,buf,6,121,112,34,BTN_OUTLINE);
        snprintf(buf,sizeof buf,"Hold  %s",gates[t->gate]);
        st_button(p,ST_HOLD,buf,122,121,112,34,BTN_OUTLINE);
    }
    st_text(p,"Whole song",120,169);
    snprintf(buf,sizeof buf,"Key  %s",key_names[st.song.key]);
    st_button(p,ST_KEY,buf,6,193,112,34,BTN_OUTLINE);
    st_button(p,ST_SCALE,scales[st.song.scale],122,193,112,34,BTN_OUTLINE);
    snprintf(buf,sizeof buf,"Swing  %d%%",15*st.song.swing);
    st_button(p,ST_SWING,buf,6,233,112,34,BTN_OUTLINE);
    snprintf(buf,sizeof buf,"%d steps",st.song.steps);
    st_button(p,ST_LENGTH,buf,122,233,112,34,BTN_OUTLINE);
    st.hint=st_text(p,"Tap any setting to change it",120,287);
    st_button(p,ST_BACK,"Done",6,331,228,39,BTN_MAIN);
}
static void st_sound_picker(lv_obj_t *p)
{
    st_text(p,lane_names[st.lane],120,12);
    st_text(p,st.lane==3?"Choose a drum kit":"Choose an instrument",120,33);
    for (int i=0;i<(st.lane==3?3:PX_VOICES);i++) {
        const char *name=st.lane==3?kits[i]:sounds[i];
        st_button(p,ST_PATCH+i,name,6+i%2*116,67+i/2*55,112,48,
                               i==st_track()->instrument?BTN_MAIN:BTN_OUTLINE);

    }
    st_button(p,ST_BACK,px_tr(S_CANCEL),6,330,228,40,BTN_OUTLINE);
}
static void st_generate(lv_obj_t *p)
{
    st_text(p,"Generate a new song",120,13);
    st_text(p,"Choose a feel, then make it yours.",120,34);
    for (int j=0;j<4;j++)
        st_button(p,ST_PRESET+j,presets[j],5+116*(j%2),62+48*(j/2),113,43,BTN_OUTLINE);
    char buf[32];
    snprintf(buf,sizeof buf,"Edit the %s track",lane_names[st.lane]);
    st_text(p,buf,120,172);
    st_button(p,ST_VARY,"Vary",5,195,69,35,BTN_OUTLINE);
    st_button(p,ST_COPY,"Copy next",77,195,87,35,BTN_OUTLINE);
    st_button(p,ST_CLEAR,"Clear",167,195,68,35,BTN_OUTLINE);
    st_button(p,ST_WIPE,"Start blank",5,252,112,34,BTN_OUTLINE);
    st_button(p,ST_REDO,"Redo",122,252,113,34,BTN_OUTLINE);
    st.hint=st_text(p,"Undo brings back your last edit",120,301);
    st_button(p,ST_BACK,px_tr(S_CANCEL),5,334,230,36,BTN_MAIN);
}
static const char *st_room_type(int kind)
{
    return kind==PX_ROOM_DIRECT?"Direct chat":kind==PX_ROOM_GROUP?"Group":"Public room";
}
static void st_library(lv_obj_t *p)
{
    st_text(p,"My songs",120,10);
    st.hint=st_text(p,"Saved on this birb",120,30);
    for (int j=0;j<3;j++) {
        px_song_t *s=&st.slots[j];
        char line[64];
        if (s->bpm) snprintf(line,sizeof line,"%c   /   %s %s   /   %d BPM   /   %d steps",'A'+j,
                             key_names[s->key],scales[s->scale],s->bpm,s->steps);
        else snprintf(line,sizeof line,"%c   /   Empty",'A'+j);
        int y=62+88*j;
        st_text(p,line,120,y);
        if (st.replace==j) {
            st_button(p,ST_FILES,px_tr(S_CANCEL),7,y+24,107,35,BTN_OUTLINE);
            st_button(p,ST_REPLACE,"Replace?",119,y+24,114,35,BTN_MAIN);
        } else {
            if (s->bpm) st_button(p,ST_LOAD+j,"Open",7,y+24,107,35,BTN_OUTLINE);
            snprintf(line,sizeof line,"Save to %c",'A'+j);
            st_button(p,ST_SAVE+j,line,s->bpm?119:7,y+24,s->bpm?114:226,35,BTN_OUTLINE);
        }
    }
    st_button(p,ST_BACK,"Done",7,332,226,38,BTN_MAIN);
}
static void st_confirm(lv_obj_t *p)
{
    st_text(p,"Send your song to",120,22);
    lv_obj_t *panel=box(p,K_BUBBLE,NULL);
    lv_obj_set_pos(panel,U(9),U(55));lv_obj_set_size(panel,U(222),U(154));
    st.performer=st_art(panel,ST_MAESTRO,2*px_s);
    lv_obj_center(st.performer);
    lv_obj_t *recipient=label(panel,st.recipient);
    fit_line(recipient,U(201));
    lv_obj_align(recipient,LV_ALIGN_TOP_MID,0,U(12));
    lv_obj_align(label(panel,st_room_type(st.kind)),LV_ALIGN_BOTTOM_MID,0,-U(15));
    char buf[56];
    snprintf(buf,sizeof buf,"%d steps   /   %d BPM   /   %s %s",st.song.steps,st.song.bpm,key_names[st.song.key],scales[st.song.scale]);
    st_text(p,buf,120,224);
    st.hint=st_text(p,"Older birbs hear a simple melody",120,248);
    st.play=lv_obj_get_child(st_button(p,ST_PLAY,"Play",7,277,82,33,BTN_OUTLINE),-1);
    st_button(p,ST_CHANGE,"Change chat",93,277,140,33,BTN_OUTLINE);
    st_button(p,ST_BACK,px_tr(S_CANCEL),7,333,110,37,BTN_OUTLINE);
    st_button(p,ST_COMMIT,px_tr(S_SEND),121,333,112,37,BTN_MAIN);
}
static void st_leave(lv_event_t *e)
{
    (void)e;
    if (ui.play==PLAY_STUDIO) return;
    st.play=st.bpm=st.overview=st.grid=st.play_icon=st.performer=st.hint=NULL;
    if (st.clock) st_stop();
}
static void st_render(void)
{
    st.performer=st.play_icon=NULL;
    st.overview=st.grid=st.play=st.bpm=st.hint=NULL;
    ui.pad_img=ui.pad_text=ui.field_label=ui.tune_strip=ui.ink_left=NULL;
    lv_obj_clean(ui.body);
    topbar("Studio",PIXEON_MUSIC_NOTE,st_back,NULL);
    if (st.screen==ST_PICK) {
        px_model_t *m=px_model();
        lv_obj_t *list=scroll_list(ui.body,0,lv_obj_get_height(ui.body));
        lv_obj_update_layout(list);
        lv_obj_t *g=group(list,m->room_count?"Choose a chat":"No chats yet");
        for (int n=0;n<2*m->room_count;n++) {
            int i=n%m->room_count;
            px_room_t *r=m->rooms+i;
            if ((r->kind==PX_ROOM_DIRECT)!=(n<m->room_count)) continue;
            lv_obj_t *left;
            row(g,&left,r->name,st_room_type(r->kind),st_act,(void *)(intptr_t)(ST_ROOM+i));
            lv_obj_center(r->kind==PX_ROOM_DIRECT ? face(left,room_portrait(r))
                          : icon(left,r->kind==PX_ROOM_GROUP?PIXEON_ICON_PRIVATE_GROUP:PIXEON_ICON_PUBLIC_ROOM));
        }
        return;
    }
    lv_obj_t *p=plain(ui.body);
    lv_obj_set_size(p,U(240),U(382));lv_obj_center(p);
    lv_obj_add_event_cb(p,st_leave,LV_EVENT_DELETE,NULL);
    switch (st.screen) {
    case ST_SONGS:st_library(p);break;
    case ST_MIX:st_mixer(p);break;
    case ST_MAKE:st_generate(p);break;
    case ST_CONFIRM:st_confirm(p);break;
    case ST_SOUND:st_sound_picker(p);break;
    default:st_editor(p);break;
    }
}
void px_ui_show_studio(int room_index)
{
    if (ui.prof->role!=PX_ROLE_HANDHELD) return;
    if (st.clock) st_stop();
    else if (on_studio) on_studio(NULL,false);
    if (!st.song.bpm) px_song_make(&st.song,0,91);
    st.source=room_index;
    st.committing=false;
    st.playing=false;
    st.screen=ST_MAIN;
    if (ui.room!=-1 && on_open) on_open(-1);
    ui.room=-1; ui.join=false; ui.play=PLAY_STUDIO;
    drop_overlay();
    st_render();
}
static void st_enter(void *unused)
{
    (void)unused;
    px_ui_show_studio(ui.room);
}
static void st_open(lv_event_t *e)
{
    (void)e;lv_async_call(st_enter,NULL);
}
static void st_remix(lv_event_t *e)
{
    const px_card_t *c=lv_event_get_user_data(e);
    if (!px_song_valid(&c->song)) return;
    if (on_studio) on_studio(NULL,false);
    if (st.song.bpm) st_snapshot();
    st.song=c->song;st.page=st.lane=0;
    st_open(e);
}
