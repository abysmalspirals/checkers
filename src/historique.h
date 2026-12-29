//AYMAN TIYAR 
#ifndef HISTORIQUE_H
#define HISTORIQUE_H
#include "board.h"

#define HISTORY_MAX    500
#define MOVE_TEXT_MAX  64

typedef struct {
    Player player;
    char   text[MOVE_TEXT_MAX];
} HistoryEntry;

typedef struct {
    HistoryEntry entries[HISTORY_MAX];
    int count;
} History;

void history_clear(History *h);
void history_add(History *h, Player player, const char *text);
void history_remove_last(History *h);

void square_name(int row, int col, char out[3]);

#endif
