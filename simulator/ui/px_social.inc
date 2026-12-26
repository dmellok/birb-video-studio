/* Board interiors are 216 logical pixels. Only finished turns cross the radio.
 * Looking at your boats, listening and choosing a stamp are local actions. */
static void social_tile(lv_layer_t *l,int x,int y,int size,int radius)
{
    lv_area_t a={x,y,x+U(size)-1,y+U(size)-1};
    px_frame(l,&a,radius,PX_BLACK,PX_WHITE);
}

static void sonar_draw(lv_layer_t *l,const px_game_t *g,int x,int y)
{
    const px_board_t *f=&g->four;
    int owner=ui.fleet_home ? g->seat : 1-g->seat;
    for (int p=0;p<36;p++) {
        int a=x+U(12+32*(p%6)),b=y+U(24+32*(p/6));
        int ship=px_sea_ship(f,owner,p);
        bool shot=px_sea_shot(f,1-owner,p);
        int id=PIXEON_SEA_EMPTY;
        if (shot && ship) id=px_sea_sunk(f,owner,ship) ? PIXEON_SEA_SUNK : PIXEON_SEA_HIT;
        else if (shot) id=PIXEON_SEA_MISS;
        else if (ship && (ui.fleet_home || f->state==PX_FOUR_WON)) {
            bool left=p%6 && px_sea_ship(f,owner,p-1)==ship;
            bool right=p%6<5 && px_sea_ship(f,owner,p+1)==ship;
            bool up=px_sea_ship(f,owner,p-6)==ship;
            bool down=px_sea_ship(f,owner,p+6)==ship;
            if (left || right) id=left ? (right ? PIXEON_SEA_HORIZONTAL : PIXEON_SEA_RIGHT) : PIXEON_SEA_LEFT;
            else id=up ? (down ? PIXEON_SEA_VERTICAL : PIXEON_SEA_BOTTOM) : PIXEON_SEA_TOP;
        }
        stamp(l,id,a+U(16),b+U(16),2*px_s);
        if (shot && !ship && px_sea_near(f,owner,p)) {
            lv_area_t ring={a+U(7),b+U(7),a+U(25)-1,b+U(25)-1};
            px_frame(l,&ring,5,PX_BLACK,PX_WHITE);
            px_fill(l,a+U(14),b+U(14),a+U(18)-1,b+U(18)-1,PX_BLACK);
        }
        if (f->last_col==p && f->last_row==1-owner) corners(l,a+U(1),b+U(1),U(30),2);
    }
    for (int i=0;i<=6;i++) for (int j=0;j<=6;j++) {
        int a=x+U(12+32*i),b=y+U(24+32*j);
        px_fill(l,a-U(1),b-U(1),a+U(1)-1,b+U(1)-1,PX_BLACK);
    }
}

static void boxes_draw(lv_layer_t *l,const px_board_t *f,int x,int y)
{
    x+=U(12); y+=U(12);
    for (int i=0;i<16;i++) {
        int v=px_board_at(f,i+40);
        if (v) stamp(l,PIXEON_BOXES_SEAT_0+v-1,x+U(24+48*(i%4)),y+U(24+48*(i/4)),2*px_s);
    }
    for (int p=0;p<40;p++) {
        bool vertical=p>=20;
        int a=x+U(48*(vertical ? (p-20)%5 : p%4));
        int b=y+U(48*(vertical ? (p-20)/5 : p/4));
        int v=px_board_at(f,p);
        if (!v) {
            for (int i=8;i<=40;i+=8) {
                int u=a+(vertical ? 0 : U(i)),w=b+(vertical ? U(i) : 0);
                px_fill(l,u,w,u+U(1)-1,w+U(1)-1,PX_BLACK);
            }
        } else {
            int t=U(f->last_col==p ? 3 : 2);
            px_fill(l,a-t,b-t,a+t+(vertical ? 0 : U(48))-1,b+t+(vertical ? U(48) : 0)-1,PX_BLACK);
            if (v==2) px_fill(l,a-U(1),b-U(1),a+U(vertical ? 1 : 49)-1,b+U(vertical ? 49 : 1)-1,PX_WHITE);
        }
    }
    for (int i=0;i<25;i++) {
        int a=x+U(48*(i%5)),b=y+U(48*(i/5));
        px_fill(l,a-U(4),b-U(4),a+U(4)-1,b+U(4)-1,PX_BLACK);
    }
}

