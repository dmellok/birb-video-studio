/* Casual chess. a1 is zero, white is seat zero. Positions fit in the original
 * saved board. Moves use 6 bits each for source and target, then 2 for promotion. */
enum { RIGHTS = 32, EP = 33, HALF = 34, FROM = 35, CHECK = 36, KING0 = 37 };
static int magnitude(int v) { return v < 0 ? -v : v; }
static int direction(int v) { return (v>0) - (v<0); }
static int in_game(int x, int y) { return x >= 0 && x < 8 && y >= 0 && y < 8; }

int px_chess_piece(const px_board_t *g, int p)
{
    if (p<0 || p>=64) return 0;
    return (g->space[p/2] >> ((p&1)*4)) & 15;
}
static void place(px_board_t *g, int pos, int value)
{
    int shift = (pos&1)*4;
    g->space[pos/2] = (uint8_t)((g->space[pos/2] & ~(15 << shift)) | (value << shift));
    if ((value&7)==PX_KING) g->space[KING0+(value>>3)] = (uint8_t)pos;
}
static void chess_reset(px_board_t *g)
{
    const int rank[] = { PX_ROOK,PX_KNIGHT,PX_BISHOP,PX_QUEEN,PX_KING,PX_BISHOP,PX_KNIGHT,PX_ROOK };
    for (int f=0; f<8; f++) {
        place(g,f,rank[f]); place(g,8+f,PX_PAWN);
        place(g,48+f,8+PX_PAWN); place(g,56+f,8+rank[f]);
    }
    g->space[RIGHTS]=15;
}
static bool attacked(const px_board_t *g, int p, int enemy)
{
    int x=p%8, y=p/8;
    static const int knight[8][2]={{1,2},{2,1},{1,-2},{2,-1},{-1,2},{-2,1},{-1,-2},{-2,-1}};
    for (int k=0;k<8;k++) {
        int a=x+knight[k][0], b=y+knight[k][1];
        if (in_game(a,b) && px_chess_piece(g,a+8*b)==8*enemy+PX_KNIGHT) return true;
    }
    for (int dx=-1;dx<=1;dx++) for (int dy=-1;dy<=1;dy++) {
        if (!dx && !dy) continue;
        for (int a=x+dx,b=y+dy; in_game(a,b);a+=dx,b+=dy) {
            int piece=px_chess_piece(g,a+8*b);
            if (!piece) continue;
            if ((piece>>3)!=enemy) break;
            int t=piece&7;
            if (t==PX_QUEEN || t==(dx && dy ? PX_BISHOP : PX_ROOK)) return true;
            if (a==x+dx && b==y+dy && (t==PX_KING || (t==PX_PAWN && dx && dy==(enemy?1:-1)))) return true;
            break;
        }
    }
    return false;
}
static void clear_corner(px_board_t *g, int p)
{
    if (p==0 || p==7 || p==56 || p==63)
        g->space[RIGHTS] &= (uint8_t)~(1u << ((p>=56?2:0) + (p%8==7)));
}

