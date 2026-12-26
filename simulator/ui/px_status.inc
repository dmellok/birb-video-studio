/* Open over the current view so Done can return without rebuilding a draft. */
static lv_obj_t *status_sheet;
static uint32_t status_opened;
static void status_deleted(lv_event_t *e)
{
    (void)e;
    /* The fishing timer was suspended. Exclude time spent checking power
     * from the bite window and from the simulated line tension. */
    if(ui.play==PLAY_FIELD && fd.page==F_LAKE && fd.state) {
        uint32_t paused=lv_tick_elaps(status_opened);
        fd.start+=paused;
        if(fd.state==3) {
            fd.reel.changed+=paused;
            fd.reel.reeled+=paused;
        }
    }
    status_icon=status_power=status_sheet=NULL;
}
static void status_close(void *arg)
{
    if (!status_sheet || status_sheet!=ui.overlay) return;
    drop_overlay();
    int to=(int)(intptr_t)arg;
    if (to>=0) go_home(to);
    else if (ui.play==PLAY_GAME || (!ui.play && !ui.join && ui.room<0)) px_ui_refresh();
    else header_unread();
}
static void status_done(lv_event_t *e)
{
    lv_async_call(status_close,lv_event_get_user_data(e));
}
enum { Q_SOUND, Q_LIGHT, Q_WARM, Q_DELAY };
typedef struct { lv_obj_t *track,*text; int key,value,max; } quick_t;
static quick_t controls[4];
static bool (*light_driver)(int,int);
static int brightness, warmth=5;
void px_ui_on_light(bool (*set)(int,int)) { light_driver=set; }
static bool light_set(int level,int mix)
{
    return !light_driver || light_driver(level*10,mix*10);
}
static px_light_memory_t *light_memory;
void px_ui_light_memory(px_light_memory_t *memory, bool waking_user)
{
    light_memory=memory;
    if(memory->brightness>10 || memory->warmth>10) *memory=(px_light_memory_t){0,5};
    brightness=memory->brightness;
    warmth=memory->warmth;
    if(waking_user && brightness) light_set(brightness,warmth);
}

static void quick_value(quick_t *q)
{
    static const int names[]={S_OFF,S_QUIET,S_MEDIUM,S_LOUD,S_MAX};
    if(q->key==Q_SOUND) lv_label_set_text(q->text,px_tr(names[q->value]));
    else if(q->key==Q_DELAY) lv_label_set_text(q->text,delay_word(q->value));
    else lv_label_set_text_fmt(q->text,"%d%%",q->value*10);
    lv_obj_invalidate(q->track);
}
static void quick_draw(lv_event_t *e)
{
    quick_t *q=lv_event_get_user_data(e);
    lv_layer_t *l=lv_event_get_layer(e);
    lv_area_t a;
    lv_obj_get_coords(q->track,&a);
    int x=a.x1+U(12),w=lv_area_get_width(&a)-U(24),y=(a.y1+a.y2)/2;
    int pos=x+w*q->value/q->max;
    px_fill(l,x,y-U(1),x+w,y+U(1),PX_BLACK);
    if(pos>x) px_fill(l,x,y-U(4),pos,y+U(4)-1,PX_BLACK);
    for(int i=0;i<=q->max;i++) {
        int t=x+i*w/q->max;
        px_fill(l,t-U(1),y-U(5),t+U(1)-1,y+U(5),PX_BLACK);
    }
    for(int j=-11;j<=11;j++){
        int dx=0;
        while((dx+1)*(dx+1)+j*j<=121)dx++;
        px_fill(l,pos-U(dx),y+U(j),pos+U(dx+1)-1,y+U(j+1)-1,PX_BLACK);
        if(j*j<=49){
            dx=0;while((dx+1)*(dx+1)+j*j<=49)dx++;
            px_fill(l,pos-U(dx),y+U(j),pos+U(dx+1)-1,y+U(j+1)-1,PX_WHITE);
        }
    }
}
/* Preview locally during a drag. Commit once on release, including for a
 * light driver that must share the I2C bus with the touch panel. */