static void reversi_draw(lv_layer_t *l,const px_game_t *g,int x,int y)
{
    for (int p=0;p<36;p++) {
        int a=x+U(36*(p%6)), b=y+U(36*(p/6)), v=px_board_at(&g->four,p);
        if (p%6) px_fill(l,a,b,a+U(1)-1,b+U(36)-1,PX_BLACK);
        if (p>=6) px_fill(l,a,b,a+U(36)-1,b+U(1)-1,PX_BLACK);
        if (v) stamp(l,PIXEON_BOXES_SEAT_0+v-1,a+U(18),b+U(18),2*px_s);
        else if (px_game_my_turn(g) && px_board_legal(&g->four,g->kind,p)) {
            lv_area_t dot={a+U(15),b+U(15),a+U(22)-1,b+U(22)-1};
            px_rrect(l,&dot,2,PX_BLACK);
        }
        if (g->four.last_col==p) corners(l,a+U(2),b+U(2),U(33),2);
    }
}

static void pairs_draw(lv_layer_t *l,const px_board_t *f,int x,int y)
{
    static const uint8_t faces[]={PIXEON_LOVE,PIXEON_PARTY,PIXEON_COOL,PIXEON_ZZZ,
                                  PIXEON_SHOOK,PIXEON_POPCORN,PIXEON_ANGEL,PIXEON_DETECTIVE};
    for (int p=0;p<16;p++) {
        int a=x+U(54*(p%4)), b=y+U(54*(p/4));
        bool found=f->space[16+p], last=ui.selected<0 && (p==f->last_row || p==f->last_col);
        bool open=found || last || p==ui.selected;
        lv_area_t card={a+U(3),b+U(3),a+U(51)-1,b+U(51)-1};
        if (!found) px_card(l,&card,4,PX_BLACK,PX_WHITE);
        if (open) {
            int id=faces[f->space[p]&7];
            px_art_draw(l,id,pixeon_emoji[id].poster_frame,a+U(10),b+U(10),px_s,false);
            if (p==ui.selected || last) corners(l,a+U(1),b+U(1),U(51),2);
        } else {
            lv_area_t back={a+U(7),b+U(7),a+U(45)-1,b+U(45)-1};
            px_shade(l,&back);
            stamp(l,PIXEON_EGG_RING,a+U(26),b+U(26),px_s*3/2);
        }
    }
}

static void play_duet(const px_board_t *f, bool newest)
{
    static const uint8_t scale[]={4,6,8,9,11,13,15,16,0};
    uint8_t notes[16];
    if (!f->moves || f->moves>16) return;
    for (int i=0;i<f->moves;i++) notes[i]=PX_NOTE(scale[f->space[i]%9],1);
    if (newest) hear(notes+f->moves-1,1,24);
    else hear(notes,f->moves,24);
}

static void duet_draw(lv_layer_t *l,const px_board_t *f,int x,int y)
{
    for (int i=0;i<16;i++) {
        int a=x+U(4+13*i);
        if (i%4==0) {
            lv_area_t bar={a,y+U(4),a+U(51)-1,y+U(98)-1};
            px_shade(l,&bar);
        }
        px_fill(l,a+U(2),y+U(94),a+U(11)-1,y+U(95)-1,PX_BLACK);
        if (i==f->moves) px_fill(l,a+U(1),y+U(92),a+U(12)-1,y+U(97)-1,PX_BLACK);
        if (i>=f->moves) continue;
        int note=f->space[i];
        if (note==8) px_fill(l,a+U(4),y+U(52),a+U(9)-1,y+U(54)-1,PX_BLACK);
        else {
            int b=y+U(77-10*note);
            px_fill(l,a+U(1),b,a+U(12)-1,b+U(10)-1,PX_BLACK);
            if (i&1) px_fill(l,a+U(3),b+U(2),a+U(10)-1,b+U(8)-1,PX_WHITE);
        }
    }
    for (int i=0;i<8;i++) {
        int a=x+U(27*i);
        lv_area_t key={a+U(1),y+U(103),a+U(27)-1,y+U(172)-1};
        px_card(l,&key,2,PX_BLACK,PX_WHITE);
        px_fill(l,a+U(9),y+U(158-5*i),a+U(16)-1,y+U(164-5*i)-1,PX_BLACK);
    }
    for (int i=1;i<7;i++) if (i!=3)
        px_fill(l,x+U(27*i-5),y+U(104),x+U(27*i+5)-1,y+U(122)-1,PX_BLACK);
    for (int i=0;i<2;i++) {
        int a=x+U(108*i),w,h;
        lv_area_t key={a+U(2),y+U(176),a+U(106)-1,y+U(214)-1};
        px_card(l,&key,3,PX_BLACK,PX_WHITE);
        px_icon_t ic=i ? PX_IC_PLAYBACK : PX_IC_REST;
        px_icon_size(ic,px_s,&w,&h);
        px_icon_draw(l,ic,px_s,a+U(53)-w/2,y+U(194)-h/2,PX_BLACK);
    }
}

