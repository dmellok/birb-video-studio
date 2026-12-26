/* Changes are staged until Save. Never use these cosmetic bits as a peer ID. */
static unsigned outfit_count(int slot);
static bool outfit_valid(const uint8_t *v);
static bool (*save_profile)(const char *, const uint8_t *);
void px_ui_on_profile(bool (*save)(const char *, const uint8_t *)) { save_profile=save; }
static bool invalid_name;
static struct {
    char name[PX_NAME_MAX+1];
    uint8_t outfit[6];
    int rack, page;
    bool failed;
} fitting;
static void profile_begin(void)
{
    strcpy(fitting.name,px_model()->name);
    fitting.rack=-1;
    memcpy(fitting.outfit,px_model()->outfit,6);
    if (!outfit_valid(fitting.outfit)) memset(fitting.outfit,0,6);
    fitting.failed=false;
}

static void profile_edit(lv_event_t *e)
{
    (void)e;
    invalid_name=false;
    ui.form=FORM_BIRB;
    strcpy(ui.entry,fitting.name);
    go_join();
}

static void profile_return(lv_event_t *e)
{
    (void)e;
    ui.form=FORM_ROOM;
    ui.entry[0]=0;
    invalid_name=false;
    go_home(PX_TAB_MENU);
}

static void profile_adjust(lv_event_t *e)
{
    int option=(int)(intptr_t)lv_event_get_user_data(e);
    if (option==-1) memset(fitting.outfit,0,6);
    else if (option==-2) {
        for(int i=0;i<6;i++) fitting.outfit[i]=lv_rand(0,outfit_count(i)-1);
        fitting.outfit[lv_rand(2,3)]=0;
    } else {
        int i=option/2, n=outfit_count(i);
        fitting.outfit[i]=(fitting.outfit[i]+(option%2 ? 1 : n-1))%n;
    }
    fitting.failed=false;
    go_home(PX_TAB_MENU);
}

static void profile_commit(lv_event_t *e)
{
    (void)e;
    px_model_t *m=px_model();
    fitting.failed=save_profile && !save_profile(fitting.name,fitting.outfit);
    if (fitting.failed) cue(PX_SND_FAILED);
    else {
        strcpy(m->name,fitting.name);
        memcpy(m->outfit,fitting.outfit,6);
        ui.menu=0;
    }
    go_home(PX_TAB_MENU);
}

static void fitting_draw(lv_event_t *e)
{
    lv_area_t a;
    lv_obj_get_coords(lv_event_get_target_obj(e),&a);
    int value=(int)(intptr_t)lv_event_get_user_data(e);
    uint8_t slots[6]; memcpy(slots,fitting.outfit,6);
    if (value>=0 && fitting.rack>=0) slots[fitting.rack]=value;
    int s=lv_area_get_height(&a);
    dressed_bird(lv_event_get_layer(e),slots,a.x1+(lv_area_get_width(&a)-48*s/58)/2,a.y1,s,false);
}

static void rack_click(lv_event_t *e)
{
    int id=(int)(intptr_t)lv_event_get_user_data(e);
    if (id>=100) {
        fitting.rack=id-100;
        fitting.page=fitting.outfit[fitting.rack]/12;
    } else if (id<0) {
        int pages=(outfit_count(fitting.rack)+11)/12;
        fitting.page=(fitting.page+pages+(id==-1?-1:1))%pages;
    } else {
        if(fitting.rack<0) return;
        fitting.outfit[fitting.rack]=id;
        fitting.rack=-1;
    }
    go_home(PX_TAB_MENU);
}

