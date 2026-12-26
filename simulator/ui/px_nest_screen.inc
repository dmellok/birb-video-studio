static struct { char address[72],ip[16]; unsigned peers,held; bool linked; } wall;
bool px_ui_nest_status(const char *host,const char *ip,unsigned peers,unsigned held,bool linked)
{
    char addr[72];
    snprintf(addr,sizeof addr,"%s%s",host[0]?host:ip,host[0]?".local":"");
    bool changed=strcmp(addr,wall.address)||strcmp(ip,wall.ip)||peers!=wall.peers||held!=wall.held||linked!=wall.linked;
    strcpy(wall.address,addr);
    snprintf(wall.ip,sizeof wall.ip,"%s",ip);
    wall.peers=peers;wall.held=held;wall.linked=linked;
    return changed;
}

static int wall_back, wall_room=-1;
static bool wall_info;
static lv_obj_t *overlay(void);


enum { W_THREAD, W_MENU, W_ROOMS, W_QUICK, W_WRITE, W_EMOJI, W_CONFIRM };
enum { W_BACK=-5, W_ROOM_LIST=-6, W_COMPOSE=-7, W_PRESETS=-8, W_FACES=-9,
       W_SEND=-10, W_SHIFT=-11, W_NUM=-12, W_DEL=-13, W_INPUT=256 };
static int phase, choice;
static bool shifted, numbers, failed;
static char draft[43];
static lv_obj_t *draft_label, *counter;
static bool (*wall_send)(int,const char *);
void px_ui_nest_sender(bool (*cb)(int,const char *)){wall_send=cb;}
static void wall_action(int cmd);
static void wall_tap(lv_event_t *e)
{
    wall_action((int)(intptr_t)lv_event_get_user_data(e));
}
static void wall_hit(lv_obj_t *o,int cmd)
{
    if(!ui.prof->touch)return;
    lv_obj_set_clickable(o,true);
    lv_obj_add_event_cb(o,wall_tap,LV_EVENT_CLICKED,(void *)(intptr_t)cmd);
}
static void wall_block(lv_obj_t *o,lv_color_t color)
{
    lv_obj_set_style_bg_color(o,color,0);
    lv_obj_set_style_bg_opa(o,LV_OPA_COVER,0);
}
static lv_obj_t *wall_line(lv_obj_t *o,int y,int w)
{
    lv_obj_t *line=plain(o);
    lv_obj_set_size(line,w,px_s);
    lv_obj_set_y(line,y);wall_block(line,PX_BLACK);
    return line;
}
static lv_obj_t *wall_nest(lv_obj_t *o)
{
    lv_obj_t *stamp=plain(o);
    lv_obj_set_size(stamp,U(30),U(19));
    lv_obj_add_event_cb(stamp,nest_portrait,LV_EVENT_DRAW_MAIN,NULL);
    return stamp;
}
static void wall_bird(lv_event_t *e)
{
    lv_area_t a;
    lv_obj_get_coords(lv_event_get_target_obj(e),&a);
    dressed_bird(lv_event_get_layer(e),px_model()->outfit,a.x1,a.y1,lv_area_get_height(&a),false);
}

