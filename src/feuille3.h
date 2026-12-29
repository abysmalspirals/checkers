//MESKINI RIM ET AYMAN TIYAR
#ifndef FEUILLE3_H
#define FEUILLE3_H

#include <SDL3/SDL.h>
#include "game_config.h"
#include "historique.h"

typedef enum {
    F3_SCREEN_RESULT,    // who won
    F3_SCREEN_HISTORY    // list of the moves
} Feuille3Screen;

typedef enum {
    F3_RESULT_NONE,      // stay on this page
    F3_RESULT_REJOUER,   // play again with the same settings
    F3_RESULT_RETOUR     // go back to feuille1
} Feuille3Result;

typedef struct {
    Feuille3Screen screen;
    GameConfig config;   // settings of the game that just ended
    Player winner;       // side that won
    int page;            // page of the history list
    int hovered;         // button under the mouse, or -1
} Feuille3;

//pictures
typedef struct {
    SDL_Texture *crown;
    SDL_Texture *white_piece;
    SDL_Texture *brown_piece;
} Feuille3Pictures;

void           feuille3_open(Feuille3 *f, GameConfig config, Player winner);
Feuille3Result feuille3_handle_event(Feuille3 *f, const SDL_Event *event, const History *h);
void           feuille3_render(const Feuille3 *f, SDL_Renderer *r, const History *h,
                               const Feuille3Pictures *pics);

#endif