static const px_str_t wardrobe_labels[]={S_COAT,S_HAT,S_GLASSES,S_COLLAR,S_OUTFIT,S_PACK};
static void build_rack(lv_obj_t *list,int w)
{
    int count=outfit_count(fitting.rack), start=fitting.page*12;
    lv_obj_t *head=plain(list);
    lv_obj_set_size(head,w,U(37));
    char title[72];
    snprintf(title,sizeof title,"%s  %d/%d",px_tr(wardrobe_labels[fitting.rack]),1+fitting.page,(count+11)/12);
    lv_obj_center(label(head,title));
    if(count>12) for(int k=0;k<2;k++)
        lv_obj_align(button(head,-1,k?">":"<",U(37),U(31),BTN_OUTLINE,rack_click,(void *)(intptr_t)(-1-k)),
                     k?LV_ALIGN_RIGHT_MID:LV_ALIGN_LEFT_MID,0,0);
    lv_obj_t *tray=plain(list);
    int pitch=LV_MIN(U(75),(lv_obj_get_height(list)-U(37))/4);
    lv_obj_set_size(tray,w,4*pitch);
    for(int j=0;j<12 && start+j<count;j++) {
        box_t *b;
        lv_obj_t *tile=box(tray,K_ROW,&b);
        b->outline=true; b->checked=start+j==fitting.outfit[fitting.rack];
        lv_obj_set_size(tile,w/3,pitch-U(1));
        lv_obj_set_pos(tile,(j%3)*(w/3),(j/3)*pitch);
        pressable(tile,rack_click,(void *)(intptr_t)(start+j));
        lv_obj_t *img=plain(tile);
        lv_obj_set_size(img,w/3,pitch-U(17));
        lv_obj_add_event_cb(img,fitting_draw,LV_EVENT_DRAW_MAIN,(void *)(intptr_t)(start+j));
        char number[8]; snprintf(number,sizeof number,"%d",start+j+1);
        lv_obj_align(label(tile,number),LV_ALIGN_BOTTOM_MID,0,-U(2));
    }
}

static void build_profile(lv_obj_t *list)
{
    int w=ui.W-U(12);
    if (fitting.rack>=0) { build_rack(list,w); return; }
    lv_obj_t *top=plain(list);
    lv_obj_set_size(top,w,U(101));
    {
        lv_obj_t *bird=plain(top);
        lv_obj_set_size(bird,U(86),U(87));
        lv_obj_align(bird,LV_ALIGN_LEFT_MID,0,0);
        lv_obj_add_event_cb(bird,fitting_draw,LV_EVENT_DRAW_MAIN,(void *)(intptr_t)-1);
    }
    lv_obj_t *edit=button(top,PIXEON_PENCIL,fitting.name,w-U(92),U(33),BTN_OUTLINE,profile_edit,NULL);
    fit_line(lv_obj_get_child(edit,-1),w-U(120));
    lv_obj_align(edit,LV_ALIGN_TOP_RIGHT,0,U(17));
    int bw=(w-U(96))/2;
    lv_obj_align(button(top,-1,px_tr(S_MIX),bw,U(30),BTN_OUTLINE,profile_adjust,(void *)(intptr_t)-2),
                 LV_ALIGN_TOP_RIGHT,-bw-U(4),U(56));
    lv_obj_align(button(top,-1,px_tr(S_ORIGIN),bw,U(30),BTN_OUTLINE,profile_adjust,(void *)(intptr_t)-1),
                 LV_ALIGN_TOP_RIGHT,0,U(56));
    int row_h=LV_MIN(U(33),(lv_obj_get_height(list)-U(143))/6);
    lv_obj_t *g=card(list);
    for(int i=0;i<6;i++) {
        lv_obj_t *row=plain(g);
        lv_obj_set_size(row,lv_pct(100),row_h);
        lv_obj_align(button(row,-1,px_tr(wardrobe_labels[i]),w-U(126),U(27),BTN_FLAT,rack_click,
                                 (void *)(intptr_t)(100+i)),LV_ALIGN_LEFT_MID,0,0);
        char count[8];
        snprintf(count,sizeof count,"%u/%u",1u+fitting.outfit[i],outfit_count(i));
        lv_obj_t *number=label(row,count);
        lv_obj_set_width(number,U(43));
        lv_obj_set_style_text_align(number,LV_TEXT_ALIGN_CENTER,0);
        lv_obj_align(number,LV_ALIGN_RIGHT_MID,-U(37),0);
        for(int k=0;k<2;k++)
            lv_obj_align(button(row,-1,k?">":"<",U(35),U(27),BTN_OUTLINE,profile_adjust,
                                (void *)(intptr_t)(2*i+k)),LV_ALIGN_RIGHT_MID,k?-U(3):-U(78),0);
    }
    lv_obj_t *line=plain(list);
    lv_obj_set_size(line,w,U(36));
    lv_obj_align(button(line,-1,px_tr(S_SAVE),w-U(7),U(31),BTN_MAIN,profile_commit,NULL),LV_ALIGN_CENTER,U(2),0);
    if (fitting.failed) lv_obj_center(label(list,px_tr(S_FIT_ERROR)));
}
