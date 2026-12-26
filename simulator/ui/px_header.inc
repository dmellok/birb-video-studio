/* Handheld status strip. Keep the older 382-unit canvas for fixed-size tools. */
static void quick_status(lv_event_t *e);
static void unread_open(lv_event_t *e);
static void menu_open(lv_event_t *e);
static bool fishing_header(void);
static lv_obj_t *charge_text, *unread_group, *unread_text, *status_power;
static int charge = -1, last_unread = -1;

static void strong(lv_obj_t *o) { lv_obj_set_style_text_font(o,px_font_strong(),0); }

static void paint_charge(void)
{
    int bars=battery_bars, pct=charge;
    if (battery_icon) lv_obj_invalidate(battery_icon);
    if(status_icon) lv_obj_invalidate(status_icon);
    char buf[12]="";
    if (pct>=0) snprintf(buf,sizeof buf,"%d%%",pct);
    if (charge_text) {
        lv_label_set_text(charge_text,buf);
        bool low=pct>=0 && pct<=10;
        lv_obj_set_style_bg_opa(charge_text,low?LV_OPA_COVER:LV_OPA_TRANSP,0);
        lv_obj_set_style_text_color(charge_text,low?PX_WHITE:PX_BLACK,0);
    }
    if (status_power) {
        if (pct<0) {
            if(bars>=0) snprintf(buf,sizeof buf,"%d / 4",bars);
        }
        lv_label_set_text(status_power,buf);
    }
}

/* Fit whole captions first, then fall back to the compact face. */
static void title_style(lv_obj_t *o,int width,bool large)
{
    const lv_font_t *font=px_heading(large);
    lv_point_t size;
    lv_text_get_size(&size,lv_label_get_text(o),font,0,0,LV_COORD_MAX,LV_TEXT_FLAG_NONE);
    if(size.x>width && large) { title_style(o,width,false);return; }
    if(size.x>width) font=px_font_strong();
    lv_obj_set_style_text_font(o,font,0);
    lv_obj_set_size(o,width,font->line_height);
    lv_label_set_long_mode(o,LV_LABEL_LONG_MODE_DOTS);
}
static lv_obj_t *bar_line(lv_obj_t *parent,int w,int h)
{
    lv_obj_t *o=plain(parent);
    lv_obj_set_size(o,w,h);
    lv_obj_set_style_bg_color(o,PX_BLACK,0);
    lv_obj_set_style_bg_opa(o,LV_OPA_COVER,0);
    lv_obj_set_style_radius(o,h/2,0);
    return o;
}
static void pull_event(lv_event_t *e);
static void pull_target(lv_obj_t *o)
{
    lv_obj_add_event_cb(o,pull_event,LV_EVENT_PRESSED,NULL);
    lv_obj_add_event_cb(o,pull_event,LV_EVENT_PRESSING,NULL);
}

static void update_charge(int bars, int pct)
{
    if (bars < 0 || bars > 4) bars = -1;
    if (battery_bars == bars && charge == pct) return;
    charge=pct;
    battery_bars=bars;
    paint_charge();
}

int px_ui_charge_percent(void) { return charge; }
void px_ui_battery(int bars) { update_charge(bars,-1); }
void px_ui_battery_percent(int pct)
{
    if (pct<0 || pct>100) { px_ui_battery(-1); return; }
    update_charge(pct<=10?0:pct<=30?1:pct<=55?2:pct<=80?3:4,pct);
}

static void header_unread(void)
{
    int n=unread_total();
    if (!unread_text || n==last_unread) return;
    last_unread=n;
    lv_obj_set_hidden(unread_group,!n);
    if (n>99) lv_label_set_text(unread_text,"99+");
    else lv_label_set_text_fmt(unread_text,"%d",n);
}