static void patch_draw(lv_layer_t *l,int a,int b,int motif)
{
    static const uint8_t bits[][8]={
        {0x00,0x66,0xff,0xff,0x7e,0x3c,0x18,0x00},
        {0x00,0xc3,0xe7,0x66,0x18,0x18,0x18,0x7e},
        {0x18,0x24,0x5a,0xbd,0xbd,0x5a,0x24,0x18},
        {0x18,0x18,0x3c,0xff,0xff,0x3c,0x18,0x18},
        {0x00,0x18,0x3c,0x7e,0x66,0x7e,0x3c,0x00},
        {0x66,0xff,0xdb,0x7e,0x7e,0xdb,0xff,0x66}
    };
    for (int j=0;j<8;j++) for (int i=0;i<8;i++) if (bits[motif%6][j] & (128>>i))
        px_fill(l,a+U(i*3),b+U(j*3),a+U(i*3+3)-1,b+U(j*3+3)-1,PX_BLACK);
}

static void quilt_draw(lv_layer_t *l,const px_board_t *f,int x,int y)
{
    for (int i=0;i<6;i++) {
        int a=x+U(36*i);
        social_tile(l,a+U(1),y+U(1),34,3);
        patch_draw(l,a+U(6),y+U(6),i);
        if (i==ui.selected) corners(l,a,y,U(36),3);
    }
    for (int p=0;p<25;p++) {
        int a=x+U(23+34*(p%5)),b=y+U(42+34*(p/5));
        lv_area_t tile={a,b,a+U(33)-1,b+U(33)-1};
        if (p&1) px_shade(l,&tile);
        else px_frame(l,&tile,1,PX_BLACK,PX_WHITE);
        if (f->space[p]) patch_draw(l,a+U(5),b+U(5),f->space[p]-1);
        if (p==f->last_col && f->state==PX_FOUR_OPEN) corners(l,a,b,U(33),2);
    }
}

static void social_tap(const px_game_t *g,int x,int y)
{
    if (g->kind==PX_GAME_SONAR && y<24) {
        ui.fleet_home=x>=108;
        go_play();
        return;
    }
    if (g->kind==PX_GAME_DUET && (y<100 || (y>=174 && x>=108))) {
        play_duet(&g->four,false);
        return;
    }
    if (!px_game_my_turn(g)) return;
    switch (g->kind) {
    case PX_GAME_SONAR:
        if (!ui.fleet_home && x>=12 && x<204) play_at((y-24)/32*6+(x-12)/32);
        break;
    case PX_GAME_BOXES: {
        int c=(x+12)/48, r=(y+12)/48;
        int dx=LV_ABS(x-12-48*c),dy=LV_ABS(y-12-48*r);
        if (dx>dy+3 && x>=12 && x<204) play_at(r*4+(x-12)/48);
        if (dy>dx+3 && y>=12 && y<204) play_at(20+(y-12)/48*5+c);
        break;
    }
    case PX_GAME_REVERSI: play_at(y/36*6+x/36); break;
    case PX_GAME_PAIRS: {
        int p=y/54*4+x/54;
        if (g->four.space[16+p]) break;
        if (ui.selected<0) { ui.selected=p; go_play(); }
        else if (p!=ui.selected) play_at(ui.selected*16+p);
        break;
    }
    case PX_GAME_DUET:
        if (y>=103 && y<172) play_at(x/27);
        else if (y>=176 && x<108) play_at(8);
        break;
    case PX_GAME_QUILT:
        if (y<36) { ui.selected=x/36; go_play(); }
        else if (ui.selected>=0 && x>=23 && x<193 && y>=42 && y<212)
            play_at(ui.selected*25+(y-42)/34*5+(x-23)/34);
        break;
    }
}
