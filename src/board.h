//NKOUMA JUNIOR ALEXANDROS et MESKINI RIM
#ifndef BOARD_H
#define BOARD_H
#include <stdbool.h>

#define BOARD_SIZE 8

typedef enum {
    EMPTY = 0,
    WHITE_PION,
    WHITE_DAME,
    BROWN_PION,
    BROWN_DAME
} Piece;

typedef enum { PLAYER_WHITE, PLAYER_BROWN } Player;

typedef struct {
    Piece cells[BOARD_SIZE][BOARD_SIZE];   
    Player turn;                       
} Board;

void   board_init(Board *b);
bool   board_is_dark_square(int row, int col);
bool   piece_belongs_to(Piece p, Player pl);
bool   is_dame(Piece p);
Player other_player(Player pl);

bool board_can_move(const Board *b, int fr, int fc, int tr, int tc, bool *is_capture);
bool board_piece_can_capture(const Board *b, int r, int c);
bool board_player_has_capture(const Board *b, Player pl);
bool board_apply_move(Board *b, int fr, int fc, int tr, int tc, bool capture);
bool board_has_any_move(const Board *b, Player pl);

#endif
