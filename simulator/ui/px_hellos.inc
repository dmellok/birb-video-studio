/* Small gestures travel as ordinary direct cards. One 68 x 32 scene plays
 * locally. Clothes are drawing choices, independent of keys and contact identity. */
enum { HELLO_TAB=3, HELLO_EFFECT=-2 };
static bool hello_picker(void)
{
    return ui.room>=0 && ui.room<px_model()->room_count &&
           px_model()->rooms[ui.room].kind==PX_ROOM_DIRECT && !px_model()->rooms[ui.room].nest_direct &&
           ui.compose==PX_COMPOSE_EMOJI && ui.emoji_tab==HELLO_TAB;
}

static void hello_stamp(lv_layer_t *l,int x,int y,int s,const char *const *rows)
{
    const lv_color_t ink[]={PX_BLACK,PX_DARK,PX_LIGHT,PX_WHITE};
    for (int r=0;rows[r];r++)
        for (int c=0;rows[r][c];) {
            char ch=rows[r][c];
            int end=c+1;
            while (rows[r][end]==ch) end++;
            if (ch!='.') px_fill(l,x+c*s,y+r*s,x+end*s-1,y+(r+1)*s-1,
                ink[ch=='#'?0:ch=='g'?1:ch=='l'?2:3]);
            c=end;
        }
}

static const char *const hello_burst[]={".#..#","#..#.",".....","..###",".....","#..#.",".#..#",NULL};
static void hello_draw(lv_event_t *e)
{
    lv_obj_t *o=lv_event_get_target_obj(e);
    box_t *b=lv_obj_get_user_data(o);
    lv_layer_t *l=lv_event_get_layer(e);
    lv_area_t a;
    lv_obj_get_coords(o,&a);
    int s=b->mul, f=o==motion.obj ? motion.cuts[motion.step].frame : 4;
    int x=a.x1,y=a.y1, left=3,right=49,up=0;
    static const char *const glass[]={"..##.##","..#w#w#","..#w#w#","..#www#","..#www#","..#wwl#","..#wlw#","..#lww#","..#wwl#","..#wlw#","..#lww#","..#www#","..#www#","..#www#","..#www#","..#www#","..#www#","..#www#","..#www#","..#####",NULL};
    static const char *const plane[]={"...........###","........###w#",".....###www#","..###www#w#","##wwww##ww#",".####glww#","....#g#wl#","....##.##","....#","",NULL};
    static const char *const bread[]={"..######",".#wwwwwg#","#wwww#ww#","#w#wwwwg#",".#wwwwl#",".#wlwlg#",".#lglgg#",".#######",NULL};
    static const char *const duck[]={"..####",".#wwww#",".#ww#w##.",".#wwwwgg#","..#www##","#.#www#","#w#www#","#wwllww#","#wgggww#",".#wwll#","..####",NULL};
    static const char *const snow[]={"..####",".#wwww#","#wwwwww#","#wwwwwl#","#wwwlwl#","#wwlllg#",".#llgg#","..####",NULL};
    static const char *const letter[]={"###########","#w#wwwww#w#","#ww#www#ww#","#www###www#","#ww#www#ww#","#w#wwwww#w#","###########",NULL};
    static const int arc[]={10,4,1,5,11}, pos[]={16,23,31,39,28};
    int px=pos[f], py=arc[f];
    if (b->icon==PX_HELLO_KNOCK) {
        left=(int[]){8,14,9,14,12}[f];
        hello_stamp(l,x+31*s,y+8*s,s,glass);
        if (f==1 || f>=3) hello_stamp(l,x+23*s,y+8*s,s,hello_burst);
        up=f==1||f==3?3:0;
    } else if (b->icon==PX_HELLO_VISIT) {
        left=(int[]){0,6,13,21,24}[f];
        up=f==3?3:0;
        hello_stamp(l,x+(left+14)*s,y+(17-(f%2)*3)*s,s,letter);
    } else {
        if (f==3) up=4;
        if (f==4) py=10;
        if (b->icon==PX_HELLO_CRUMB) {
            hello_stamp(l,x+px*s,y+py*s,s,bread);
            if (f==4) {
                px_fill(l,x+39*s,y+20*s,x+41*s-1,y+22*s-1,PX_BLACK);
                px_fill(l,x+36*s,y+24*s,x+38*s-1,y+25*s-1,PX_BLACK);
            }
        } else if (b->icon==PX_HELLO_PLANE) {
            hello_stamp(l,x+(px-2)*s,y+py*s,s,plane);
            for(int k=0;k<2;k++) {
                int dx=px-7-k*4, dy=py+5+k*3;
                px_fill(l,x+dx*s,y+dy*s,x+(dx+4)*s-1,y+(dy+1)*s-1,PX_DARK);
            }
        } else if (b->icon==PX_HELLO_SNOW) {
            if(f==3) hello_stamp(l,x+42*s,y+6*s,s,hello_burst);
            else hello_stamp(l,x+px*s,y+py*s,s,snow);
            if (f==4) {
                static const char *const cap[]={"..######.",".#wwwwww#","#wwwwwwww#","#wllwwllw#",".##.##..#.",NULL};
                hello_stamp(l,x+52*s,y+8*s,s,cap);
            }
        } else if (b->icon==PX_HELLO_DUCK) {
            hello_stamp(l,x+px*s,y+(f==4?13:py)*s,s,duck);
            if (f==4) {
                static const char *const wake[]={"##..###...##..###..##","..##...###..##...##..",NULL};
                hello_stamp(l,x+22*s,y+25*s,s,wake);
            }
        }
    }
    px_fill(l,x+s,y+28*s,x+67*s-1,y+29*s-1,PX_BLACK);
    int hop=(f%2)*2;
    int h=s==2 ? 38 : 58;
    dressed_bird(l,b->outfit,x+left*s,y+(28-hop)*s-h,h,false);
    dressed_bird(l,b->outfit+6,x+right*s,y+(28-up)*s-h,h,true);
}

