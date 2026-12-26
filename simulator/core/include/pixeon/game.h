/*
 * birb.chat games: the move every game sends, and the rules of the games themselves.
 * A game is nothing but its list of moves, so it travels like any other message and
 * every birb that replays the moves in order arrives at the same board.
 * Portable C, no platform dependencies.
 */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Which game a move belongs to. Numbers go on the wire: never reuse one. */
enum { PX_GAME_NONE = 0, PX_GAME_FOUR = 1, PX_GAME_TRIO = 2, /* 3–5 reserved */
       PX_GAME_CHESS = 6, PX_GAME_SONAR = 7, PX_GAME_BOXES = 8, PX_GAME_REVERSI = 9,
       PX_GAME_PAIRS = 10, PX_GAME_DUET = 11, PX_GAME_QUILT = 12, PX_GAME_LIMIT };

/* What a move does. */
enum {
    PX_MOVE_INVITE = 0,   /* seat 0 opens a game; data is empty */
    PX_MOVE_JOIN   = 1,   /* the sender takes the next free seat */
    PX_MOVE_PLAY   = 2,   /* a turn; data is up to the game */
    PX_MOVE_QUIT   = 3,   /* the sender gives up */
    PX_MOVE_SEEN   = 4,   /* the sender has the other player's move numbered `seq`: it need not be sent again */
};

#define PX_MOVE_DATA_MAX 8
#define PX_MOVE_HEAD     8    /* packed size without data */

typedef struct {
    uint8_t  game;        /* PX_GAME_* */
    uint8_t  what;        /* PX_MOVE_* */
    uint32_t session;     /* picked at random by whoever invites */
    uint8_t  seq;         /* 0 for the invite, then counting up; a repeat or a gap is not applied */
    uint8_t  len;
    uint8_t  data[PX_MOVE_DATA_MAX];
} px_move_t;

/* Returns bytes written, or 0 if `cap` is too small or the move is malformed. */
size_t px_move_pack(const px_move_t *m, uint8_t *out, size_t cap);
/* Returns true and fills `m` only for a well formed move. */
bool   px_move_unpack(px_move_t *m, const uint8_t *in, size_t len);

/* ---- Four in a row: 7 columns, 6 rows, two seats. Seat 0 plays first. ---- */
#define PX_FOUR_COLS 7
#define PX_FOUR_ROWS 6

enum { PX_FOUR_OPEN = 0, PX_FOUR_WON = 1, PX_FOUR_DRAWN = 2 };

typedef struct {
    union {
        uint8_t space[42];  /* Other games use the same 42 bytes in the saved game record. */
        uint8_t cell[PX_FOUR_ROWS][PX_FOUR_COLS];   /* 0 empty, 1 seat 0, 2 seat 1; row 0 is the bottom */
    };
    uint8_t turn;                               /* seat to play: 0 or 1 */
    uint8_t state;                              /* PX_FOUR_* */
    uint8_t winner;                             /* seat, when state is PX_FOUR_WON */
    uint8_t moves;
    uint8_t line[4][2];                         /* the winning four as {row, col} */
    int8_t  last_row, last_col;                 /* the newest disc, -1 before any */
} px_four_t;

void px_four_reset(px_four_t *g);
/* Drops a disc for `seat`. Returns the row it landed in, or -1 if the move is not allowed
 * (wrong seat, full column, no such column, game over); the board is then unchanged. */
int  px_four_drop(px_four_t *g, int seat, int col);

/* The first game defined the on-flash board layout. Keep the score, result
 * and turn fields at their original offsets for all kinds. */
typedef px_four_t px_board_t;
static inline bool px_game_known(int kind) { return kind == PX_GAME_FOUR || kind == PX_GAME_TRIO || (kind >= PX_GAME_CHESS && kind < PX_GAME_LIMIT); }
/* For a shared win both seats celebrate, regardless of the winner byte. */
static inline bool px_game_shared(int kind) { return kind == PX_GAME_PAIRS || kind == PX_GAME_DUET || kind == PX_GAME_QUILT; }
int px_board_score(const px_board_t *g, int kind, int seat);
int px_sea_ship(const px_board_t *g, int owner, int p);
bool px_sea_shot(const px_board_t *g, int attacker, int p);
bool px_sea_near(const px_board_t *g, int owner, int p);
bool px_sea_sunk(const px_board_t *g, int owner, int ship);
void px_board_reset(px_board_t *g, int kind, uint32_t session);
int px_board_at(const px_board_t *g, int pos); /* packed owner, 0 empty or 1/2 */
bool px_board_legal(const px_board_t *g, int kind, int pos);
bool px_board_play(px_board_t *g, int kind, int seat, int pos);
enum { PX_PAWN=1, PX_KNIGHT, PX_BISHOP, PX_ROOK, PX_QUEEN, PX_KING };
int px_chess_piece(const px_board_t *g, int p); /* kind | 8 for black */
bool px_chess_check(const px_board_t *g);
int px_chess_from(const px_board_t *g);
static inline int px_chess_move(int from,int to,int promotion)
{
    return from + 64 * to + 4096 * promotion;
}

#ifdef __cplusplus
}
#endif