static lv_obj_t *city_signal;
static void topbar(const char *title, int title_icon, lv_event_cb_t back, const char *here)
{
    bool full=ui.play==PLAY_NONE || (ui.play==PLAY_FIELD && fishing_header());
    int h=full?handheld_chrome().header:TOP;
    battery_icon=charge_text=unread_group=unread_text=ui.back=NULL;
    city_signal=NULL;
    lv_obj_clean(ui.bar);
    if (lv_obj_get_height(ui.bar)!=h) {
        lv_obj_set_height(ui.bar,h);
        lv_obj_set_y(ui.body,h);
        lv_obj_set_height(ui.body,ui.H-h);
        lv_obj_update_layout(ui.body);
    }

    if(full) lv_obj_align(bar_line(ui.bar,U(24),U(2)),LV_ALIGN_BOTTOM_MID,0,-U(3));
    /* Reserve the full battery width so a new reading never shifts controls. */
    lv_obj_t *power=button(ui.bar,-1,NULL,U(66),h-U(2),BTN_FLAT,quick_status,NULL);
    lv_obj_align(power,LV_ALIGN_RIGHT_MID,-U(2),-U(1));
    charge_text=label(power,"");
    strong(charge_text);
    lv_obj_set_style_pad_hor(charge_text,U(2),0);
    lv_obj_set_style_bg_color(charge_text,PX_BLACK,0);
    battery_icon=art(power,PIXEON_ICON_BATTERY_0,PX_ART_SMALL,full?handheld_chrome().icon_scale:px_s);
    paint_charge();

    int end=ui.W-U(70);
    if (ui.play==PLAY_BOARD) {
        end-=U(19);
        city_signal=icon(ui.bar,PIXEON_ICON_SEND);
        lv_obj_align(city_signal,LV_ALIGN_LEFT_MID,end,-U(1));
        lv_obj_set_hidden(city_signal,true);
    }
    if (here) {
        lv_obj_t *count=plain(ui.bar);
        lv_obj_set_size(count,U(36),h-U(2));
        center_row(count,U(2));
        icon(count,PIXEON_ICON_PEOPLE_HERE);
        label(count,here);
        lv_obj_set_x(count,end-U(36));
        end-=U(38);
    } else if (full && !back) {
        unread_group=button(ui.bar,PIXEON_ICON_CHATS,NULL,U(43),h-U(2),BTN_FLAT,unread_open,NULL);
        lv_obj_set_x(unread_group,end-U(43));
        unread_text=label(unread_group,"");
        strong(unread_text);
        last_unread=-1;
        header_unread();
        end-=U(44);
    }
    int x=U(8);
    if (back) {
        int w=full?U(42):U(23);
        ui.back=button(ui.bar,PIXEON_ICON_PREVIOUS_ROOM,NULL,w,h-U(2),BTN_FLAT,back,NULL);
        x=w+U(3);
        if (title_icon>=0 && (!full || here)) {
            lv_obj_align(icon(ui.bar,title_icon),LV_ALIGN_LEFT_MID,x,-U(1));
            x+=U(19);
        }
    } else {
        lv_point_t title_size;
        lv_text_get_size(&title_size,title,px_heading(true),0,0,LV_COORD_MAX,LV_TEXT_FLAG_NONE);
        int w=LV_MIN(U(66),end-x-title_size.x-U(5));
        if (w>=U(18)) {
            lv_obj_t *me=button(ui.bar,-1,NULL,w,h-U(2),BTN_FLAT,menu_open,(void *)(intptr_t)S_MY_BIRB);
            lv_obj_set_x(me,end-w);
            face(me,px_model()->outfit);
            if (w>=U(32)) {
                lv_obj_t *name=label(me,px_model()->name);
                strong(name);
                fit_line(name,w-U(20));
            }
            end-=w+U(3);
        }
    }
    lv_obj_t *caption=label(ui.bar,title);
    int room=LV_MAX(U(10),end-x-U(1));
    if(full) title_style(caption,room,true);
    else {
        strong(caption);
        lv_obj_set_size(caption,room,LH);
        lv_label_set_long_mode(caption,LV_LABEL_LONG_MODE_DOTS);
    }
    for(uint32_t i=0;i<lv_obj_get_child_count(ui.bar);i++){
        lv_obj_t *o=lv_obj_get_child(ui.bar,i);
        if(lv_obj_is_clickable(o)) pull_target(o);
    }
    lv_obj_align(caption,LV_ALIGN_LEFT_MID,x,-U(1));
}
