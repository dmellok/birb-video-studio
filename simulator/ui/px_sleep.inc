/* Static four-ink illustrations. Change on a new lock, never on a timer wake. */
enum { NIGHT_ROOFS, NIGHT_RAIN, NIGHT_PEAKS, NIGHT_ORBIT, NIGHT_COAST, NIGHT_TRAIN, NIGHT_COUNT };
static uint8_t sleep_default,*sleep_index=&sleep_default;
void px_ui_sleep_memory(uint8_t *scene)
{
    sleep_index=scene?scene:&sleep_default;
    if (*sleep_index>=NIGHT_COUNT) *sleep_index=0;
}
typedef struct { lv_layer_t *layer; int x,y; } night_t;

/* The origin sits above the lock plate. Extend the scenery past both margins
 * for taller 540 x 960 displays. */
static void ink_rect(night_t d,int x,int y,int w,int h,int c)
{
    if (w<=0 || h<=0) return;
    lv_color_t colour=c==3?PX_WHITE:c==2?PX_LIGHT:c==1?PX_DARK:PX_BLACK;
    px_fill(d.layer,d.x+U(x),d.y+U(y),d.x+U(x+w)-1,d.y+U(y+h)-1,colour);
}
static void ink_disc(night_t d,int x,int y,int r,int c)
{
    int a=r;
    for(int i=0;i<=r;i++) {
        while(a*a+i*i>r*r) a--;
        ink_rect(d,x-a,y+i,2*a+1,1,c);
        if(i) ink_rect(d,x-a,y-i,2*a+1,1,c);
    }
}
static void ink_star(night_t d,int x,int y,int r,int c)
{
    ink_rect(d,x-r,y,2*r+1,1,c); ink_rect(d,x,y-r,1,2*r+1,c);
    if(r>=4) ink_rect(d,x-1,y-1,3,3,c);
}
static void ink_sky(night_t d,int n,int base)
{
    unsigned r=73+n*971;
    for(int i=0;i<65;i++){
        r=r*1664525u+1013904223u;
        int x=(int)(r%266)-13,y=(int)((r>>12)%295)-70;
        ink_star(d,x,y,i%6?0:2+i%3,base==2?0:3);
    }
}
static void ink_cloud(night_t d,int x,int y,int r,int c)
{
    ink_disc(d,x,y-r/2,r,c);
    ink_disc(d,x-r,y,r*2/3,c);ink_disc(d,x+r,y,r*3/4,c);
    ink_rect(d,x-2*r,y,4*r,r/2,c);
}
static void ink_roofs(night_t d,int base,int c)
{
    for(int i=0;i<15;i++) {
        int x=i*23-34,y=base-(i*29%61);
        ink_rect(d,x,y,22,412-y,c);
        ink_rect(d,x+4,y-5,10,6,c);
        if(i%3==1){ink_rect(d,x+8,y-24,1,20,c);ink_rect(d,x+4,y-21,10,1,c);}
        for(int k=0;k<3;k++) for(int j=0;j<7;j++)
            if((i+2*j+3*k)%5<2) ink_rect(d,x+3+k*6,y+6+j*9,3,4,c==2?3:2);
    }
}
static void ink_pine(night_t d,int x,int y,int h)
{
    ink_rect(d,x-2,y-h,4,h,0);
    for(int j=0;j<4;j++) for(int k=0;k<h/3;k++) {
        int a=k*(4+j)/10;
        ink_rect(d,x-a,y-h+j*h/6+k,a*2+1,1,k%8==6 && k<h/5?2:0);
    }
}
static void night_background(night_t d,int n)
{
    int sky=(int[]){0,2,1,0,2,3}[n];
    ink_rect(d,-20,-85,280,500,sky);
    if(n!=NIGHT_RAIN && n!=NIGHT_TRAIN && n!=NIGHT_COAST) ink_sky(d,n,sky);
    switch(n) {
    case NIGHT_ROOFS: /* crescent, washing lines and chimney pots */
        ink_disc(d,67,63,37,3); ink_disc(d,83,50,34,0);
        ink_cloud(d,221,88,18,1);ink_cloud(d,17,139,15,1);
        ink_roofs(d,255,1); ink_roofs(d,322,0);
        for(int i=-20;i<260;i++) ink_rect(d,i,114-(i-106)*(i-106)/630,1,2,2);
        for(int i=0;i<4;i++) {
            int x=150+20*i,y=114-(x-106)*(x-106)/630;
            ink_rect(d,x,y-2,3,6,3);
            for(int k=0;k<13;k++) ink_rect(d,x-5+k/2,y+2+k,13-2*(k/2),1,i%2?2:3);
        }
        break;
    case NIGHT_RAIN: /* cafe window */
        ink_roofs(d,222,1);
        for(int i=0;i<86;i++){
            int x=i*73%271-14,y=i*53%300-48;
            for(int j=0;j<5+i%5;j++) ink_rect(d,x-j/2,y+j,1,1,3);
            if(i%4==0) ink_rect(d,x-2,y+4,2,3,3);
        }
        for(int i=-1;i<3;i++) {
            int x=44+124*i;
            ink_rect(d,x,-88,8,375,0); ink_rect(d,x+2,-88,2,375,1);
        }
        ink_rect(d,-20,83,280,8,0);ink_rect(d,-20,89,280,1,3);
        ink_rect(d,57,-85,3,107,0);
        for(int k=0;k<25;k++) ink_rect(d,48-k,22+k,21+k*2,1,0);
        ink_disc(d,58,52,9,3);ink_rect(d,23,44,71,6,0);
        ink_rect(d,24,47,69,1,3);
        for(int i=0;i<3;i++)ink_rect(d,39+19*i,59+5*(i==1),2,6,3);
        break;
    case NIGHT_PEAKS: /* snowy mountains */
        ink_disc(d,169,58,34,3);
        for(int j=0;j<4;j++) {
            int x=(int[]){-9,149,60,232}[j],y=(int[]){98,79,47,101}[j];
            for(int k=0;k<212;k++) {
                int w=k+(k/6%3);
                ink_rect(d,x-w,y+k,w*2+1,1,2);
                ink_rect(d,x+k/3,y+k,w-k/3+1,1,0);
                if(k<32) ink_rect(d,x-w,y+k,w*2+1,1,3);
                else if(k<54) ink_rect(d,x-w,y+k,(54-k)*2,1,3);
                if(k>25 && k<48) ink_rect(d,x+k/2,y+k,48-k,1,3);
            }
        }
        for(int i=0;i<10;i++)ink_pine(d,i*31-19,302,90+i*51%88);
        for(int i=0;i<62;i++)ink_rect(d,i*31%244,45+i*73%192,2,2,3);
        ink_rect(d,-20,274,280,136,3);
        for(int i=0;i<4;i++) ink_disc(d,i*79,283,28,3);
        break;
    case NIGHT_ORBIT: /* Saturn and its little moons */
        ink_disc(d,77,70,37,3);
        for(int i=-30;i<=30;i+=12)ink_rect(d,53,68+i,47,3,2);
        for(int i=-62;i<=62;i++){
            int y=70-i/3+(62*62-i*i)/356;
            ink_rect(d,77+i,y-2,1,10,0);ink_rect(d,77+i,y,1,5,3);
        }
        ink_disc(d,196,98,13,2);ink_disc(d,191,94,4,1);ink_disc(d,201,103,3,1);
        for(int i=0;i<3;i++){
            int x=140+i*39,h=25+(i*67)%38;
            ink_rect(d,x,-88,1,h+88,1);
            for(int k=-7;k<=7;k++)ink_rect(d,x-(7-abs(k))/2,h+k,1+2*((7-abs(k))/2),1,3);
        }
        for(int j=0;j<3;j++)for(int i=0;i<6;i++)ink_cloud(d,i*65-32+j*13,284+j*26-i*37%27,27,1+j);
        ink_rect(d,-20,323,280,91,3);
        break;
    case NIGHT_COAST: /* sleepy harbour */
        ink_disc(d,69,96,41,3);ink_cloud(d,35,113,18,2);
        ink_rect(d,-20,155,280,245,1);
        for(int i=0;i<94;i++) {
            int y=159+i*37%139;
            ink_rect(d,i*89%268-15,y,3+i%18,1,i%2?0:2);
            if(i%2==0) ink_rect(d,43+i*39%44,y,7+i%21,2,3);
        }
        for(int i=0;i<85;i++) ink_rect(d,187-i/15,83+i,18+i/15*2,1,i%38<17?0:3);
        ink_rect(d,183,72,26,14,0);ink_rect(d,187,75,18,8,3);
        for(int i=0;i<12;i++)ink_rect(d,196-i,60+i,1+2*i,1,0);
        ink_rect(d,195,54,2,8,0);
        ink_cloud(d,202,174,18,0);
        for(int i=0;i<3;i++){
            int x=90+i*27,y=39+i*13%20;
            for(int j=-7;j<=7;j++)ink_rect(d,x+j,y-abs(j)/2,1,2,0);
        }
        break;
    case NIGHT_TRAIN: /* sleeper compartment */
        ink_rect(d,-20,-85,280,500,1); ink_rect(d,-20,15,280,245,0);
        ink_rect(d,-20,20,280,232,2); ink_rect(d,-20,24,280,223,0);
        ink_sky(d,n,0);ink_disc(d,166,88,31,3);ink_roofs(d,186,1);
        for(int i=0;i<14;i++)ink_rect(d,i*73%250,129+i*29%97,25+i%13,1,2);
        for(int j=0;j<2;j++) {
            int x=j?208:7;
            ink_rect(d,x,22,22,226,0);ink_rect(d,x+3,31,16,202,1);
            ink_rect(d,x+6,36,4,193,2);
        }
        ink_rect(d,-20,234,280,166,0);
        for(int i=-1;i<7;i++) {
            ink_rect(d,2+44*i,239,42,50,1);ink_rect(d,6+44*i,240,34,2,2);
            ink_rect(d,21+44*i,257,4,4,0);
        }
        break;
    }
}