static void quick_slide(lv_event_t *e)
{
    quick_t *q=lv_event_get_user_data(e);
    lv_indev_t *in=lv_indev_active();
    if(!in)return;
    lv_point_t p;
    lv_indev_get_point(in,&p);
    lv_area_t a;
    lv_obj_get_coords(q->track,&a);
    int w=lv_area_get_width(&a)-U(24);
    int x=LV_CLAMP(0,p.x-a.x1-U(12),w),v=(x*q->max+w/2)/w;
    if(v!=q->value){ q->value=v;quick_value(q); }
    if(lv_event_get_code(e)!=LV_EVENT_RELEASED)return;
    px_model_t *m=px_model();
    switch(q->key){
    case Q_SOUND:
        m->sound.enabled=v!=0;
        if(v){ m->sound.effects=m->sound.notifications=v; audition(PX_SND_HELLO); }
        break;
    case Q_DELAY:m->lock_after=v;break;
    case Q_LIGHT:
    case Q_WARM:{
        int level=q->key==Q_LIGHT?v:brightness, mix=q->key==Q_WARM?v:warmth;
        if(light_set(level,mix)){
            brightness=level;
            warmth=mix;
            /* Only a user gesture changes the saved levels. Locking turns
             * the LEDs off without overwriting these values. */
            if(light_memory) *light_memory=(px_light_memory_t){level,mix};
        }
        else {q->value=q->key==Q_LIGHT?brightness:warmth;quick_value(q);}
        break;
    }}
}
static void quick_control(lv_obj_t *p,int y,int key,int value,int max)
{
    static const int titles[]={S_VOLUME,S_BRIGHTNESS,S_TEMPERATURE,S_SLEEP_AFTER};
    const char *title=px_tr(titles[key]);
    quick_t *q=&controls[key];
    *q=(quick_t){.key=key,.value=value,.max=max};
    lv_obj_t *name=label(p,title);
    title_style(name,ui.W-U(99),false);
    lv_obj_set_pos(name,U(13),y);
    q->text=label(p,"");
    lv_obj_align(q->text,LV_ALIGN_TOP_RIGHT,-U(13),y+U(1));
    box_t *b;
    q->track=box(p,K_BUTTON,&b);
    b->flat=true;b->action=title;
    lv_obj_set_size(q->track,ui.W-U(22),U(44));
    lv_obj_set_pos(q->track,U(11),y+U(17));
    lv_obj_set_clickable(q->track,true);
    lv_obj_set_press_lock(q->track,true);
    lv_obj_set_gesture_bubble(q->track,false);
    lv_obj_add_event_cb(q->track,quick_draw,LV_EVENT_DRAW_MAIN,q);
    lv_obj_add_event_cb(q->track,quick_slide,LV_EVENT_PRESSED,q);
    lv_obj_add_event_cb(q->track,quick_slide,LV_EVENT_PRESSING,q);
    lv_obj_add_event_cb(q->track,quick_slide,LV_EVENT_RELEASED,q);
    quick_value(q);
}
static void quick_visibility(lv_event_t *e)
{
    px_model_t *m=px_model();
    m->visible=!m->visible;
    lv_label_set_text(lv_obj_get_child(lv_event_get_target_obj(e),0),px_tr(m->visible?S_HIDE_ME:S_SHOW_AGAIN));
}
static void lift_event(lv_event_t *e)
{
    static lv_point_t start;
    lv_indev_t *in=lv_indev_active();
    if(!in||!status_sheet)return;
    lv_point_t now;lv_indev_get_point(in,&now);
    if(lv_event_get_code(e)==LV_EVENT_PRESSED){start=now;return;}
    if(start.y-now.y>=U(25) && start.y-now.y>LV_ABS(now.x-start.x)){
        lv_indev_wait_release(in);
        lv_async_call(status_close,(void *)(intptr_t)-1);
    }
}
static void quick_status(lv_event_t *e)
{
    (void)e;
    if(ui.overlay || ui.locked || px_ui_welcoming() || ui.prof->role!=PX_ROLE_HANDHELD)return;
    px_model_t *m=px_model();
    status_opened=lv_tick_get();
    lv_obj_t *shade=status_sheet=overlay();
    box_t *scrim=lv_obj_get_user_data(shade);
    scrim->kind=K_SCRIM;
    lv_obj_add_event_cb(shade,status_deleted,LV_EVENT_DELETE,NULL);
    lv_obj_add_event_cb(shade,status_done,LV_EVENT_CLICKED,(void*)(intptr_t)-1);
    int n=!ui.prof->silent+ui.prof->frontlight+ui.prof->tunable+1;
    int h=LV_MIN(ui.H-U(18),U(297+(n-2)*69));
    scrim->shade=h;
    lv_obj_t *p=box(shade,K_PAPER,NULL);
    lv_obj_set_size(p,ui.W,h);
    lv_obj_set_clickable(p,true);
    lv_obj_add_event_cb(p,lift_event,LV_EVENT_PRESSED,NULL);
    lv_obj_add_event_cb(p,lift_event,LV_EVENT_PRESSING,NULL);
    lv_obj_t *bird=large_face(p,m->outfit);
    lv_obj_set_pos(bird,U(13),U(12));
    lv_obj_t *name=label(p,m->name);
    title_style(name,ui.W-U(135),true);
    lv_obj_set_pos(name,U(58),U(10));
    lv_obj_t *title=label(p,px_tr(S_STATUS));
    fit_line(title,ui.W-U(130));lv_obj_set_pos(title,U(58),U(33));
    status_power=label(p,"");strong(status_power);
    lv_obj_align(status_power,LV_ALIGN_TOP_RIGHT,-U(38),U(21));
    /* A second icon remains live while the bar is covered. */
    status_icon=art(p,PIXEON_ICON_BATTERY_0,PX_ART_SMALL,handheld_chrome().icon_scale);
    lv_obj_align(status_icon,LV_ALIGN_TOP_RIGHT,-U(8),U(16));paint_charge();
    lv_obj_set_pos(bar_line(p,ui.W-U(20),U(1)),U(10),U(57));
    int y=U(72),step=(h-U(158))/n;
    if(!ui.prof->silent){
        quick_control(p,y,Q_SOUND,m->sound.enabled?LV_MIN(4,LV_MAX(m->sound.effects,m->sound.notifications)):0,4);
        y+=step;
    }
    if(ui.prof->frontlight){quick_control(p,y,Q_LIGHT,brightness,10);y+=step;}
    if(ui.prof->tunable){quick_control(p,y,Q_WARM,warmth,10);y+=step;}
    quick_control(p,y,Q_DELAY,m->lock_after%PX_LOCK_CHOICES,PX_LOCK_CHOICES-1);
    lv_obj_t *divider=plain(p);
    lv_obj_set_size(divider,ui.W,px_s);
    lv_obj_set_y(divider,h-U(89));
    lv_obj_add_event_cb(divider,dots,LV_EVENT_DRAW_MAIN,(void *)(intptr_t)U(10));
    int w=ui.W/2-U(14);
    lv_obj_t *vis=button(p,-1,px_tr(m->visible?S_HIDE_ME:S_SHOW_AGAIN),w,U(45),BTN_OUTLINE,quick_visibility,NULL);
    lv_obj_set_pos(vis,U(10),h-U(81));
    lv_obj_set_style_text_font(vis,px_heading(false),0);
    lv_obj_t *done=button(p,-1,px_tr(S_DONE),w,U(45),BTN_MAIN,status_done,(void*)(intptr_t)-1);
    lv_obj_set_pos(done,ui.W-w-U(10),h-U(81));
    lv_obj_set_style_text_font(done,px_heading(false),0);
    lv_obj_align(bar_line(p,U(45),U(4)),LV_ALIGN_BOTTOM_MID,0,-U(16));
    lv_obj_align(bar_line(p,ui.W,U(3)),LV_ALIGN_BOTTOM_MID,0,0);
}
static void pull_event(lv_event_t *e)
{
    static lv_point_t start;
    lv_indev_t *in=lv_indev_active();
    if(!in||ui.overlay||ui.locked||px_ui_welcoming())return;
    lv_point_t now;lv_indev_get_point(in,&now);
    if(lv_event_get_code(e)==LV_EVENT_PRESSED){start=now;return;}
    if(now.y-start.y>=U(30) && now.y-start.y>LV_ABS(now.x-start.x)){
        lv_indev_wait_release(in);
        quick_status(NULL);
    }
}
static void unread_open(lv_event_t *e)
{
    if(!ui.play && ui.room<0 && !ui.join && !ui.menu) go_home(PX_TAB_CHATS);
    else quick_status(e);
}
