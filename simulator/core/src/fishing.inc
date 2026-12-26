// Copyright (c) 2026 Kayden D'Mello | SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
/* Order is part of the catch card format and matches the rows of fishing-catch.png.
 * Game sizes in millimetres, mass in grams at the upper size, and pull at the reel. */
static const struct {
    const char *name;
    uint16_t min, max;
    uint32_t mass;
    uint8_t pull;
} shoal[] = {
    {"Rainbow trout",180,770,5500,22}, {"Brown trout",210,910,8900,23},
    {"Redfin perch",110,470,1800,20}, {"Murray cod",350,1480,45000,25},
    {"Australian bass",130,530,2900,21}, {"Common carp",200,990,14500,19},
    {"Channel catfish",170,1150,23000,20}, {"Freshwater eel",310,1400,7000,22},
    {"Arapaima",940,2800,175000,26},
    {"Tancho koi",220,820,8500,19}, {"Shiro Utsuri koi",230,890,10200,20},
    {"Kohaku koi",150,910,11000,21}, {"Butterfly koi",240,850,8100,20},
    {"Flathead",180,990,9200,20}, {"Snapper",190,1060,16300,23},
    {"Bream",140,550,2900,20}, {"Sand whiting",130,450,950,19},
    {"Pufferfish",80,450,2100,21}, {"Lionfish",120,420,1100,24},
    {"Stingray",400,1850,48000,25}, {"Seahorse",50,240,65,17},
    {"Tuna",440,2450,237000,24}, {"Mahi-mahi",360,1740,35000,23},
    {"Swordfish",1000,3800,420000,26}, {"Sailfish",960,3320,98000,25},
    {"Hammerhead",880,4100,340000,24}, {"Whale shark",2700,12400,16500000,26},
    {"Anglerfish",90,510,3400,22}, {"Viperfish",120,350,290,22},
    {"Gulper eel",300,930,1500,20}, {"Coelacanth",720,1920,88000,24},
    {"Giant oarfish",1400,8100,231000,26}, {"Blobfish",140,340,1850,10},
    {"Old boot",230,340,1150,17}
};
_Static_assert(sizeof shoal / sizeof shoal[0] == PX_SPECIES + 1, "catch table");
static const int waters[] = {0,9,13,21,27,33};

const char *px_catch_name(unsigned id)
{
    return px_new_catch(id) ? shoal[id-PX_CATCH_BASE].name : "";
}

int px_catch_water(unsigned id)
{
    for (int i=0; i<PX_WATERS; i++)
        if (id >= PX_CATCH_BASE+waters[i] && id < PX_CATCH_BASE+waters[i+1]) return i;
    return -1;
}

int px_catch_pick(int place, int bait, uint32_t roll)
{
    if ((unsigned)place >= PX_WATERS) return -1;
    if (roll % 100 == 0) return PX_BOOT;
    int first=waters[place], count=waters[place+1]-first;
    /* Last species in each habitat is elusive. Bait biases ordinary catches. */
    if (roll % 100 <= 4) return PX_CATCH_BASE+first+count-1;
    unsigned choice=roll/100;
    if (choice % 4 == 0) choice=(unsigned)bait;
    else choice/=4;
    return PX_CATCH_BASE+first+choice%(count-1);
}

static px_fish_t catch_traits(int id, uint32_t seed)
{
    int i=id-PX_CATCH_BASE;
    px_fish_t f={.body=id,.variant=seed&1};
    unsigned roll=(seed*2654435761u)>>16;
    f.stars=roll<655 ? 5 : roll<4588 ? 4 : roll<14418 ? 3 : roll<32768 ? 2 : 1;
    /* Rare palette rows have no boot. */
    f.feature=i==PX_SPECIES ? 0 : roll<180 ? 1 : roll<360 ? 2 : 0;
    if (i==PX_SPECIES || i==8 || i==26 || i==31 || i==32) f.stars=5;
    unsigned max=shoal[i].max;
    f.size=shoal[i].min+((seed>>1)%(max-shoal[i].min+1));
    uint64_t mass=shoal[i].mass;
    /* Scale one dimension at a time in fixed point, including whale sharks. */
    mass*=1000;
    for (int k=0;k<3;k++) mass=mass*f.size/max;
    f.grams=1+mass/1000;
    return f;
}

/* A gravity baseline follows slow turns. A pulse consumes the gesture until
 * the hand settles, so the return stroke cannot hook or wind a second time. */
bool px_flick_sample(px_flick_t *f, const int mg[3], uint32_t now, bool reeling)
{
    if (!f->ready || now-f->last>180) {
        *f=(px_flick_t){.ready=true,.quiet=now,.last=now,.fired=now};
        memcpy(f->base,mg,sizeof f->base);
        return false;
    }
    f->last=now;
    int peak=0, magnitude2=0;
    for (int i=0;i<3;i++) {
        int d=mg[i]-f->base[i];
        if (d>peak) peak=d;
        if (-d>peak) peak=-d;
        magnitude2+=d*d; /* ±2 g sensor, delta at most 4000 mg per axis */
        f->base[i]+=d/5;
    }
    if (reeling) {
        /* Latch the lull between pulls even if the cooldown hasn't expired.
         * Otherwise the next upswing can erase the lull and lose a whole
         * stroke. Use the combined acceleration for diagonal pulls. */
        if (magnitude2>130*130) f->quiet=now;
        else if (now-f->quiet>=60) f->armed=true;
        if (magnitude2<190*190 || !f->armed) return false;
    } else {
        if (peak>90) f->quiet=now;
        if (now-f->quiet>=120 && now-f->fired>=360) f->armed=true;
        if (!f->armed || peak<260) return false;
    }
    f->armed=false;
    /* Consume a rebound even if its tail lasts past the cooldown. */
    if (reeling && now-f->fired<240) return false;
    f->fired=now;
    return true;
}

void px_reel_start(px_reel_t *r, unsigned id, uint32_t seed, uint32_t now)
{
    *r=(px_reel_t){.changed=now,.reeled=now,.tension=37,.rhythm=(seed>>6)%3,
                   .pull=px_new_catch(id)?shoal[id-PX_CATCH_BASE].pull:20};
    r->effort=r->pull>=24 ? 20 : r->pull<=10 ? 50 : 25;
}

int px_reel_move(px_reel_t *r, int action, uint32_t now)
{
    /* Only the first half second after a pull is free. Waiting eases the
     * line, then loses it. The meter never depends on display frame rate. */
    if (now-r->reeled>560) {
        uint32_t n=(now-r->changed)/350;
        r->changed+=350*n;
        r->tension-=n>25 ? 100 : (int)n*4;
    }
    if (action==PX_REEL_EASE) r->tension-=17;
    if (r->tension<=0) return PX_SLACK;
    if (action==PX_REEL_PULL) {
        int before=r->tension;
        r->tension+=r->pull+((r->rhythm+r->strokes++)%3==0 ? 4 : 0);
        r->reeled=r->changed=now;
        if (r->tension>=100) return PX_SNAPPED;
        /* A stroke through the marked band wins more line. */
        r->progress+=before<=75 && r->tension>=35 ? r->effort : r->effort/2;
        if (r->progress>=100) { r->progress=100; return PX_LANDED; }
    }
    return PX_FIGHTING;
}