/* Validate on a private copy. No recursion or heap use in the device path. */
static bool chess_try(const px_board_t *g, int move, px_board_t *out)
{
    if (move<0 || move>=16384 || g->state!=PX_FOUR_OPEN) return false;
    int s=g->turn, from=move&63, to=(move>>6)&63, promo=move>>12;
    int piece=px_chess_piece(g,from), t=piece&7, target=px_chess_piece(g,to);
    if (from==to || !piece || (piece>>3)!=s || (target && ((target>>3)==s || (target&7)==PX_KING))) return false;
    int x=from%8, y=from/8, dx=to%8-x, dy=to/8-y, a=magnitude(dx), b=magnitude(dy);
    int ep=-1, castle=0, jump=0;
    if (promo && (t!=PX_PAWN || (to/8 != (s?0:7)))) return false;
    switch (t) {
    case PX_PAWN: {
        int step=s?-1:1;
        if (a==1 && dy==step) {
            if (!target) {
                ep=to-step*8;
                if (g->space[EP]!=to+1 || px_chess_piece(g,ep)!=8*(1-s)+PX_PAWN) return false;
            }
        } else if (a==0 && !target && y==(s?6:1) && dy==2*step && !px_chess_piece(g,from+8*step)) {
            jump=from+8*step+1;
        } else if (a || target || dy!=step) return false;
        if (to/8==(s?0:7)) {
            const int options[]={PX_QUEEN,PX_ROOK,PX_BISHOP,PX_KNIGHT};
            piece=8*s+options[promo];
        }
        break;
    }
    case PX_KNIGHT: if (a*b!=2) return false; break;
    case PX_KING:
        if (a==2 && b==0) {
            int right=1 << (s*2+(dx>0));
            castle=direction(dx);
            if (from!=4+56*s || !(g->space[RIGHTS]&right) ||
                px_chess_piece(g,from+(dx>0?3:-4))!=s*8+PX_ROOK ||
                px_chess_piece(g,from+castle) || target || (dx<0 && px_chess_piece(g,from-3)) ||
                attacked(g,from,1-s) || attacked(g,from+castle,1-s)) return false;
        } else if (a>1 || b>1) return false;
        break;
    case PX_ROOK: case PX_BISHOP: case PX_QUEEN: {
        if (!((a==b && t!=PX_ROOK) || ((!a || !b) && t!=PX_BISHOP))) return false;
        int step=direction(dx)+8*direction(dy);
        for (int p=from+step;p!=to;p+=step) if (px_chess_piece(g,p)) return false;
        break;
    }
    default: return false;
    }
    *out=*g;
    place(out,from,0);
    place(out,to,piece);
    if (ep>=0) place(out,ep,0);
    if (castle) {
        place(out,from+(castle>0?3:-4),0);
        place(out,from+castle,8*s+PX_ROOK);
    }
    if (attacked(out,out->space[KING0+s],1-s)) return false;
    if (t==PX_KING) out->space[RIGHTS] &= (uint8_t)~(3 << (2*s));
    clear_corner(out,from); clear_corner(out,to);
    out->space[EP]=(uint8_t)jump;
    out->space[HALF]=(uint8_t)(t==PX_PAWN || target ? 0 : g->space[HALF]+1);
    out->space[FROM]=(uint8_t)from;
    out->last_col=(int8_t)to;
    out->moves++;
    out->turn^=1;
    return true;
}
bool px_chess_check(const px_board_t *g) { return g->space[CHECK]!=0; }
int px_chess_from(const px_board_t *g) { return g->moves ? g->space[FROM] : -1; }
static bool chess_mobile(const px_board_t *g)
{
    px_board_t tmp;
    for (int i=0;i<64;i++) {
        int c=px_chess_piece(g,i);
        if (!c || (c>>3)!=g->turn) continue;
        for (int j=0;j<64;j++) if (chess_try(g,i+64*j,&tmp)) return true;
    }
    return false;
}
static bool bare_material(const px_board_t *g)
{
    int bishops=0, knights=0, colours=0;
    for (int p=0;p<64;p++) switch (px_chess_piece(g,p)&7) {
    case 0: case PX_KING: break;
    case PX_BISHOP: bishops++; colours|=1<<((p+p/8)&1); break;
    case PX_KNIGHT: knights++; break;
    default: return false;
    }
    return (bishops+knights<=1) || (!knights && colours!=3);
}
static bool chess_play(px_board_t *g, int move)
{
    px_board_t next;
    if (!chess_try(g,move,&next)) return false;
    int s=next.turn;
    next.space[CHECK]=attacked(&next,next.space[KING0+s],1-s);
    if (!chess_mobile(&next)) {
        next.state=px_chess_check(&next) ? PX_FOUR_WON : PX_FOUR_DRAWN;
        next.winner=1-s;
    } else if (bare_material(&next) || next.space[HALF]>=100 || next.moves>=252) {
        next.state=PX_FOUR_DRAWN;
    }
    *g=next;
    return true;
}
