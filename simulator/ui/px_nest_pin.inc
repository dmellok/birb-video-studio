/* This screen never puts the PIN in a chat draft, log or saved setting. */
static void register_nest(lv_event_t *e)
{
    int i=(int)(intptr_t)lv_event_get_user_data(e);
    if (i<0 || i>=px_model()->nest_count) return;
    const px_peer_t *p=&px_model()->nests[i];
    memset(&setup,0,sizeof setup);
    setup.registration=true;
    setup.phase=PX_SETUP_PIN;
    memcpy(setup.id,p->key_id,8);
    snprintf(setup.nest,sizeof setup.nest,"%.12s",p->name);
    ui.menu=S_NEST_SETUP;
    go_home(PX_TAB_MENU);
}

static void saved_nest(lv_event_t *e)
{
    int i=(int)(intptr_t)lv_event_get_user_data(e);
    if (i<0 || i>=px_model()->room_count || !px_model()->rooms[i].nest_link) return;
    const px_room_t *r=&px_model()->rooms[i];
    memset(&setup,0,sizeof setup);
    setup.registration=true;
    setup.phase=PX_SETUP_LINK_INFO;
    memcpy(setup.id,r->nest_id,8);
    snprintf(setup.nest,sizeof setup.nest,"%.12s",r->name);
    ui.menu=S_NEST_SETUP;
    go_home(PX_TAB_MENU);
}

static void retry_pin(lv_event_t *e)
{
    (void)e;
    setup.phase=PX_SETUP_PIN;
    setup.detail[0]=0;
    memset(setup.pin,0,sizeof setup.pin);
    go_home(PX_TAB_MENU);
}

static void link_summary(lv_obj_t *list)
{
    int room=nest_room(setup.id);
    if(room<0) return;
    lv_obj_t *g=group(list,px_model()->rooms[room].name);
    lv_obj_set_style_pad_all(g,U(10),0);
    lv_obj_set_style_pad_row(g,U(9),0);
    bool info=setup.phase==PX_SETUP_LINK_INFO;
    hint(g,!info && *setup.detail ? S_LINK_LIVE : S_JOINED_NEST);
    button(g,PIXEON_ICON_CHATS,px_tr(S_LINK_CHAT),ui.W-U(40),U(38),BTN_MAIN,room_cb,(void *)(intptr_t)room);
    if(!info)return;
    int rule=-1;
    for(int i=0;i<PX_RULES;i++)
        if(rules[i].mode && !memcmp(rules[i].id,setup.id,8))rule=i;
    g=group(list,px_tr(S_TRUSTED));
    if(rule>=0) {
        unsigned mode=rules[rule].mode;
        cell(g,px_tr(mode==PX_NETWORK?S_LINK_FULL:mode==PX_TRUST?S_REMEMBER:S_BLOCK_NEST),
             "",rule_select,(void *)(intptr_t)rule);
    } else setting(g,px_tr(S_CHANNEL_ONLY),"",NULL);
    if(rule<0 || rules[rule].mode!=PX_BLOCK)
        cell(g,px_tr(S_LINK_AGAIN),"",retry_pin,NULL);
}

bool px_ui_registering(void) { return px_ui_config_open() && setup.registration; }

bool px_ui_take_pin(uint8_t id[8], char pin[7])
{
    if (!px_ui_registering() || setup.phase!=PX_SETUP_PAIRING || strlen(setup.pin)!=6) return false;
    memcpy(id,setup.id,8);
    memcpy(pin,setup.pin,7);
    memset(setup.pin,0,sizeof setup.pin);
    return true;
}

static void pin_key(lv_event_t *e)
{
    int key=(int)(intptr_t)lv_event_get_user_data(e);
    size_t n=strlen(setup.pin);
    if (key<0) {
        if (n!=6) return;
        setup.phase=PX_SETUP_PAIRING;
    } else if (!key) {
        if (n) setup.pin[n-1]=0;
    } else if (n<6) setup.pin[n]=(char)key;
    go_home(PX_TAB_MENU);
}

static void pin_pad(lv_obj_t *list)
{
    static const char keys[]="ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
    char title[30];
    snprintf(title,sizeof title,"%s · %02x%02x%02x%02x",setup.nest,setup.id[0],setup.id[1],setup.id[2],setup.id[3]);
    lv_obj_t *g=group(list,title);
    lv_obj_set_style_pad_all(g,U(7),0);
    lv_obj_set_style_pad_row(g,U(4),0);
    hint(g,S_PIN_HELP);
    int n=(int)strlen(setup.pin);
    pin_display(g,setup.pin);
    int unit=(ui.W-U(28))/8;
    for (int i=0;i<4;i++) {
        lv_obj_t *line=plain(g);
        lv_obj_set_size(line,lv_pct(100),U(32));
        center_row(line,U(1));
        for(int j=0;j<8;j++) {
            char k=keys[8*i+j];
            char c[2]={k,0};
            button(line,-1,c,unit-U(1),U(32),BTN_OUTLINE,pin_key,(void *)(intptr_t)k);
        }
    }
    lv_obj_t *line=plain(g);
    lv_obj_set_size(line,lv_pct(100),U(33));
    center_row(line,U(4));
    button(line,-1,px_tr(S_DELETE),unit*3,U(32),BTN_OUTLINE,pin_key,NULL);
    button(line,-1,px_tr(S_JOIN_GO),unit*4,U(32),n==6?BTN_MAIN:BTN_OUTLINE,pin_key,(void *)(intptr_t)-1);
}
