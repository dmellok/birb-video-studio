/* Shared games. Both seats derive the same board from the invite, including
 * the hidden tiles. The hiding is for friendly play, not cheat prevention. */
static uint32_t deal(uint32_t *s)
{
    *s ^= *s << 13;
    *s ^= *s >> 17;
    *s ^= *s << 5;
    return *s;
}

int px_sea_ship(const px_board_t *g, int owner, int p)
{
    if ((unsigned)p >= 36 || (unsigned)owner > 1) return 0;
    return (g->space[p] >> (owner * 2)) & 3;
}

bool px_sea_shot(const px_board_t *g, int attacker, int p)
{
    return (unsigned)p < 36 && (unsigned)attacker < 2 && (g->space[p] & (16 << attacker));
}

bool px_sea_near(const px_board_t *g, int owner, int p)
{
    return (p%6 && px_sea_ship(g,owner,p-1)) || (p%6<5 && px_sea_ship(g,owner,p+1)) ||
           px_sea_ship(g,owner,p-6) || px_sea_ship(g,owner,p+6);
}

bool px_sea_sunk(const px_board_t *g, int owner, int ship)
{
    if (!ship) return false;
    for (int p=0;p<36;p++)
        if (px_sea_ship(g,owner,p)==ship && !px_sea_shot(g,1-owner,p)) return false;
    return true;
}

/* Reservoir sampling over valid horizontal and vertical runs. Keep one
 * square between hulls so a ping is useful even on a small screen. */
static void fleet(px_board_t *g, int owner, uint32_t *seed)
{
    for (int ship=1;ship<=3;ship++) {
        int length=ship==1 ? 3 : 2, count=0, start=0, step=0;
        for (int d=1;d<=6;d+=5) for (int p=0;p<36;p++) {
            if ((d==1 ? p%6 : p/6)+length>6) continue;
            int k=0;
            for (;k<length;k++)
                if (px_sea_ship(g,owner,p+d*k) || px_sea_near(g,owner,p+d*k)) break;
            if (k==length && deal(seed)%++count==0) { start=p; step=d; }
        }
        for (int i=0;i<length;i++) g->space[start+step*i] |= ship << (2*owner);
    }
}

static void social_reset(px_board_t *g, int kind, uint32_t session)
{
    uint32_t seed=session ? session : 1;
    if (kind==PX_GAME_SONAR) {
        fleet(g,0,&seed);
        fleet(g,1,&seed);
    } else if (kind==PX_GAME_REVERSI) {
        put(g,14,2); put(g,15,1); put(g,20,1); put(g,21,2);
    } else if (kind==PX_GAME_PAIRS) {
        for (int i=0;i<16;i++) {
            int j=deal(&seed)%(i+1);
            g->space[i]=g->space[j];
            g->space[j]=i/2;
        }
    }
}

int px_board_score(const px_board_t *g, int kind, int seat)
{
    int score=0;
    if (kind==PX_GAME_SONAR) {
        for (int p=0;p<36;p++)
            score+=px_sea_shot(g,seat,p) && px_sea_ship(g,1-seat,p);
    } else if (kind==PX_GAME_PAIRS) {
        for (int p=16;p<32;p++) score+=g->space[p];
        score/=2;
    } else {
        int offset=kind==PX_GAME_BOXES ? 40 : 0;
        for (int p=offset;p<(offset ? 56 : 36);p++) score+=px_board_at(g,p)==seat+1;
    }
    return score;
}

static void tally(px_board_t *g, int kind)
{
    int a=px_board_score(g,kind,0), b=px_board_score(g,kind,1);
    g->state=a==b ? PX_FOUR_DRAWN : PX_FOUR_WON;
    g->winner=b>a;
}

static bool take_boxes(px_board_t *g, int p)
{
    bool scored=false;
    put(g,p,g->turn+1);
    for (int i=0;i<16;i++) {
        int left=20+i+i/4;
        if (!px_board_at(g,40+i) && px_board_at(g,i) && px_board_at(g,i+4) &&
            px_board_at(g,left) && px_board_at(g,left+1)) {
            put(g,40+i,g->turn+1);
            scored=true;
        }
    }
    return scored;
}

/* Passing NULL as output checks legality without modifying the board. */
static bool flips(const px_board_t *g, int p, px_board_t *out)
{
    if (p>=36 || px_board_at(g,p)) return false;
    bool found=false;
    for (int dy=-1;dy<=1;dy++) for (int dx=-1;dx<=1;dx++) {
        if (!dx && !dy) continue;
        int x=p%6+dx, y=p/6+dy, n=0;
        while ((unsigned)x<6 && (unsigned)y<6) {
            int v=px_board_at(g,y*6+x);
            if (v!=2-g->turn) {
                if (v && n) {
                    if (!out) return true;
                    found=true;
                    for (;n;n--) put(out,p+n*(6*dy+dx),g->turn+1);
                }
                break;
            }
            x+=dx; y+=dy; n++;
        }
    }
    return found;
}

static bool can_flip(const px_board_t *g)
{
    for (int i=0;i<36;i++) if (flips(g,i,NULL)) return true;
    return false;
}

static bool social_legal(const px_board_t *g, int kind, int p)
{
    switch (kind) {
    case PX_GAME_SONAR: return p<36 && !px_sea_shot(g,g->turn,p);
    case PX_GAME_BOXES: return p<40 && !px_board_at(g,p);
    case PX_GAME_REVERSI: return flips(g,p,NULL);
    case PX_GAME_PAIRS: return p<256 && p/16!=p%16 && !g->space[16+p/16] && !g->space[16+p%16];
    case PX_GAME_DUET: return p<=8 && g->moves<16;
    case PX_GAME_QUILT: return p<150 && !g->space[p%25];
    default: return false;
    }
}

static void social_play(px_board_t *g, int kind, int p)
{
    g->moves++;
    g->last_col=p%36;
    switch (kind) {
    case PX_GAME_SONAR:
        g->space[p]|=16<<g->turn;
        g->last_row=g->turn;
        if (px_board_score(g,kind,g->turn)==7) {
            g->state=PX_FOUR_WON;
            g->winner=g->turn;
        }
        break;
    case PX_GAME_BOXES: {
        g->last_col=p;
        bool bonus=take_boxes(g,p);
        if (g->moves==40) tally(g,kind);
        else if (bonus) return;
        break;
    }
    case PX_GAME_REVERSI:
        flips(g,p,g);
        put(g,p,g->turn+1);
        g->turn^=1;
        if (!can_flip(g)) {
            g->turn^=1;
            if (!can_flip(g)) tally(g,kind);
        }
        return;
    case PX_GAME_PAIRS:
        g->last_row=p/16;
        g->last_col=p%16;
        if (g->space[p/16]==g->space[p%16])
            g->space[16+p/16]=g->space[16+p%16]=1;
        if (px_board_score(g,kind,0)==8) g->state=PX_FOUR_WON;
        else if (g->moves==64) g->state=PX_FOUR_DRAWN;
        break;
    case PX_GAME_DUET:
        g->space[g->moves-1]=p;
        if (g->moves==16) g->state=PX_FOUR_WON;
        break;
    case PX_GAME_QUILT:
        g->last_col=p%25;
        g->space[p%25]=1+p/25;
        if (g->moves==25) g->state=PX_FOUR_WON;
        break;
    }
    if (g->state==PX_FOUR_OPEN) g->turn^=1;
}