static void viewer_empty(lv_obj_t *log)
{
    lv_obj_t *scene=plain(log);
    lv_obj_set_size(scene,lv_pct(100),lv_pct(100));
    int size=LV_MIN(lv_obj_get_height(log)-U(54),U(105));
    lv_obj_t *bird=plain(scene);
    lv_obj_set_size(bird,size,size);
    lv_obj_add_event_cb(bird,wall_bird,LV_EVENT_DRAW_MAIN,NULL);
    lv_obj_align(bird,LV_ALIGN_CENTER,-U(23),-U(17));
    lv_obj_align(art(scene,PIXEON_ENVELOPE,0,px_s*2),LV_ALIGN_CENTER,U(44),-U(15));
    lv_obj_t *caption=label(scene,px_tr(S_NO_MESSAGES));
    lv_obj_set_style_text_font(caption,ui.reading,0);
    lv_obj_align(caption,LV_ALIGN_CENTER,0,size/2);
}
static lv_obj_t *wall_area(lv_obj_t *o,int x,int y,int w,int h,int cmd)
{
    lv_obj_t *b=plain(o);
    lv_obj_set_size(b,w,h);
    lv_obj_set_pos(b,x,y);
    if(cmd)wall_hit(b,cmd);
    return b;
}
static void wall_caption(lv_obj_t *o,const char *str,const lv_font_t *font)
{
    lv_obj_t *t=label(o,str);
    lv_obj_set_style_text_font(t,font,0);
    lv_obj_center(t);
}
static void wall_btn(lv_obj_t *o,int x,int y,int w,int h,const char *str,int cmd,bool dark)
{
    lv_obj_t *b=button(o,-1,str,w,h,dark?BTN_MAIN:BTN_OUTLINE,wall_tap,(void *)(intptr_t)cmd);
    lv_obj_set_pos(b,x,y);
    lv_obj_set_style_text_font(lv_obj_get_child(b,0),strlen(str)==1||cmd==W_COMPOSE||cmd==W_SEND?
                               px_font_reading(true):px_font_strong(),0);
}
static void viewer_header(const px_model_t *m,const px_room_t *r)
{
    charge_text=unread_text=unread_group=battery_icon=NULL;
    lv_obj_clean(ui.bar);
    bool touch=ui.prof->touch;
    int side=touch?U(132):U(114);
    lv_obj_t *home=wall_area(ui.bar,0,0,side,TOP,W_ROOM_LIST);
    lv_obj_align(wall_nest(home),LV_ALIGN_LEFT_MID,U(7),0);
    lv_obj_align(viewer_text(home,touch?px_tr(S_ROOMS):m->name,side-U(42),px_font_strong()),LV_ALIGN_LEFT_MID,U(41),0);
    lv_obj_t *title=viewer_text(ui.bar,r->name,ui.W-2*side,px_font_reading(true));
    lv_obj_set_style_text_align(title,LV_TEXT_ALIGN_CENTER,0);
    lv_obj_center(title);
    int x=ui.W-side;
    if(touch){
        for(int i=0;i<2;i++){
            bool ok=i?wall_back>0:wall_back+1<r->msg_count;
            lv_obj_t *b=wall_area(ui.bar,x,0,U(44),TOP,ok?(i?-3:-2):0);
            wall_caption(b,i?">":"<",px_font_reading(true));
            if(!ok)lv_obj_set_style_text_color(b,PX_DARK,0);
            x+=U(44);
            viewer_divider(ui.bar,x,TOP);
        }
    }
    lv_obj_t *stats=wall_area(ui.bar,x,0,ui.W-x,TOP,-1);
    center_row(stats,U(3));
    char n[16];
    icon(stats,PIXEON_ICON_PEOPLE_HERE);
    snprintf(n,sizeof n,"%u",wall.peers);label(stats,n);
    if(!touch){
        icon(stats,PIXEON_ENVELOPE);
        snprintf(n,sizeof n,"%u",wall.held);label(stats,n);
    }
}
static void wall_footer(int y,int h)
{
    lv_obj_t *o=box(ui.body,K_BAR,NULL);
    lv_obj_set_size(o,ui.W,h);lv_obj_set_y(o,y);
    if(ui.prof->touch){
        wall_btn(o,U(10),U(9),ui.W/2,h-U(17),"Write a reply",W_COMPOSE,true);
        lv_obj_t *b=wall_area(o,ui.W/2+U(12),0,U(94),h,W_FACES);
        center_row(b,U(5));
        art(b,PIXEON_LOVE,pixeon_emoji[PIXEON_LOVE].poster_frame,px_s);
        label(b,"Emoji");
        viewer_divider(o,ui.W/2+U(106),h);
        wall_caption(wall_area(o,ui.W/2+U(106),0,ui.W/2-U(106),h,W_PRESETS),"Quick reply",px_font_strong());
    }else{
        lv_obj_align(label(o,"<   History   >"),LV_ALIGN_LEFT_MID,U(10),0);
        wall_caption(o,wall_back?"Browsing":"Latest",ui.font);
        lv_obj_align(label(o,"Green  ·  Menu"),LV_ALIGN_RIGHT_MID,-U(10),0);
    }
}

