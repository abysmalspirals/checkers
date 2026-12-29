#include <stdlib.h>   /* abs */
#include "board.h"

/* The 4 diagonal directions at distance 1, then at distance 2 (jumps). */
static const int STEPS[8][2] = {
    { 1, 1 }, { 1, -1 }, { -1, 1 }, { -1, -1 },
    { 2, 2 }, { 2, -2 }, { -2, 2 }, { -2, -2 }
};

bool board_is_dark_square(int row, int col)
{
    return (row + col) % 2 == 1;
}

bool piece_belongs_to(Piece p, Player pl)
{
    if (pl == PLAYER_WHITE) {
        return p == WHITE_PION || p == WHITE_DAME;
    }
    return p == BROWN_PION || p == BROWN_DAME;
}

bool is_dame(Piece p)
{
    return p == WHITE_DAME || p == BROWN_DAME;
}

Player other_player(Player pl)
{
    if (pl == PLAYER_WHITE) {
        return PLAYER_BROWN;
    }
    return PLAYER_WHITE;
}

void board_init(Board *b)
{
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            b->cells[r][c] = EMPTY;
            if (board_is_dark_square(r, c)) {
                if (r < 3) {
                    b->cells[r][c] = BROWN_PION;
                }
                if (r > 4) {
                    b->cells[r][c] = WHITE_PION;
                }
            }
        }
    }
    b->turn = PLAYER_WHITE;        /* white always starts */
}

static bool in_bounds(int r, int c)
{
    return r >= 0 && r < BOARD_SIZE && c >= 0 && c < BOARD_SIZE;
}

static Player owner(Piece p)
{
    if (p == WHITE_PION || p == WHITE_DAME) {
        return PLAYER_WHITE;
    }
    return PLAYER_BROWN;
}

bool board_can_move(const Board *b, int fr, int fc, int tr, int tc, bool *is_capture)
{
    if (!in_bounds(fr, fc) || !in_bounds(tr, tc)) {
        return false;
    }
    Piece p = b->cells[fr][fc];
    if (p == EMPTY || b->cells[tr][tc] != EMPTY) {
        return false;
    }

    int dr = tr - fr;
    int dc = tc - fc;
    if (abs(dr) != abs(dc)) {             /* diagonal */
        return false;
    }

    /* a pion only moves forward: white goes up (-1), brown goes down (+1) */
    int forward = 1;
    if (owner(p) == PLAYER_WHITE) {
        forward = -1;
    }
    int step = 1;
    if (dr < 0) {
        step = -1;
    }
    if (!is_dame(p) && step != forward) {
        return false;
    }

    if (abs(dr) == 1) {                   /* simple*/
        *is_capture = false;
        return true;
    }
    if (abs(dr) == 2) {                   /* jump over an enemy piece */
        Piece middle = b->cells[fr + dr / 2][fc + dc / 2];
        if (middle != EMPTY && !piece_belongs_to(middle, owner(p))) {
            *is_capture = true;
            return true;
        }
    }
    return false;
}

bool board_piece_can_capture(const Board *b, int r, int c)
{
    bool cap;
    for (int i = 4; i < 8; i++) {         /* only the jumps */
        if (board_can_move(b, r, c, r + STEPS[i][0], c + STEPS[i][1], &cap)) {
            if (cap) {
                return true;
            }
        }
    }
    return false;
}

bool board_player_has_capture(const Board *b, Player pl)
{
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            if (piece_belongs_to(b->cells[r][c], pl)) {
                if (board_piece_can_capture(b, r, c)) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool board_apply_move(Board *b, int fr, int fc, int tr, int tc, bool capture)
{
    Piece p = b->cells[fr][fc];
    b->cells[fr][fc] = EMPTY;
    b->cells[tr][tc] = p;
    if (capture) {
        b->cells[(fr + tr) / 2][(fc + tc) / 2] = EMPTY;
    }

    /* reaching the last row: the pion becomes a dame */
    if (p == WHITE_PION && tr == 0) {
        b->cells[tr][tc] = WHITE_DAME;
        return true;
    }
    if (p == BROWN_PION && tr == BOARD_SIZE - 1) {
        b->cells[tr][tc] = BROWN_DAME;
        return true;
    }
    return false;
}

bool board_has_any_move(const Board *b, Player pl)
{
//NKOUMA ALEX JUNIOR et MESKINI RIM
    bool cap;
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            if (piece_belongs_to(b->cells[r][c], pl)) {
                for (int i = 0; i < 8; i++) {
                    if (board_can_move(b, r, c, r + STEPS[i][0], c + STEPS[i][1], &cap)) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}