static void night_perch(night_t d,int n,int base,bool visiting)
{
    if(n==NIGHT_ORBIT) {
        ink_cloud(d,100,base+29,26,3);ink_cloud(d,173,base+36,33,3);
    } else if(n==NIGHT_COAST) {
        /* A folded paper boat. */
        for(int i=0;i<60;i++) {
            int left=i*2/3;
            ink_rect(d,5+left,base+i,230-left*2,1,0);
            if(i>3 && i<55) ink_rect(d,11+left,base+i,218-left*2,1,3);
            if(i>3) ink_rect(d,120-i,base+i,2*i,1,2);
            ink_rect(d,120+i,base+i,2,1,0);
        }
        for(int i=0;i<4;i++) ink_rect(d,38+i*49,base+61+i%2*4,31,2,3);
    } else if(n==NIGHT_PEAKS) {
        ink_disc(d,50,base+26,26,2);ink_disc(d,188,base+27,26,2);
        ink_rect(d,50,base,139,53,2);
        ink_rect(d,-20,base+22,280,100,3);
        for(int i=0;i<21;i++) ink_rect(d,i*79%240,base+29+i*11%25,6,1,2);
    } else {
        ink_rect(d,-20,base,280,400-base,0);
        ink_rect(d,-20,base+3,280,5,3);
        ink_rect(d,-20,base+10,280,3,2);
        for(int i=0;i<4;i++) for(int j=-1;j<7;j++) {
            int x=j*56-27*(i%2);
            ink_rect(d,x,base+16+i*20,54,18,n==NIGHT_TRAIN?2:1);
            ink_rect(d,x+3,base+18+i*20,14,1,2);
        }
    }
    if(n==NIGHT_RAIN || n==NIGHT_TRAIN) {
        /* Reading pile. */
        for(int j=0;j<2;j++) {
            int y=base+16+22*j,x=35-j*13;
            ink_rect(d,x,y,146,21,0);ink_rect(d,x+4,y+4,142,13,3);
            ink_rect(d,x+18,y+10,128,1,2);
            ink_rect(d,x+117,y+8,9,20,0);ink_rect(d,x+119,y+9,5,16,2);
        }
        if(!visiting) {
            ink_disc(d,219,base-17,10,0);ink_disc(d,219,base-17,6,3);
            ink_rect(d,183,base-31,34,32,0);ink_rect(d,186,base-28,28,25,3);
            ink_rect(d,188,base-25,24,4,1); ink_rect(d,190,base-17,4,10,2);
            for(int i=0;i<22;i++)ink_rect(d,200+(i/4%2)*2,base-57+i,2,1,3);
        }
    }
}

