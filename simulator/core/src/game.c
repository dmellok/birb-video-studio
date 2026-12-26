/* birb.chat games: move packing and rules. See game.h. */
#include "pixeon/game.h"
#include <string.h>

size_t px_move_pack(const px_move_t *m, uint8_t *out, size_t cap)
{
    if (!m || !out || m->len > PX_MOVE_DATA_MAX || m->game == PX_GAME_NONE || m->what > PX_MOVE_SEEN) return 0;
    size_t n = PX_MOVE_HEAD + m->len;
    if (cap < n) return 0;
    out[0] = m->game;
    out[1] = m->what;
    out[2] = (uint8_t)(m->session);
    out[3] = (uint8_t)(m->session >> 8);
    out[4] = (uint8_t)(m->session >> 16);
    out[5] = (uint8_t)(m->session >> 24);
    out[6] = m->seq;
    out[7] = m->len;
    memcpy(out + PX_MOVE_HEAD, m->data, m->len);
    return n;
}

bool px_move_unpack(px_move_t *m, const uint8_t *in, size_t len)
{
    if (!m || !in || len < PX_MOVE_HEAD) return false;
    if (in[0] == PX_GAME_NONE || in[1] > PX_MOVE_SEEN || in[7] > PX_MOVE_DATA_MAX) return false;
    if (len != (size_t)PX_MOVE_HEAD + in[7]) return false;
    memset(m, 0, sizeof *m);
    m->game = in[0];
    m->what = in[1];
    m->session = (uint32_t)in[2] | (uint32_t)in[3] << 8 | (uint32_t)in[4] << 16 | (uint32_t)in[5] << 24;
    m->seq = in[6];
    m->len = in[7];
    memcpy(m->data, in + PX_MOVE_HEAD, m->len);
    return true;
}

void px_four_reset(px_four_t *g)
{
    memset(g, 0, sizeof *g);
    g->last_row = g->last_col = -1;
}

/* Looks for four of `who` through (row, col) along one direction; fills g->line on success. */
static bool four_along(px_four_t *g, int row, int col, int dr, int dc, uint8_t who)
{
    int r = row, c = col;
    while (r - dr >= 0 && r - dr < PX_FOUR_ROWS && c - dc >= 0 && c - dc < PX_FOUR_COLS && g->cell[r - dr][c - dc] == who) {
        r -= dr; c -= dc;
    }
    int n = 0;
    for (int rr = r, cc = c; rr >= 0 && rr < PX_FOUR_ROWS && cc >= 0 && cc < PX_FOUR_COLS && g->cell[rr][cc] == who; rr += dr, cc += dc) {
        if (n < 4) { g->line[n][0] = (uint8_t)rr; g->line[n][1] = (uint8_t)cc; }
        n++;
    }
    return n >= 4;
}

int px_four_drop(px_four_t *g, int seat, int col)
{
    if (!g || g->state != PX_FOUR_OPEN || seat != g->turn || col < 0 || col >= PX_FOUR_COLS) return -1;
    int row = 0;
    while (row < PX_FOUR_ROWS && g->cell[row][col]) row++;
    if (row == PX_FOUR_ROWS) return -1;
    uint8_t who = (uint8_t)(seat + 1);
    g->cell[row][col] = who;
    g->moves++;
    g->last_row = (int8_t)row;
    g->last_col = (int8_t)col;
    static const int dir[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    for (int d = 0; d < 4; d++) {
        if (four_along(g, row, col, dir[d][0], dir[d][1], who)) {
            g->state = PX_FOUR_WON;
            g->winner = (uint8_t)seat;
            return row;
        }
    }
    memset(g->line, 0, sizeof g->line);
    if (g->moves == PX_FOUR_ROWS * PX_FOUR_COLS) g->state = PX_FOUR_DRAWN;
    else g->turn ^= 1;
    return row;
}

/* Additional two-seat games share the move codec and the saved board footprint. */
_Static_assert(sizeof(px_board_t) == 56, "Saved board layout changed");

int px_board_at(const px_board_t *g, int p)
{
    if (p < 0 || p >= 64) return 0;
    return (g->space[p / 4] >> (2 * (p % 4))) & 3;
}

static void put(px_board_t *g, int p, int value)
{
    int shift = 2 * (p % 4);
    g->space[p / 4] = (uint8_t)((g->space[p / 4] & ~(3 << shift)) | (value << shift));
}

#include "chess.inc"
#include "social.inc"

void px_board_reset(px_board_t *g, int kind, uint32_t session)
{
    px_four_reset(g);
    if (kind == PX_GAME_CHESS) chess_reset(g);
    else social_reset(g,kind,session);
}

bool px_board_legal(const px_board_t *g, int kind, int p)
{
    if (!g || g->state != PX_FOUR_OPEN || p < 0) return false;
    if (kind == PX_GAME_FOUR) return p < 7 && !g->cell[5][p];
    if (kind == PX_GAME_CHESS) { px_board_t tmp; return chess_try(g,p,&tmp); }
    if (kind >= PX_GAME_SONAR) return social_legal(g,kind,p);
    return kind == PX_GAME_TRIO && p < 9 && !px_board_at(g,p);
}

static void trio(px_board_t *g, int pos)
{
    static const uint8_t lines[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}
    };
    int mark = g->turn + 1;
    put(g, pos, mark);
    for (int k = 0; k < 8; k++) {
        const uint8_t *l = lines[k];
        if (px_board_at(g,l[0]) != mark || px_board_at(g,l[1]) != mark || px_board_at(g,l[2]) != mark) continue;
        g->state = PX_FOUR_WON;
        g->winner = g->turn;
        for (int i = 0; i < 3; i++) {
            g->line[i][0] = l[i] / 3;
            g->line[i][1] = l[i] % 3;
        }
        return;
    }
    if (g->moves == 9) g->state = PX_FOUR_DRAWN;
    else g->turn ^= 1;
}

bool px_board_play(px_board_t *g, int kind, int seat, int pos)
{
    if (!g || seat < 0 || seat > 1 || g->turn != seat) return false;
    if (kind == PX_GAME_CHESS) return chess_play(g,pos);
    if (!px_board_legal(g,kind,pos)) return false;
    if (kind == PX_GAME_FOUR) return px_four_drop(g,seat,pos) >= 0;
    if (kind >= PX_GAME_SONAR) { social_play(g,kind,pos); return true; }
    g->moves++;
    g->last_col = (int8_t)pos;
    trio(g,pos);
    return true;
}