static void hello_play(lv_obj_t *o,uint32_t elapsed)
{
    static const pixeon_cut_t cuts[]={{0,320},{1,320},{2,320},{3,360}};
    if (!ui.prof->fast_partial) return;
    int i=0;
    while (i<4 && elapsed>=cuts[i].delay_ms) elapsed-=cuts[i++].delay_ms;
    if (i==4) return;
    if (motion.obj) { lv_obj_invalidate(motion.obj); stop_motion(); }
    motion.id=HELLO_EFFECT;
    motion.cuts=cuts;
    motion.step=i;
    motion.count=4;
    motion.timer=lv_timer_create(anim_cb,cuts[i].delay_ms-elapsed,NULL);
    if (motion.timer) motion.obj=o;
    lv_obj_invalidate(o);
}

static void hello_replay(lv_event_t *e) { hello_play(lv_event_get_target_obj(e),0); }
static lv_obj_t *hello_scene(lv_obj_t *parent,int kind,const uint8_t *from,const uint8_t *to,int mul)
{
    box_t *b;
    lv_obj_t *o=box(parent,K_SCENE,&b);
    b->icon=kind; memcpy(b->outfit,from,6); memcpy(b->outfit+6,to,6); b->mul=mul;
    lv_obj_set_size(o,68*mul,32*mul);
    lv_obj_add_event_cb(o,hello_draw,LV_EVENT_DRAW_MAIN,NULL);
    return o;
}

static void hello_choose(lv_event_t *e)
{
    if (!hello_picker()) return;
    ui.hello=(int)(intptr_t)lv_event_get_user_data(e);
    ui.preview_at=lv_tick_get();
    go_chat(ui.room,PX_COMPOSE_EMOJI);
}

static void hello_grid(lv_obj_t *comp,int y,int h)
{
    int cw=ui.W/3,ch=h/2;
    for (int j=0;j<6;j++) {
        int kind=j+1;
        box_t *b;
        lv_obj_t *tile=box(comp,K_ROW,&b);
        lv_obj_set_size(tile,cw,ch);
        lv_obj_set_pos(tile,(j%3)*cw,y+(j/3)*ch);
        b->outline=true;
        b->checked=ui.hello==kind;
        pressable(tile,hello_choose,(void *)(intptr_t)kind);
        lv_obj_t *scene=hello_scene(tile,kind,px_model()->outfit,room_portrait(&px_model()->rooms[ui.room]),px_s);
        lv_obj_align(scene,LV_ALIGN_TOP_MID,0,U(6));
        lv_obj_align(label(tile,px_tr(S_KNOCK+j)),LV_ALIGN_BOTTOM_MID,0,-U(7));
        if (b->checked) hello_play(scene,lv_tick_elaps(ui.preview_at));
    }
}

/* The preview owns no part of the ordinary composer. Drawing, text and tune drafts survive. */
static void hello_send(void)
{
    if (!ui.hello || !hello_picker()) return;
    px_card_t *card=calloc(1,sizeof *card);
    if (!card) { cue(PX_SND_FAILED); return; }
    card->hello=ui.hello;
    px_card_set_text(card,px_hello_text(ui.hello));
    px_model_t *m=px_model();
    px_msg_t *msg=px_model_add_msg(&m->rooms[ui.room]);
    msg->own=true; msg->face=m->face;
    strcpy(msg->name,m->name);
    msg->status=PX_MSG_QUEUED; msg->card=card;
    ui.hello=0;
    submit_card(ui.room,msg);
    if (msg->status==PX_MSG_FAILED) cue(PX_SND_FAILED);
    go_chat(ui.room,PX_COMPOSE_NONE);
}

/* A quiet single frame while asleep. Only the last unread direct card in each
 * room can put a guest on the sill. No message text or name is shown. */
static const px_msg_t *hello_visitor(const px_model_t *m)
{
    if (!m->lock_name || m->lock_pic!=PX_LOCKPIC_BIRB) return NULL;
    for (int i=0;i<m->room_count;i++) {
        const px_room_t *r=&m->rooms[i];
        if (r->kind!=PX_ROOM_DIRECT || !r->unread || !r->msg_count) continue;
        const px_msg_t *last=&r->msgs[r->msg_count-1];
        if (last->own || last->covered || last->sys || !last->card) continue;
        if (last->card->hello==PX_HELLO_VISIT || last->card->hello==PX_HELLO_KNOCK) return last;
    }
    return NULL;
}
