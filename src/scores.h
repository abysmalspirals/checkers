#ifndef SCORES_H
#define SCORES_H
//MESKINI RIM
#include "game_config.h"

#define SCORE_JOUEUR1    0
#define SCORE_JOUEUR2    1
#define SCORE_ORDINATEUR 2
#define SCORE_COUNT      3

typedef struct {
    int wins[SCORE_COUNT];
    int losses[SCORE_COUNT];
} Scores;

void scores_load(Scores *s);
void scores_save(const Scores *s);

int  scores_index(const GameConfig *c, Player side);

void scores_add_game(Scores *s, const GameConfig *c, Player winner);

#endif
