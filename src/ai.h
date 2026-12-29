//NKOUMA JUNIOR ALEXANDROS et AMINE MOHAMED MARDAOUI
#ifndef AI_H
#define AI_H

#include <stdbool.h>
#include "board.h"

typedef struct {
    int fr, fc;      
    int tr, tc;      /* to row / column   */
    bool capture;
} Move;

bool ai_choose_step(const Board *b, int chain_row, int chain_col, Move *out);

#endif
