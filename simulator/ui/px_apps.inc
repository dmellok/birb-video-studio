/* The launcher never changes height when a game arrives. Its only live
 * element is the inbox count. Game slots can move between input events. */
enum { INVITES, PLAYING, FINISHED };
static int game_bucket(const px_game_t *g)
{
    if (g->state==PX_PLAY_INVITED) return INVITES;
    return g->state==PX_PLAY_OVER?FINISHED:PLAYING;
}
static void inbox_cb(lv_event_t *e)
{
    ui.inbox=true;
    ui.invite_session=0;
    ui.inbox_tab=(intptr_t)lv_event_get_user_data(e);
    go_home(PX_TAB_PLAY);
}
static void inbox_back(lv_event_t *e)
{
    (void)e;
    if(ui.invite_session) ui.invite_session=0;
    else if(ui.inbox_tab)ui.inbox_tab=0;
    else ui.inbox=false;
    go_home(PX_TAB_PLAY);
}
static void later_cb(lv_event_t *e)
{
    uint32_t id=(uint32_t)(uintptr_t)lv_event_get_user_data(e);
    px_model_t *m=px_model();
    for(int i=0;i<m->game_count;i++) {
        px_game_t *g=&m->games[i];
        if(g->session==id && g->state==PX_PLAY_INVITED) g->fresh=false;
    }
    ui.invite_session=0;
    ui.inbox=false;
    go_home(PX_TAB_PLAY);
}
static lv_obj_t *apps_panel(lv_obj_t *list, int h)
{
    lv_obj_t *p=plain(list);
    lv_obj_set_size(p,ui.W,h);
    return p;
}
static void inbox_detail(lv_obj_t *list,const px_game_t *g)
{
    int h=lv_obj_get_height(list);
    lv_obj_t *p=apps_panel(list,h);
    void *session=(void*)(uintptr_t)g->session;
    const uint8_t *outfit=plain_bird;
    px_model_t *m=px_model();
    for(int j=0;j<m->peer_count;j++)
        if(!strcmp(m->peers[j].name,g->other)) outfit=peer_portrait(&m->peers[j]);
    lv_obj_t *bird=face(p,outfit);
    lv_obj_set_size(bird,U(64),U(64));
    lv_obj_align(bird,LV_ALIGN_TOP_MID,-U(27),U(20));
    lv_obj_align(art(p,game_picture(g->kind),0,px_s),LV_ALIGN_TOP_MID,U(40),U(36));
    char buf[112];
    lv_obj_t *who=label(p,game_line(g,buf,sizeof buf));
    fit_line(who,ui.W-U(24));
    lv_obj_align(who,LV_ALIGN_TOP_MID,0,U(98));
    lv_obj_t *title=label(p,px_game_title(g->kind));
    title_style(title,ui.W-U(24),true);
    lv_obj_set_style_text_align(title,LV_TEXT_ALIGN_CENTER,0);
    lv_obj_align(title,LV_ALIGN_TOP_MID,0,U(124));
    lv_obj_t *room=label(p,room_title(&m->rooms[g->room]));
    fit_line(room,ui.W-U(26));
    lv_obj_align(room,LV_ALIGN_TOP_MID,0,U(151));
    const int keys[]={S_JOIN_GAME,S_LATER,S_DECLINE};
    lv_event_cb_t actions[]={game_join_cb,later_cb,game_decline_cb};
    for(int j=0;j<3;j++) {
        lv_obj_t *o=button(p,-1,px_tr(keys[j]),ui.W-U(24),U(49),
                           j==0?BTN_MAIN:j==1?BTN_OUTLINE:BTN_FLAT,actions[j],session);
        lv_obj_set_style_text_font(o,px_heading(false),0);
        lv_obj_align(o,LV_ALIGN_BOTTOM_MID,0,-U(118-57*j));
    }
}
static void build_inbox(lv_obj_t *list)
{
    px_model_t *m=px_model();
    if(ui.invite_session) {
        for(int i=0;i<m->game_count;i++) {
            const px_game_t *g=&m->games[i];
            if(g->session==ui.invite_session && g->state==PX_PLAY_INVITED){
                inbox_detail(list,g);
                return;
            }
        }
        ui.invite_session=0;
    }
    bool any=false;
    for(int section=ui.inbox_tab?FINISHED:INVITES;section<=(ui.inbox_tab?FINISHED:PLAYING);section++){
        lv_obj_t *group=NULL;
        for(int i=0;i<m->game_count;i++){
            px_game_t *g=&m->games[i];
            if(game_bucket(g)!=section)continue;
            if(!group){
                heading(list,px_tr(section==INVITES?S_INVITES:section==PLAYING?S_PLAYING:S_FINISHED));
                group=card(list);
            }
            any=true;
            char text[128],state[80];
            const char *line=game_line(g,state,sizeof state);
            const char *who=g->other[0]?g->other:room_title(&m->rooms[g->room]);
            if(section==INVITES && !g->fresh) snprintf(text,sizeof text,"%s / %s",who,px_tr(S_LATER));
            else if(strstr(line,who)) snprintf(text,sizeof text,"%s",line);
            else snprintf(text,sizeof text,"%s / %s",who,line);
            lv_obj_t *left;
            lv_obj_t *r=row(group,&left,px_game_title(g->kind),text,game_cb,(void *)(uintptr_t)g->session);
            lv_obj_center(art(left,game_picture(g->kind),0,px_s));
            lv_obj_align(icon(r,game_calls(g)?PIXEON_ICON_UNREAD_DOT:PIXEON_ICON_NEXT_ROOM),LV_ALIGN_RIGHT_MID,-U(10),0);
        }
    }
    if(!any){
        lv_obj_t *p=apps_panel(list,U(178));
        lv_obj_align(art(p,PIXEON_SENDING,2,px_s*3),LV_ALIGN_TOP_MID,0,U(22));
        lv_obj_align(label(p,px_tr(S_CAUGHT_UP)),LV_ALIGN_TOP_MID,0,U(134));
    }
    lv_obj_update_layout(list);
    lv_obj_t *last=lv_obj_get_child(list,-1);
    int free_h=lv_obj_get_height(list)-lv_obj_get_y(last)-lv_obj_get_height(last);
    lv_obj_t *footer=apps_panel(list,LV_MAX(U(48),free_h));
    lv_obj_t *o=button(footer,-1,px_tr(ui.inbox_tab?S_INBOX:S_FINISHED),ui.W-U(16),U(46),BTN_FLAT,inbox_cb,(void*)(intptr_t)!ui.inbox_tab);
    lv_obj_align(o,LV_ALIGN_BOTTOM_MID,0,0);
    lv_obj_set_flex_flow(o,LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(o,LV_FLEX_ALIGN_SPACE_BETWEEN,LV_FLEX_ALIGN_CENTER,LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_text_font(o,px_heading(false),0);
    icon(o,PIXEON_ICON_NEXT_ROOM);
    lv_obj_align(bar_line(footer,ui.W-U(16),U(1)),LV_ALIGN_BOTTOM_MID,0,-U(46));
}
/* The displayed captions are short. The full, localised action names remain
 * stable for Film desk, scripted taps and screen readers. */
enum { APP_GUIDE=13, APP_RECORDS, APP_SCORES, APP_INBOX, APP_DICE, APP_PROFILE, APP_NESTS };
static const int game_order[]={PX_GAME_CHESS,PX_GAME_SONAR,PX_GAME_REVERSI,
    PX_GAME_FOUR,PX_GAME_TRIO,PX_GAME_BOXES,PX_GAME_PAIRS,PX_GAME_QUILT,PX_GAME_DUET};
static const char *const tile_names[][6]={
    {"Chess","Ajedrez","Échecs","Schach","Xadrez","国际象棋"},
    {"Sonar","Sonar","Sonar","Sonar","Sonar","声呐"},
    {"Reversi","Reversi","Reversi","Reversi","Reversi","黑白棋"},
    {"Four","Cuatro","Quatre","Vier","Quatro","四子棋"},
    {"XO","XO","XO","XO","XO","XO"},
    {"Boxes","Cajas","Carrés","Kästen","Caixas","方格"},
    {"Pairs","Pares","Paires","Paare","Pares","配对"},
    {"Quilt","Mosaico","Mosaïque","Mosaik","Mosaico","拼布"},
    {"Duet","Dúo","Duo","Duett","Dueto","合奏"},
    {"Studio","Studio","Studio","Studio","Studio","录音室"},
    {"Flipbook","Folios","Folios","Flipbook","Flipbook","动画"},
    {"Draw","Dibujo","Dessin","Malen","Desenho","画板"},
    {"Fishing","Pesca","Pêche","Angeln","Pesca","钓鱼"},
    {"Guide","Guía","Guide","Führer","Guia","图鉴"},
    {"Records","Récords","Records","Rekorde","Recordes","纪录"},
    {"Scores","Marcas","Scores","Punkte","Marcas","排行"},
    {"Inbox","Buzón","Boîte","Post","Caixa","收件箱"},
    {"Dice","Dados","Dé","Würfel","Dados","骰子"},
    {"My Birb","Mi Birb","Mon Birb","Mein Birb","Meu Birb","我的小鸟"},
    {"Big City","Big City","Big City","Big City","Big City","大都市"}
};
static void fish_shortcut(lv_event_t *e)
{
    int page=(intptr_t)lv_event_get_user_data(e);
    fld_open(0,-1);
    fd.page=page;
    fd.guide_at=fd.board=0;
    fd.favourites=false;
    fld_refresh();
}
static void nests_shortcut(lv_event_t *e)
{
    (void)e;
    ui.focus_nests=true;
    go_home(PX_TAB_PEOPLE);
}
/* App indices are persisted. Keep these IDs stable when rearranging tiles. */
enum { APP_COUNT=sizeof tile_names/sizeof tile_names[0] };
_Static_assert(APP_COUNT==20 && APP_NESTS+1==APP_COUNT,"Check launcher slots and saved bits");
#define APP_MASK ((1u<<APP_COUNT)-1u)

static lv_obj_t *app_picture(lv_obj_t *o,int i,int id,int frame,int mul)
{
    if(i==9)return st_art(o,ST_MAESTRO,px_s);
    if(i==APP_PROFILE)return large_face(o,px_model()->outfit);
    if(i==APP_NESTS)return launcher_icon(o,ICON_CITY);
    if(i==APP_GUIDE)return launcher_icon(o,ICON_BOOK);
    if(i==APP_COUNT)return launcher_icon(o,ICON_HIDDEN);
    return art(o,id,frame,mul);
}

static void app_edit_back(lv_event_t *e)
{
    (void)e;
    ui.app_edit=0;
    go_home(PX_TAB_PLAY);
}
static void app_edit_open(lv_event_t *e)
{
    int i=(intptr_t)lv_event_get_user_data(e);
    if(i!=APP_COUNT && lv_indev_active())lv_indev_wait_release(lv_indev_active());
    ui.app_edit=i==APP_COUNT?-1:i+1;
    go_home(PX_TAB_PLAY);
}
static void app_visibility(lv_event_t *e)
{
    int i=(intptr_t)lv_event_get_user_data(e);
    px_model_t *m=px_model();
    if(ui.app_edit<0) m->hidden_apps&=~(1u<<i);
    else if(ui.app_edit==i+1) m->hidden_apps|=1u<<i;
    if(ui.app_edit>0 || !(m->hidden_apps&APP_MASK))ui.app_edit=0;
    go_home(PX_TAB_PLAY);
}
static void hide_prompt(lv_obj_t *p,int i,int id,int frame,int mul)
{
    lv_obj_align(app_picture(p,i,id,frame,mul),LV_ALIGN_TOP_MID,0,U(25));
    lv_obj_t *title=label(p,tile_names[i][px_lang()]);
    title_style(title,ui.W-U(20),true);
    lv_obj_set_style_text_align(title,LV_TEXT_ALIGN_CENTER,0);
    lv_obj_align(title,LV_ALIGN_TOP_MID,0,U(70));
    lv_obj_t *hint=label(p,px_tr(S_APP_HIDE_HINT));
    lv_obj_set_width(hint,ui.W-U(36));
    lv_label_set_long_mode(hint,LV_LABEL_LONG_MODE_WRAP);
    lv_obj_set_style_text_align(hint,LV_TEXT_ALIGN_CENTER,0);
    lv_obj_align(hint,LV_ALIGN_TOP_MID,0,U(106));
    lv_obj_t *yes=button(p,-1,px_tr(S_APP_HIDE),ui.W-U(28),U(46),BTN_MAIN,app_visibility,(void*)(intptr_t)i);
    lv_obj_t *no=button(p,-1,px_tr(S_CANCEL),ui.W-U(28),U(46),BTN_OUTLINE,app_edit_back,NULL);
    lv_obj_set_style_text_font(yes,px_heading(false),0);
    lv_obj_set_style_text_font(no,px_heading(false),0);
    lv_obj_align(yes,LV_ALIGN_BOTTOM_MID,0,-U(65));
    lv_obj_align(no,LV_ALIGN_BOTTOM_MID,0,-U(12));
}
static void build_play(lv_obj_t *list)
{
    if(ui.inbox){build_inbox(list);return;}
    int h=lv_obj_get_height(list);
    lv_obj_t *p=apps_panel(list,h);
    int calls=0;
    for(int i=0;i<px_model()->game_count;i++){
        const px_game_t *g=&px_model()->games[i];
        calls+=g->state==PX_PLAY_INVITED && g->fresh;
    }
    uint32_t hidden=px_model()->hidden_apps&APP_MASK;
    bool restore=ui.app_edit<0;
    int next=0;
    for(int i=0;i<=APP_COUNT;i++){
        bool folder=i==APP_COUNT;
        if(ui.app_edit>0){
            if(i!=ui.app_edit-1)continue;
        }else if(folder){
            if(restore || !hidden)continue;
        }else{
            bool is_hidden=(hidden&(1u<<i))!=0;
            if(is_hidden!=restore)continue;
        }
        int pos=folder?APP_COUNT-1:next++;
        int col=pos%4,r=pos/4,x=ui.W*col/4,y=h*r/5,w=ui.W*(col+1)/4-x,height=h*(r+1)/5-y;
        lv_event_cb_t cb=pick_cb;
        int arg=0,id=-1,slot=-1,frame=0,mul=px_s;
        const char *name=folder?px_tr(S_APP_HIDDEN):tile_names[i][px_lang()], *action=name;
        if(i<9) {
            arg=game_order[i];id=game_picture(arg);action=px_game_title(arg);
            if(arg==PX_GAME_FOUR)slot=0;
        } else switch(i) {
        case 9:cb=st_open;slot=6;action="Studio";break;
        case 10:cb=fld_enter;arg=3;id=PIXEON_FIELD_PLAYER+3;slot=9;action=T("Flipbook");break;
        case 11:cb=whiteboard_cb;id=PIXEON_TOOL_WHITEBOARD;slot=4;action=px_tr(S_WHITEBOARD);break;
        case 12:cb=fld_enter;id=PIXEON_FIELD_PLAYER;slot=1;action=T("Fishing");break;
        case APP_GUIDE:cb=fish_shortcut;arg=F_FISH_GUIDE;action=T("Field Guide");break;
        case APP_RECORDS:cb=fish_shortcut;arg=F_RECORD;id=PIXEON_STAR;action=T("Records");break;
        case APP_SCORES:cb=fish_shortcut;arg=F_BOARD;id=PIXEON_TOOL_SCORES;action=T("Chat scores");break;
        case APP_INBOX:cb=inbox_cb;id=PIXEON_ICON_INVITE;frame=PX_ART_SMALL;mul=px_s*2;action=px_tr(S_INBOX);break;
        case APP_DICE:cb=dice_cb;id=PIXEON_TOOL_DICE;slot=3;action=px_tr(S_DICE);break;
        case APP_PROFILE:cb=menu_open;arg=S_MY_BIRB;action=px_tr(S_MY_BIRB);break;
        case APP_NESTS:cb=bc_launch;action="Big City";break;
        }
        if(ui.app_edit>0){hide_prompt(p,i,id,frame,mul);return;}
        lv_obj_t *o=button(p,-1,NULL,w,height,BTN_FLAT,NULL,NULL);
        ((box_t*)lv_obj_get_user_data(o))->action=action;
        lv_obj_set_pos(o,x,y);
        lv_obj_set_layout(o,LV_LAYOUT_NONE);
        void *index=(void*)(intptr_t)i;
        if(folder)lv_obj_add_event_cb(o,app_edit_open,LV_EVENT_CLICKED,index);
        else if(restore)lv_obj_add_event_cb(o,app_visibility,LV_EVENT_CLICKED,index);
        else{
            lv_obj_add_event_cb(o,app_edit_open,LV_EVENT_LONG_PRESSED,index);
            if(slot>=0)lv_obj_add_event_cb(o,launch_cb,LV_EVENT_SHORT_CLICKED,(void*)(uintptr_t)slot);
            lv_obj_add_event_cb(o,cb,LV_EVENT_SHORT_CLICKED,(void*)(intptr_t)arg);
        }
        lv_obj_t *pic=app_picture(o,i,id,frame,mul);
        lv_obj_align(pic,LV_ALIGN_CENTER,0,-U(8));
        lv_obj_t *caption=label(o,name);
        strong(caption);
        lv_obj_set_width(caption,w-U(2));
        lv_obj_set_height(caption,px_font_strong()->line_height);
        lv_label_set_long_mode(caption,LV_LABEL_LONG_MODE_DOTS);
        lv_obj_set_style_text_align(caption,LV_TEXT_ALIGN_CENTER,0);
        lv_obj_align(caption,LV_ALIGN_CENTER,0,U(18));
        if(restore || (i==APP_INBOX && calls)){
            lv_obj_t *badge=bar_line(o,U(18),U(18));
            lv_obj_align(badge,LV_ALIGN_CENTER,U(16),-U(19));
            lv_obj_t *n=label(badge,"");
            lv_obj_set_style_text_color(n,PX_WHITE,0);
            strong(n);
            if(restore)lv_label_set_text(n,"+");
            else lv_label_set_text_fmt(n,"%d",calls);
            lv_obj_center(n);
        }
    }
}
