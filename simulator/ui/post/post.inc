/* Birb Post, included after Play. Demo routes never enter the radio queue. */
#include "pixeon/post.h"
#include <math.h>
#include "data.inc"

enum { B_DESK=100, B_WRITE, B_DRESS, B_PLACE, B_WORD, B_CONFIRM, B_ROUTE, B_GUEST, B_PASS,
       B_PASSPORT, B_MAP, B_COLLECTION, B_ALBUM, B_CARD, B_REVERSE, B_GIFTS, B_DETAIL, B_SETTINGS, B_FLAGS };
enum { B_BACK=300, B_SCENE, B_OUTFIT, B_GO, B_HOP, B_KEEP, B_FORWARD, B_STAMP, B_FRESH,
       B_SPIN, B_PREV, B_NEXT, B_LESS, B_MORE, B_SLOT, B_RANDOM, B_DONE, B_ART, B_LANG,
       B_REGION, B_ZOOM, B_SELECT, B_REACT, B_MODE, B_DESIGN, B_REMOVE, B_FAST, B_TURN, B_LEAVE, B_JOIN, B_POLL,
       B_PICK=500 };
static const char *const bp_titles[]={"Birb Post","Write a card","Dressing room","Postmark","Greeting",
    "Ready to fly?","On the wing","Visiting card","Stamp & pass","Passport","World map","Stamps",
    "Album","Postcard","Postmarks","Souvenirs","Stamp book","Private test","Choose flag"};
static const char *const bp_scenes[]={"Lantern Bay","Spring in Japan","Paris rooftops","Southern ice",
    "Desert sun","Windmills","Big Ben","Maple Lake","Pyramids","Harbour lights","Tea terraces","Balloon valley"};