/* A visitor stands clear of the host. Preserve the chosen clothing but use
 * the wardrobe's closed-eye nap pose for the host. No timer or motion. */
static void sleep_paint(lv_event_t *e)
{
    lv_layer_t *l=lv_event_get_layer(e);
    lv_obj_t *o=lv_event_get_target_obj(e);
    box_t *b=lv_obj_get_user_data(o);
    lv_area_t a; lv_obj_get_coords(o,&a);
    night_t d={l,a.x1+(ui.W-U(240))/2,a.y1+ui.H-U(400)};
    int n=b->frame,base=(int[]){285,278,280,265,272,286}[n];
    bool visiting=b->icon!=0;
    night_background(d,n);
    night_perch(d,n,base,visiting);
    int x=visiting?16:n==NIGHT_RAIN||n==NIGHT_TRAIN||n==NIGHT_COAST?24:36;
    int lift=n==NIGHT_ROOFS ? 12 : 0;
    draw_outfit(l,px_model()->outfit,d.x+U(x),d.y+U(base-155-lift),U(174),false,PX_BIRD_NAP);
    if(n==NIGHT_ROOFS) {
        /* Tuck the toes into the rim. Keep the twig tips outside the bird. */
        static const char *const nest[]={
            "      ##                                         ##    ##",
            " ##   #o#                                       #o#  ##o#",
            " #o### #o#           ##################       ##o####oo#",
            "  #ooo###o###########..................#######ooo##oo##",
            "   ###ooo##OOooooo....#################....ooo###oo##",
            " ##   ##oooo######oooooOOOOOOOOOOOOOOOOoooo###ooo##   ##",
            " #o######.##oooooo#######ooooooooo########ooooo##.####o#",
            "  #ooooo###OO#####oooooooo########ooooooOO#####OO###oo#",
            "   #####ooo##oooOO########ooOOOOOO#######oooooo##ooo##",
            "        ###oo#####oooOOooooo######ooooOOO####ooo####",
            "           ####oooooo#######ooooooo######oooo###",
            "               #####oooooooo########ooooo####",
            "                    #####################"
        };
        for(unsigned row=0;row<sizeof nest/sizeof nest[0];row++) {
            const char *line=nest[row];
            for(int i=0;line[i];) {
                int j=i+1;
                while(line[j]==line[i]) j++;
                char c=line[i];
                if(c!=' ') ink_rect(d,x+14+2*i,base-19+2*(int)row,2*(j-i),2,
                    c=='#'?0:c=='.'?1:c=='o'?2:3);
                i=j;
            }
        }
    } else if(n==NIGHT_ORBIT || n==NIGHT_PEAKS) {
        for(int i=0;i<6;i++)ink_disc(d,x+23+21*i,base+11+i*7%12,17+i%3*4,3);
        if(n==NIGHT_PEAKS) for(int i=0;i<7;i++) ink_star(d,35+i*24,base+14+i%3*5,2,2);
    } else if(n==NIGHT_COAST) {
        for(int j=0;j<23;j++) {
            ink_rect(d,5+j*2/3,base+j,230-2*(j*2/3),1,0);
            if(j>=3)ink_rect(d,11+j*2/3,base+j,218-2*(j*2/3),1,3);
            if(j>=3)ink_rect(d,120-j,base+j,2*j,1,2);
            ink_rect(d,120+j,base+j,2,1,0);
        }
    } else {
        /* A padded cafe cushion, or the end of the sleeper berth. */
        int colour=n==NIGHT_RAIN?3:2;
        for(int j=0;j<2;j++) {
            int r=10-3*j, ink=j?colour:0;
            ink_disc(d,x+26,base+4,r,ink);ink_disc(d,x+141,base+4,r,ink);
            ink_rect(d,x+26,base+4-r,115,2*r+1,ink);
        }
        for(int i=0;i<9;i++) ink_rect(d,x+32+13*i,base+4,5,2,1);
    }
    /* Small hand-pixelled z's in a contrasting two-ink edge. */
    for(int i=0;i<3;i++) {
        int s=i==2?3:i+1, zx=x+130+i*12,zy=base-lift-85-i*21;
        for(int k=0;k<2;k++)for(int j=0;j<5;j++) {
            int a=k?0:1;
            ink_rect(d,zx+(j>0&&j<4?(4-j)*s:0)-a,zy+j*s-a,(j==0||j==4?5:1)*s+2*a,s+2*a,k?3:0);
        }
    }
    if(visiting) {
        /* Use the light top of the ledge, not its dark back edge. Both
         * feet have to land on the same surface, even on the curved cloud. */
        int ground=base+6;
        if(n==NIGHT_ORBIT) {
            ink_disc(d,200,base+23,22,3);
            ink_disc(d,218,base+32,17,3);
            ink_rect(d,170,base+18,52,30,3);
        }
        if(n==NIGHT_PEAKS || n==NIGHT_ORBIT) ink_rect(d,183,base+2,31,6,3);
        if(px_greys>=4) ink_rect(d,188,ground,24,1,2);
        dressed_bird(l,b->outfit,d.x+U(178),d.y+U(ground-57),U(58),true);
        if (b->icon==PX_HELLO_VISIT)
            px_art_draw(l,PIXEON_ENVELOPE,PX_ART_SMALL,d.x+U(186),d.y+U(ground-87),U(2),false);
        else {
            ink_rect(d,187,ground-76,25,21,3);
            hello_stamp(l,d.x+U(192),d.y+U(ground-73),U(2),hello_burst);
        }
    }
}

static void sleep_display(lv_obj_t *parent,bool advance,const px_msg_t *guest)
{
    if (advance) *sleep_index=(uint8_t)((*sleep_index+1)%NIGHT_COUNT);
    box_t *b;
    lv_obj_t *o=box(parent,K_SCENE,&b);
    b->frame=*sleep_index;
    b->icon=guest ? guest->card->hello : 0;
    if (guest) memcpy(b->outfit,portrait_of(guest),6);
    lv_obj_set_size(o,ui.W,ui.H);
    lv_obj_add_event_cb(o,sleep_paint,LV_EVENT_DRAW_MAIN,NULL);
}
