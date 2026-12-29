//NKOUMA JUNIOR ALEXANDROS et AMINE MOHAMED MARDAOUI
#include <SDL3/SDL.h> 
#include "ai.h"

#define MAX_MOVES 128

static const int STEPS[8][2] = {
    { 1, 1 }, { 1, -1 }, { -1, 1 }, { -1, -1 },
    { 2, 2 }, { 2, -2 }, { -2, 2 }, { -2, -2 }
};

static int add_piece_moves(const Board *b, int r, int c, bool captures_only,
                           Move list[], int count)
{
    for (int i = 0; i < 8; i++) {
        bool cap;
        int tr = r + STEPS[i][0];
        int tc = c + STEPS[i][1];
        if (board_can_move(b, r, c, tr, tc, &cap)) {
            if (cap || !captures_only) {
                if (count < MAX_MOVES) {
                    list[count].fr = r;
                    list[count].fc = c;
                    list[count].tr = tr;
                    list[count].tc = tc;
                    list[count].capture = cap;
                    count = count + 1;
                }
            }
        }
    }
    return count;
}

bool ai_choose_step(const Board *b, int chain_row, int chain_col, Move *out)
{
    Move list[MAX_MOVES];
    int count = 0;

    if (chain_row >= 0) {
        count = add_piece_moves(b, chain_row, chain_col, true, list, 0);
    } else {
        bool must_capture = board_player_has_capture(b, b->turn);
        for (int r = 0; r < BOARD_SIZE; r++) {
            for (int c = 0; c < BOARD_SIZE; c++) {
                if (piece_belongs_to(b->cells[r][c], b->turn)) {
                    count = add_piece_moves(b, r, c, must_capture, list, count);
                }
            }
        }
    }

    if (count == 0) {
        return false;
    }
    *out = list[SDL_rand(count)];
    return true;
}