static const char *const bp_tabs[]={"Feathers","Hat","Eyewear","Neck","Outfit","Back","Prop","Flag","Pose"};
static const char *const bp_regions[]={"Africa","Asia","Europe","North America","South America","Oceania","Antarctica","All places"};
static const char *const bp_reacts[]={"Love","Coo!","Wow","Sunny","Thanks","Safe flight"};
static bp_book_t book;
static struct {
    bool loaded, failed, passing, viewing, collected;
    int slot, region, offset, zoom, page, stop, place, lang, preset, gift;
    bp_stop_t add;
    bp_card_t edit;
} post;
static void bp_event(lv_event_t *e);
static void bp_save(void);
static void bp_root(int page);
#include "pilot.inc"
static void bp_save(void)
{
    post.failed=fld_io && fld_io(pb_send?4:3,&book,sizeof book,true)!=sizeof book;
}
static void bp_open(void)
{
    if (!post.loaded) {
        if (!fld_io || fld_io(pb_send?4:3,&book,sizeof book,false)!=sizeof book || !bp_book_valid(&book)) bp_init(&book);
        post.loaded=true;
    }
    post.lang=px_lang(); post.region=7; post.passing=post.viewing=false;
    fd.page=B_DESK;
}
static const char *bp_place_name(int i) { return i ? bp_flag[20+i] : "Air mail"; }
static void bp_line(int y,const char *fmt,...)
{
    char s[144]; va_list ap;
    va_start(ap,fmt); vsnprintf(s,sizeof s,fmt,ap); va_end(ap);
    lv_obj_t *o=st_text(fd.panel,s,120,y);
    lv_obj_set_width(o,U(230));
    lv_label_set_long_mode(o,LV_LABEL_LONG_MODE_DOTS);
    lv_obj_set_style_text_align(o,LV_TEXT_ALIGN_CENTER,0);
}
static void bp_btn(int id,const char *s,int x,int y,int w,int h,bool dark)
{
    lv_obj_t *o=button(fd.panel,-1,s,U(w),U(h),dark?BTN_MAIN:BTN_OUTLINE,bp_event,(void*)(intptr_t)id);
    lv_obj_set_pos(o,U(x),U(y));
    lv_obj_t *t=lv_obj_get_child(o,0);
    if(t && lv_obj_check_type(t,&lv_label_class)){
        lv_obj_set_width(t,U(w-7));
        lv_label_set_long_mode(t,LV_LABEL_LONG_MODE_DOTS);
        lv_obj_set_style_text_align(t,LV_TEXT_ALIGN_CENTER,0);
    }
}
static void bp_full(int id,const char*s,int y,bool dark){bp_btn(id,s,6,y,228,33,dark);}
static void bp_pair(int id,const char *s,int other,const char *t,int y)
{
    bp_btn(id,s,6,y,112,34,false);bp_btn(other,t,122,y,112,34,true);
}
static void bp_step(int y,const char *s)
{
    bp_btn(B_PREV,"<",6,y,36,33,false);bp_line(y+9,"%s",s);bp_btn(B_NEXT,">",198,y,36,33,false);
}
static void bp_image(int v,int x,int y,int scale)
{
    if (!px_pack_ok())return;
    lv_obj_t *mount=plain(fd.panel);
    lv_obj_set_pos(mount,U(x),U(y));
    lv_obj_set_size(mount,U(41*scale),U(38*scale));
    lv_obj_set_style_bg_color(mount,PX_SHADOW,0);
    lv_obj_set_style_bg_opa(mount,LV_OPA_COVER,0);
    lv_obj_t *img=art(mount,PIXEON_POST_STAMPS+v/15,v%15,U(scale));
    lv_obj_set_pos(img,0,0);
}
static const bp_card_t *bp_current(void)
{
    if(fd.page==B_DRESS)return &post.edit;
    if(fd.page==B_GUEST||fd.page==B_PASS)return &book.visitor;
    if(fd.page==B_CARD||fd.page==B_REVERSE||(fd.page==B_ROUTE && post.viewing))return &book.album[post.page];
    if(fd.page==B_ROUTE)return &book.flight;
    return &book.draft;
}
static int bp_at(const bp_card_t*c,int j){return j?c->stops[j-1].place:c->place;}
static int bp_km(int a,int b)
{
    if(!a||!b)return 0;
    const float r=0.001745329252f;
    float lat=bp_geo[a].lat*r,lat2=bp_geo[b].lat*r;
    float x=sinf((lat2-lat)/2),y=sinf((bp_geo[b].lon-bp_geo[a].lon)*r/2);
    float z=x*x+cosf(lat)*cosf(lat2)*y*y;
    return (int)(12742*asinf(sqrtf(z>1?1:z))+0.5f);
}
static int bp_distance(const bp_card_t*c)
{
    int km=0;
    for(int j=1;j<=c->count;j++)km+=bp_km(bp_at(c,j-1),bp_at(c,j));
    if(post.viewing && c->count)km+=bp_km(bp_at(c,c->count),c->place);
    return km;
}
static int bp_map_x(int i){return (bp_geo[i].lon+1800)*(post.zoom?431:215)/3600-((post.zoom==2||post.zoom==4)?216:0);}
static int bp_map_y(int i){return (900-bp_geo[i].lat)*(post.zoom?215:107)/1800-(post.zoom>=3?108:0);}
static void bp_scene(lv_event_t *e)
{
    lv_layer_t *l=lv_event_get_layer(e);lv_area_t a;lv_obj_get_coords(lv_event_get_target_obj(e),&a);
    int x=a.x1,y=a.y1;
    const bp_card_t *c=bp_current();
#define BP_RECT(X,Y,W,H,C) px_fill(l,x+U(X),y+U(Y),x+U((X)+(W))-1,y+U((Y)+(H))-1,C)
    if(fd.page==B_MAP||fd.page==B_ROUTE){
        px_art_draw(l,PIXEON_POST_MAPS,post.zoom,x,y,px_s,false);
        if(fd.page==B_ROUTE){
            for(int j=1;j<=c->count+(post.viewing?1:0);j++){
                int p=bp_at(c,j-1),q=j>c->count?c->place:bp_at(c,j);
                if(!p||!q)continue;
                int u=bp_map_x(p),v=bp_map_y(p),dx=bp_map_x(q)-u,dy=bp_map_y(q)-v;
                if(dx>108)dx-=216;
                if(dx< -108)dx+=216;
                int steps=LV_MAX(1,LV_MAX(abs(dx),abs(dy)));
                for(int k=0;k<steps;k+=3){
                    int X=(u+dx*k/steps+216)%216,Y=v+dy*k/steps;
                    BP_RECT(X,Y,2,1,PX_BLACK);
                }
            }
        }
        for(int j=0;j<=(fd.page==B_MAP?BP_PLACES:c->count);j++){
            int i=fd.page==B_MAP?j:bp_at(c,j);
            if(!i||(fd.page==B_MAP&&!book.visits[i]))continue;
            int u=bp_map_x(i),v=bp_map_y(i);
            if(u<0||v<0||u>=216||v>=108)continue;
            BP_RECT(u-2,v-2,5,5,PX_WHITE);BP_RECT(u-1,v-1,3,3,PX_BLACK);
            if(fd.page==B_ROUTE && j==c->count){BP_RECT(u-3,v-6,7,5,PX_BLACK);BP_RECT(u-2,v-5,5,3,PX_WHITE);}
        }
        if(fd.page==B_ROUTE && !post.viewing && !pb_send && fd.clock && fd.tick<12){
            int tx=bp_at(c,c->count),from=c->count?bp_at(c,c->count-1):0;
            int ax=from?bp_map_x(from):12, ay=from?bp_map_y(from):87;
            int bx=tx?bp_map_x(tx):199, by=tx?bp_map_y(tx):30;
            int t=(int)fd.tick;
            int dx=bx-ax;
            if(tx&&from&&dx>108)dx-=216;
            if(tx&&from&&dx< -108)dx+=216;
            int u=(ax+dx*t/11+216)%216-16,v=ay+(by-ay)*t/11-t*(11-t)/2-16;
            px_art_draw(l,PIXEON_SENDING,t%8,x+U(LV_CLAMP(0,u,184)),y+U(LV_CLAMP(0,v,76)),px_s,false);
        }
        return;
    }
    bool big=fd.page==B_DRESS;
    int s=big?2:1,ox=big?20:11,oy=big?0:40;
    if(!big)px_art_draw(l,PIXEON_POST_SCENES+c->scene/3,c->scene%3,x,y,px_s,false);
    bool flag=c->look[BP_FLAG]!=0, item=c->look[BP_ITEM]!=0;
    ox+=s*(flag?0:c->look[BP_ITEM]==6?3:item?8:19);
    int f=fd.clock?fd.tick%12:4, m=c->look[BP_POSE]*12+f;
    for(int i=bp_start[m];i<bp_start[m+1];i++){
        const bp_part_t *p=bp_parts+i;
        int id=bp_sheet[p->sheet].id,cols=bp_sheet[p->sheet].cols,index=p->offset;
        if((id==PIXEON_POST_HAND&&!flag&&!item)||(id==PIXEON_POST_POLE&&!flag))continue;
        if(p->slot>=0){
            int v=c->look[(int)p->slot];
            if(p->slot!=BP_PLUME && p->slot!=BP_POSE)v--;
            if(v<0)continue;
            index+=v;
        }
        int tx=x+U(ox+p->x*s),ty=y+U(oy+p->y*s);
        if(id==PIXEON_POST_FLAG){
            lv_area_t saved=l->_clip_area;
            for(int from=0,to=0;from<33;from=to){
                int dy=bp_waves[f][from];
                while(to<33 && bp_waves[f][to]==dy)to++;
                l->_clip_area.x1=LV_MAX(saved.x1,tx+U(from*s));
                l->_clip_area.x2=LV_MIN(saved.x2,tx+U(to*s)-1);
                if(l->_clip_area.x1<=l->_clip_area.x2)
                    px_art_draw(l,id+index/cols,index%cols,tx,ty+U(dy*s),U(s),false);
            }
            l->_clip_area=saved;
        }else px_art_draw(l,id+index/cols,index%cols,tx,ty,U(s),false);
    }
#undef BP_RECT
}
static void bp_stage(int y)
{
    bool map=fd.page==B_ROUTE||fd.page==B_MAP;
    if(!px_pack_ok()){bp_line(y+48,"Art pack unavailable");return;}
    lv_obj_t *o=fd.stage=plain(fd.panel);
    lv_obj_set_pos(o,U(12),U(y));lv_obj_set_size(o,U(216),U(map?108:fd.page==B_DRESS?128:120));
    lv_obj_add_event_cb(o,bp_scene,LV_EVENT_DRAW_MAIN,NULL);
    if(fd.page==B_ROUTE && !post.viewing && !pb_send && ui.prof->fast_partial){fd.tick=0;fld_watch(145);}
    if(!map && ui.prof->fast_partial && (fd.page==B_DRESS||fd.page==B_CARD||fd.page==B_WRITE||fd.page==B_GUEST))
        fld_watch(180);
}
static int bp_filter(int index)
{
    int n=0;
    for(int i=1;i<=BP_PLACES;i++){
        if(post.collected&&!book.visits[i])continue;
        if(post.region!=7 && bp_geo[i].region!=post.region)continue;
        if(n++==index)return i;
    }
    return index<0?n:0;
}
static void bp_list(void)
{
    int n=bp_filter(-1);char s[72];
    bp_full(B_REGION,bp_regions[post.region],5,false);
    if(fd.page==B_FLAGS)bp_full(B_PICK,"No flag",43,false);
    else if(fd.page==B_PLACE)bp_full(B_PICK,"Air mail  /  no place",43,false);
    else bp_full(B_MODE,post.collected?"Collected":"All stamps",43,false);
    for(int j=0;j<5;j++){
        int i=bp_filter(post.offset+j);
        if(!i)break;
        int y=83+49*j;
        bp_image(i,9,y,1);
        snprintf(s,sizeof s,"%s  %s",bp_codes[i],bp_place_name(i));
        bp_btn(B_PICK+i,s,55,y,178,39,book.visits[i]>0);
    }
    if(!n)bp_line(178,"No stamps here yet");
    snprintf(s,sizeof s,"%d / %d",post.offset/5+1,LV_MAX(1,(n+4)/5));bp_step(333,s);
}
static uint8_t bp_place(void){return post.passing?post.add.place:book.draft.place;}
static const char *bp_word(int i){return bp_phrases[i][post.lang];}
static void bp_render(void)
{
    const bp_card_t *c=bp_current();
    char s[128];
    topbar(bp_titles[fd.page-B_DESK],-1,fld_back,NULL);
    fd.panel=plain(ui.body);lv_obj_set_size(fd.panel,U(240),U(382));lv_obj_center(fd.panel);
    lv_obj_add_event_cb(fd.panel,fld_deleted,LV_EVENT_DELETE,NULL);
    if(pb_busy){bp_line(137,"Checking post...");return;}
    switch(fd.page){
    case B_DESK:
        bp_stage(5);
        bp_line(133,"%s",pb_send?(pb_note?pb_note:"Private test only"):"Local flights   /   Public post off");
        bp_full(book.active?B_ROUTE:B_WRITE,book.active?"Track my postcard":"Write a postcard",157,true);
        bp_pair(B_DRESS,"Dress up",B_FRESH,book.incoming?"Open visitor":pb_send?"Check post":"Try receiving",197);
        bp_pair(B_PASSPORT,"Passport",B_ALBUM,"Album",238);
        bp_pair(B_COLLECTION,"Stamps",B_MAP,"World map",279);
        if(pb_send)bp_full(B_SETTINGS,"Private test settings",323,false);
        else bp_line(331,"%u returned    /    %u places",(unsigned)book.serial,bp_places(&book));
        break;
    case B_WRITE:
        bp_stage(4);bp_step(130,bp_scenes[c->scene]);
        bp_full(B_WORD,bp_word(c->phrase),171,false);
        snprintf(s,sizeof s,"Postmark   /   %s",bp_place_name(c->place));
        bp_full(B_PLACE,s,211,false);
        bp_pair(B_DRESS,"Dress up",B_CONFIRM,"Preview",252);
        bp_line(303,"Only preset greetings and art");
        bp_line(328,"Flags and postmarks are optional");
        break;
    case B_DRESS:{
        bp_stage(0);
        bp_step(132,bp_tabs[post.slot]);
        int k=post.slot,v=c->look[k];
        bp_line(178,"%s",bp_labels[k][v]);
        bp_pair(B_LESS,"Previous",B_MORE,"Next",204);
        if(k==BP_FLAG)bp_pair(B_FLAGS,"Places",B_RANDOM,"Surprise me",246);
        else bp_pair(B_OUTFIT,"Outfit",B_RANDOM,"Surprise me",246);
        bp_pair(B_REMOVE,"Clear",B_DONE,"Wear it",288);
        bp_line(335,"Slot %d / 9    ·    %d / %d",k+1,v+1,bp_max[k]+1);
        break;
    }
    case B_FLAGS:case B_PLACE:case B_COLLECTION:bp_list();break;
    case B_WORD:
        bp_full(B_LANG,px_lang_name(post.lang),3,false);
        for(int i=0;i<6;i++){
            int j=post.offset+i;
            bp_full(B_PICK+j,bp_word(j),44+i*45,j==(post.passing?post.add.phrase:book.draft.phrase));
        }
        snprintf(s,sizeof s,"%d / 10",post.offset/6+1);bp_step(322,s);break;
    case B_CONFIRM:
        bp_stage(5);bp_line(139,"%s",bp_word(c->phrase));bp_image(c->place,99,168,1);
        bp_line(215,"%s",bp_place_name(c->place));
        if(pb_send){
            bp_line(238,"Private test group only");
            bp_line(260,"Your art and greeting will travel.");
            if(book.n==BP_ALBUM)bp_line(282,"Replaces oldest album card");
            if(book.joined)bp_pair(B_BACK,"Edit",B_GO,"Send to test",305);
            else bp_full(B_SETTINGS,"Review test access",305,true);
            break;
        }
        bp_line(242,"Eight simulated stops and home");
        bp_line(262,"Nothing leaves this birb.");
        if(book.n==BP_ALBUM)bp_line(282,"Replaces oldest album card");
        bp_pair(B_BACK,"Edit",B_GO,"Send locally",305);break;
    case B_ROUTE:{
        bp_stage(8);
        bp_line(126,"%d / 8 stops    ·    ~%d km",c->count,bp_distance(c));
        int j=c->count;
        bp_image(bp_at(c,j),99,153,1);
        bp_line(201,"%s",bp_place_name(bp_at(c,j)));
        bp_line(227,"%s",bp_word(j?c->stops[j-1].phrase:c->phrase));
        bp_line(255,j?bp_reacts[c->stops[j-1].reaction]:pb_send?"Awaiting return":"Ready for takeoff");
        if(post.viewing)bp_full(B_BACK,"Back to album",301,true);
        else if(pb_send)bp_full(B_POLL,"Check post",297,true);
        else if(j<8)bp_pair(B_FAST,"All stops",B_HOP,"Next stop",297);
        else bp_full(B_KEEP,"Welcome home",297,true);
        bp_line(344,"Approximate · marked legs only");break;
    }
    case B_GUEST:case B_CARD:
        bp_stage(6);bp_line(140,"%s",bp_word(c->phrase));bp_line(163,"%s",bp_place_name(c->place));
        bp_full(B_LANG,px_lang_name(post.lang),196,false);
        if(fd.page==B_GUEST){
            bp_line(243,pb_send?"Private test visitor":"A simulated visitor");
            bp_full(B_PASS,"Stamp & pass",286,true);
            bp_full(B_REMOVE,"Skip this card",327,false);
        }else{
            bp_pair(B_REVERSE,"Turn over",B_ROUTE,"Journey",239);
            snprintf(s,sizeof s,"Card %d / %d",post.page+1,book.n);bp_step(299,s);
        }
        break;
    case B_PASS:
        bp_image(bp_place(),79,14,2);bp_full(B_PLACE,bp_place_name(bp_place()),105,false);
        bp_full(B_WORD,bp_word(post.add.phrase),151,false);
        snprintf(s,sizeof s,"Reaction   /   %s",bp_reacts[post.add.reaction]);bp_full(B_REACT,s,197,false);
        bp_line(257,pb_send?"Private test group only":"This is a practice handoff.");
        bp_full(B_FORWARD,"Pass it on",295,true);break;
    case B_PASSPORT:{
        int count=0,regions=0;
        for(int i=0;i<12;i++)count+=(book.souvenirs>>i)&1;
        for(int i=1;i<=BP_PLACES;i++)if(book.visits[i])regions|=1<<bp_geo[i].region;
        if(px_pack_ok())fld_img(PIXEON_POST_BADGE,1,80,2,2);
        bp_line(89,"%u / 254 places",bp_places(&book));
        bp_line(113,__builtin_popcount((unsigned)regions)==1?"%d region    ·    %d / 12 souvenirs":"%d regions    ·    %d / 12 souvenirs",__builtin_popcount((unsigned)regions),count);
        int seen=0;
        for(int i=1;i<=BP_PLACES && seen<5;i++)if(book.visits[i])bp_image(i,7+46*seen++,147,1);
        if(!seen)bp_line(155,"Take your first flight!");
        bp_pair(B_COLLECTION,"Stamps",B_MAP,"World map",207);
        bp_pair(B_ALBUM,"Album",B_GIFTS,"Souvenirs",251);
        bp_line(312,"%s",bp_places(&book)>=50?"Sky explorer":book.serial>=3?"Frequent flyer":book.serial?"First flight":"New hatchling");
        break;
    }
    case B_GIFTS:{
        int i=post.gift;bool won=book.souvenirs&(1<<i);
        bp_image(255+i,38,4,4);
        bp_step(171,bp_scenes[i]);bp_line(225,won?"Collected!":"Return this design to earn it");
        bp_line(251,"Souvenir %d / 12",i+1);
        if(won)bp_full(B_DESIGN,"Wear souvenir outfit",299,true);
        break;
    }
    case B_MAP:{
        static const char*const z[]={"World","Northwest","Northeast","Southwest","Southeast"};
        bp_stage(12);bp_step(137,z[post.zoom]);bp_line(193,"%u places collected",bp_places(&book));
        bp_full(B_COLLECTION,"Browse stamps",236,true);bp_full(B_ALBUM,"My postcards",282,false);break;
    }
    case B_SETTINGS:
        bp_line(28,"Private test group");
        bp_line(77,"Your birb, optional place and");
        bp_line(98,"greeting go to other testers.");
        bp_line(142,"The service uses your account");
        bp_line(163,"to route cards. No direct replies.");
        bp_line(207,"Leaving cancels pending mail.");
        bp_full(book.joined?B_LEAVE:B_JOIN,book.joined?"Leave private test":"Join private test",262,true);
        bp_full(B_BACK,"Back",308,false);
        break;
    case B_DETAIL:
        bp_image(post.place,38,5,4);
        bp_line(174,"%s",bp_place_name(post.place));bp_line(205,"%s   /   %s",bp_codes[post.place],bp_regions[bp_geo[post.place].region]);
        bp_line(240,"%u visits",book.visits[post.place]);bp_full(B_BACK,"Back to stamps",308,true);break;
    case B_ALBUM:
        if(!book.n){bp_line(148,"No postcards home yet");bp_full(B_BACK,"Go back",213,true);}
        else{
            for(int j=0;j<6&&j+post.offset<book.n;j++){
                int i=j+post.offset;const bp_card_t *q=&book.album[i];
                snprintf(s,sizeof s,"#%u   %s",(unsigned)book.serial-i,bp_scenes[q->scene]);
                bp_image(255+q->scene,9,11+j*50,1);bp_btn(B_PICK+i,s,55,11+j*50,178,39,false);
            }
            snprintf(s,sizeof s,"%d / %d",1+post.offset/6,(book.n+5)/6);bp_step(321,s);
        }break;
    case B_REVERSE:{
        for(int j=0;j<=c->count;j++)bp_image(bp_at(c,j),8+(j%5)*45,8+(j/5)*44,1);
        int j=post.stop;
        bp_line(123,"%s",bp_place_name(bp_at(c,j)));
        bp_line(160,"%s",bp_word(j?c->stops[j-1].phrase:c->phrase));
        bp_line(190,"%s",j?bp_reacts[c->stops[j-1].reaction]:"Origin");
        snprintf(s,sizeof s,"%d / %d",j+1,c->count+1);bp_step(231,s);
        bp_full(B_LANG,px_lang_name(post.lang),288,false);break;
    }
    }
    if(post.failed)bp_line(364,"Could not save · memory only");
}
static int bp_cycle(int n,int delta,int count){return (n+delta+count)%count;}
static void bp_root(int page)
{
    fd.depth=page==B_DESK?0:1;
    fd.history[0]=B_DESK;
    fd.page=page;
    fld_refresh();
}
static void bp_event(lv_event_t *e)
{
    if (fd.pending || ui.play!=PLAY_FIELD || fd.app!=4) return;
    int id=(int)(intptr_t)lv_event_get_user_data(e);
    if(pb_busy)return;
    if(pb_send){
        if(id==B_JOIN){pb_submit(PB_JOIN);return;}
        if(id==B_LEAVE){pb_submit(PB_LEAVE);return;}
        if(id==B_GO||id==B_FORWARD||id==B_POLL||(id==B_FRESH&&!book.incoming)||(id==B_REMOVE&&fd.page==B_GUEST)){
            if(!book.joined){fld_push(B_SETTINGS);return;}
            if(book.receipt){bp_save();if(!post.failed)pb_submit(PB_KEEP);else fld_refresh();return;}
            pb_submit(id==B_GO?PB_SEND:id==B_FORWARD?PB_PASS:id==B_REMOVE?PB_SKIP:PB_CHECK);
            return;
        }
    }
    if(id==B_BACK){fld_pop();return;}
    if(id>=B_PICK){
        int n=id-B_PICK;
        if(fd.page==B_FLAGS){
            post.edit.look[BP_FLAG]=n?20+n:0;
            if(n)post.edit.look[BP_ITEM]=0;
        }else if(fd.page==B_PLACE){
            if(post.passing)post.add.place=n;else{book.draft.place=n;bp_save();}
        }else if(fd.page==B_WORD){
            if(post.passing)post.add.phrase=n;else{book.draft.phrase=n;bp_save();}
        }else if(fd.page==B_COLLECTION){post.place=n;fld_push(B_DETAIL);return;}
        else if(fd.page==B_ALBUM){post.page=n;fld_push(B_CARD);return;}
        fld_pop();return;
    }
    if(id>=B_DESK && id<=B_FLAGS){
        if(id==B_DRESS){post.edit=book.draft;post.slot=BP_HAT;}
        if(id==B_WORD){post.offset=(post.passing?post.add.phrase:book.draft.phrase)/6*6;}
        if(id==B_WRITE){post.passing=false;post.lang=px_lang();}
        if(id==B_PLACE||id==B_COLLECTION||id==B_FLAGS){post.region=7;post.offset=0;post.collected=id==B_COLLECTION&&bp_places(&book)>0;}
        if(id==B_ROUTE){post.viewing=fd.page==B_CARD;post.zoom=0;}
        if(id==B_MAP)post.zoom=0;
        if(id==B_PASS){post.add=(bp_stop_t){book.draft.place,25,0};post.passing=true;}
        if(id==B_REVERSE)post.stop=0;
        if(id==B_ALBUM)post.offset=0;
        fld_push(id);return;
    }
    int dir=(id==B_PREV||id==B_LESS)?-1:1;
    switch(id){
    case B_PREV:case B_NEXT:
        switch(fd.page){
        case B_WRITE:book.draft.scene=bp_cycle(book.draft.scene,dir,12);bp_save();break;
        case B_WORD:post.offset=bp_cycle(post.offset,dir*6,BP_WORDS);break;
        case B_DRESS:post.slot=bp_cycle(post.slot,dir,BP_SLOTS);break;
        case B_FLAGS:case B_PLACE:case B_COLLECTION:post.offset=5*bp_cycle(post.offset/5,dir,LV_MAX(1,(bp_filter(-1)+4)/5));break;
        case B_ALBUM:post.offset=6*bp_cycle(post.offset/6,dir,(book.n+5)/6);break;
        case B_CARD:post.page=bp_cycle(post.page,dir,book.n);break;
        case B_REVERSE:post.stop=bp_cycle(post.stop,dir,bp_current()->count+1);break;
        case B_GIFTS:post.gift=bp_cycle(post.gift,dir,12);break;
        case B_MAP:post.zoom=bp_cycle(post.zoom,dir,5);break;
        } break;
    case B_OUTFIT:post.preset=(post.preset+1)%12;memcpy(post.edit.look,bp_presets[post.preset],sizeof post.edit.look);break;
    case B_DESIGN:memcpy(book.draft.look,bp_presets[post.gift],sizeof book.draft.look);bp_save();bp_root(B_DESK);return;
    case B_RANDOM:
        for(int i=0;i<BP_SLOTS;i++)post.edit.look[i]=lv_rand(0,bp_max[i]);
        post.edit.look[lv_rand(0,1)?BP_ITEM:BP_FLAG]=0;
        if(lv_rand(0,1))post.edit.look[BP_EYES]=0;
        if(lv_rand(0,1))post.edit.look[BP_NECK]=0;
        break;
    case B_REMOVE:case B_MORE:case B_LESS:{
        if(fd.page==B_GUEST){book.incoming=0;bp_save();bp_root(B_DESK);return;}
        int k=post.slot;
        post.edit.look[k]=id==B_REMOVE?0:bp_cycle(post.edit.look[k],dir,bp_max[k]+1);
        if(k==BP_ITEM&&post.edit.look[k])post.edit.look[BP_FLAG]=0;
        if(k==BP_FLAG&&post.edit.look[k])post.edit.look[BP_ITEM]=0;
        break;}
    case B_DONE:book.draft=post.edit;bp_save();fld_pop();return;
    case B_REGION:post.region=(post.region+1)%8;post.offset=0;break;
    case B_MODE:post.collected=!post.collected;post.offset=0;break;
    case B_LANG:post.lang=(post.lang+1)%PX_LANGS;break;
    case B_REACT:post.add.reaction=(post.add.reaction+1)%BP_REACTIONS;break;
    case B_GO:
        if(bp_launch(&book)){post.viewing=false;post.zoom=0;bp_save();bp_root(B_ROUTE);}return;
    case B_HOP:case B_FAST:
        do {if(!bp_demo_hop(&book,lv_rand(1,0x7fffffff)))break;} while(id==B_FAST && book.flight.count<BP_HOPS);
        bp_save();break;
    case B_KEEP:
        if(bp_return(&book,&book.flight)){bp_save();post.page=post.offset=0;bp_root(B_CARD);}return;
    case B_FRESH:
        if(!book.incoming){bp_demo_guest(&book,lv_rand(1,0x7fffffff));bp_save();}
        post.lang=px_lang();fld_push(B_GUEST);return;
    case B_FORWARD:
        if(bp_pass(&book,post.add)){bp_save();post.passing=false;bp_root(B_PASSPORT);}return;
    }
    fld_refresh();
}
#ifdef PX_PACK_FILE
/* Simulator only: every greeting in every language has its glyphs and fits its button without being cut,
 * and every name fits a line. Returns how many do not, and says which. */
int px_ui_post_check(void)
{
    int bad=0;
    lv_font_glyph_dsc_t g;
    if(!px_pack_ok())return 0;                  /* the Chinese glyphs come with the pack */
    for(int lang=0;lang<PX_LANGS;lang++)for(int i=0;i<BP_WORDS;i++){
        const char *s=bp_phrases[i][lang];
        uint32_t at=0,cp;
        while((cp=lv_text_encoded_next(s,&at))!=0)if(cp>=32&&!lv_font_get_glyph_dsc(px_font(),&g,cp,0)){
            bad++;fprintf(stderr,"Post: no glyph for U+%04X in: %s\n",(unsigned)cp,s);
        }
        if(text_w(s)>U(221)){bad++;fprintf(stderr,"Post: greeting cut short by %d: %s\n",text_w(s)-U(221),s);}
    }
    for(int k=0;k<BP_SLOTS;k++)for(int v=0;v<=bp_max[k];v++)if(text_w(bp_labels[k][v])>U(230)){
        bad++;fprintf(stderr,"Post: name cut short by %d: %s\n",text_w(bp_labels[k][v])-U(230),bp_labels[k][v]);
    }
    return bad;
}
#endif