static const char *const wall_presets[]={"On my way!","Sounds good","Thank you!","Home now","See you soon","Nice catch!"};
static int wall_count(void)
{
    if(phase==W_ROOMS)return px_model()->room_count+1;
    if(phase==W_QUICK)return (int)(sizeof wall_presets/sizeof wall_presets[0])+1;
    if(phase==W_CONFIRM)return 2;
    return 4;
}
static void update_draft(void)
{
    lv_label_set_text(draft_label,*draft?draft:px_tr(S_TYPE_HERE));
    lv_label_set_text_fmt(counter,"%d/42",(int)strlen(draft));
}
static void wall_keyboard(lv_obj_t *o)
{
    int pad=U(10),gap=U(5),step=(ui.W-pad*2+gap)/10;
    int top=ui.H*45/100,dy=(ui.H-top-U(7))/4;
    px_room_t *r=&px_model()->rooms[ui.room];
    px_msg_t *last=r->msg_count?&r->msgs[r->msg_count-1]:NULL;
    int x=pad*2;
    if(last && !last->sys && !last->covered && !last->own){
        unsigned robot=robot_id(last);
        lv_obj_t *pic;
        if(robot){
            box_t *bot;
            pic=box(o,K_ROBOT,&bot);
            bot->face=robot;
            bot->mul=px_s;
        }else pic=face(o,portrait_of(last));
        lv_obj_set_size(pic,U(40),U(40));
        lv_obj_set_pos(pic,x,TOP+U(10));
        x+=U(46);
        lv_obj_set_pos(viewer_text(o,last->name,U(150),px_font_strong()),x,TOP+U(8));
        lv_obj_set_pos(viewer_text(o,px_msg_text(last),ui.W-x-pad*2,ui.font),x,TOP+U(25));
    }else lv_obj_set_pos(wall_nest(o),x,TOP+U(14));
    lv_obj_align(label(o,px_model()->name),LV_ALIGN_TOP_RIGHT,-pad*2,TOP+U(8));
    lv_obj_t *field=box(o,K_FIELD,NULL);
    lv_obj_set_pos(field,pad,top-U(58));lv_obj_set_size(field,ui.W-2*pad,U(50));
    draft_label=label(field,"");
    lv_obj_set_width(draft_label,ui.W-2*pad-U(78));
    lv_obj_set_style_text_font(draft_label,ui.reading,0);
    lv_obj_align(draft_label,LV_ALIGN_LEFT_MID,U(9),0);
    counter=label(field,"");lv_obj_align(counter,LV_ALIGN_RIGHT_MID,-U(9),0);
    update_draft();
    const char *rows[]={
        numbers?"1234567890":shifted?"QWERTYUIOP":"qwertyuiop",
        numbers?"-/:;()$&@":shifted?"ASDFGHJKL":"asdfghjkl",
        numbers?"!?'+=#%":shifted?"ZXCVBNM":"zxcvbnm"};
    for(int i=0;i<3;i++){
        for(int j=0;rows[i][j];j++){
            char key[]={rows[i][j],0};
            wall_btn(o,pad+step*j+step*(i==2?3:i)/2,top+i*dy,step-gap,dy-gap,key,W_INPUT+key[0],false);
        }
    }
    wall_btn(o,pad,top+2*dy,step*3/2-gap,dy-gap,"Shift",W_SHIFT,shifted);
    wall_btn(o,pad+step*17/2,top+2*dy,step*3/2-gap,dy-gap,px_tr(S_DELETE),W_DEL,false);
    int y=top+3*dy;
    wall_btn(o,pad,y,step*3/2-gap,dy-gap,numbers?"ABC":"123",W_NUM,false);
    wall_btn(o,pad+step*3/2,y,step-gap,dy-gap,",",W_INPUT+',',false);
    wall_btn(o,pad+step*5/2,y,5*step-gap,dy-gap,"Space",W_INPUT+' ',false);
    wall_btn(o,pad+step*15/2,y,step-gap,dy-gap,".",W_INPUT+'.',false);
    wall_btn(o,pad+step*17/2,y,step*3/2-gap,dy-gap,px_tr(S_SEND),W_SEND,true);
}
static void wall_sheet(void)
{
    lv_obj_t *o=overlay();
    bool touch=ui.prof->touch;
    char title[96];
    const char *menu[]={px_tr(S_ROOMS),"Quick reply","Nest details",px_tr(S_CANCEL)};
    int n=wall_count();
    const char *heading=phase==W_MENU?px_tr(S_MENU):phase==W_ROOMS?px_tr(S_ROOMS):
        phase==W_EMOJI?"Emoji":phase==W_WRITE?"Reply":phase==W_CONFIRM?"Send":"Quick reply";
    if(failed)snprintf(title,sizeof title,"Could not send. Try again.");
    else if(phase==W_MENU||phase==W_ROOMS)snprintf(title,sizeof title,"%s   %d / %d",heading,phase==W_ROOMS?ui.room+1:choice+1,phase==W_ROOMS?n-1:n);
    else snprintf(title,sizeof title,"%s   ·   %s",heading,px_model()->rooms[ui.room].name);
    lv_obj_t *bar=wall_area(o,0,0,ui.W,TOP,0);
    wall_caption(bar,title,px_font_reading(true));
    if(touch)wall_caption(wall_area(o,0,0,U(46),TOP,W_BACK),"X",px_font_reading(true));
    wall_line(o,TOP,ui.W);
    if(phase==W_WRITE){wall_keyboard(o);return;}
    if(phase==W_EMOJI){
        int w=ui.W/6,h=(ui.H-TOP-U(4))/4;
        for(int i=0;i<24;i++){
            int id=PIXEON_LOVE+i;
            lv_obj_t *b=wall_area(o,w*(i%6),TOP+U(2)+h*(i/6),w,h,i+1);
            lv_obj_center(art(b,id,pixeon_emoji[id].poster_frame,px_s+1));
        }
        return;
    }
    if(!touch){
        lv_obj_t *hint=label(o,"<   Choose   >               Green  ·  Select");
        lv_obj_align(hint,LV_ALIGN_BOTTOM_MID,0,-U(6));
        wall_line(o,ui.H-U(25),ui.W);
    }
    if(phase==W_CONFIRM){
        lv_obj_t *msg=label(o,draft);
        lv_obj_set_style_text_font(msg,ui.reading,0);
        lv_obj_center(msg);
        lv_obj_align(label(o,px_model()->name),LV_ALIGN_TOP_MID,0,TOP+U(14));
    }
    int columns=phase==W_CONFIRM?2:phase==W_MENU?1:2;
    int top=phase==W_CONFIRM?ui.H*2/3:TOP+U(7);
    int step=(ui.H-top-U(touch?6:28))/((n+columns-1)/columns),w=ui.W/columns;
    for(int i=0;i<n;i++){
        const char *str=phase==W_MENU?menu[i]:phase==W_CONFIRM?px_tr(i?S_SEND:S_CANCEL):
            i==n-1?px_tr(S_CANCEL):phase==W_ROOMS?px_model()->rooms[i].name:wall_presets[i];
        int x=(i%columns)*w+U(7),y=top+i/columns*step;
        bool active=touch?(phase==W_ROOMS?i==ui.room:phase==W_CONFIRM && i==1):i==choice;
        lv_obj_t *b=wall_area(o,x,y,w-U(14),step-U(4),i+1);
        if(active){wall_block(b,PX_BLACK);lv_obj_set_style_text_color(b,PX_WHITE,0);}
        char room[48];
        if(phase==W_ROOMS && i<n-1 && px_model()->rooms[i].unread){
            snprintf(room,sizeof room,"%s   (%u)",str,(unsigned)px_model()->rooms[i].unread);
            str=room;
        }
        lv_obj_t *t=viewer_text(b,str,w-U(22),px_font_strong());
        lv_obj_set_style_text_align(t,LV_TEXT_ALIGN_CENTER,0);lv_obj_center(t);
        if(!active)wall_line(b,step-U(5),w-U(14));
    }
}
static void wall_action(int cmd)
{
    int i=cmd-1;
    failed=false;
    if(cmd==-4){show_viewer(0);return;}
    if(cmd==-1){px_ui_nest_info();return;}
    if(cmd==W_BACK){show_viewer(ui.room);return;}
    if(cmd==-2||cmd==-3){
        wall_back=LV_CLAMP(0,wall_back+(cmd==-2?1:-1),LV_MAX(0,px_model()->rooms[ui.room].msg_count-1));
        show_viewer(ui.room);return;
    }
    if(cmd==W_SEND || (phase==W_CONFIRM && i==1)){
        if(!draft[strspn(draft," ")])return;
        if(wall_send && wall_send(ui.room,draft)){wall_back=0;show_viewer(ui.room);return;}
        failed=true;wall_sheet();return;
    }
    if(cmd>=W_INPUT||cmd==W_DEL){
        size_t len=strlen(draft);
        if(cmd==W_DEL){if(len)draft[len-1]=0;}
        else if(len<sizeof draft-1){draft[len]=cmd-W_INPUT;draft[len+1]=0;}
        update_draft();return;
    }
    if(cmd==W_SHIFT){shifted=!shifted;numbers=false;}
    else if(cmd==W_NUM){numbers=!numbers;shifted=false;}
    else if(cmd==W_COMPOSE){phase=W_WRITE;shifted=numbers=false;draft[0]=0;}
    else if(cmd==W_ROOM_LIST){phase=W_ROOMS;choice=ui.room;}
    else if(cmd==W_PRESETS){phase=W_QUICK;choice=0;}
    else if(cmd==W_FACES)phase=W_EMOJI;
    else if(phase==W_MENU){
        if(i==2){px_ui_nest_info();return;}
        if(i==3){show_viewer(ui.room);return;}
        phase=i?W_QUICK:W_ROOMS;choice=i?0:ui.room;
    }else if(phase==W_ROOMS){
        show_viewer(i==wall_count()-1?ui.room:i);return;
    }else if(phase==W_QUICK||phase==W_EMOJI){
        if(phase==W_QUICK){
            if(i==wall_count()-1){show_viewer(ui.room);return;}
            strcpy(draft,wall_presets[i]);
        }else{
            uint32_t cp=pixeon_emoji[PIXEON_LOVE+i].codepoint;
            draft[0]=0xe0|(cp>>12);draft[1]=0x80|((cp>>6)&63);draft[2]=0x80|(cp&63);draft[3]=0;
        }
        phase=W_CONFIRM;choice=0;
    }else{show_viewer(ui.room);return;}
    wall_sheet();
}
void px_ui_nest_key(int k)
{
    if(wall_info){show_viewer(ui.room);return;}
    if(phase==W_THREAD){
        if(k!=2){wall_action(k?-3:-2);return;}
        phase=W_MENU;choice=0;wall_sheet();return;
    }
    if(phase==W_WRITE||phase==W_EMOJI)return;
    if(k==2){wall_action(choice+1);return;}
    int n=wall_count();choice=(choice+n+(k?1:-1))%n;
    wall_sheet();
}
