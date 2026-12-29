//MAGRI ALA
#ifndef FEUILLE1_H
#define FEUILLE1_H

#include <SDL3/SDL.h>
#include "game_config.h"
#include "scores.h"

// screens (pages) of the menu
typedef enum {
    F1_SCREEN_MAIN,      // Machine / Humain / Regles / Quitter + menu button
    F1_SCREEN_SETUP,     // choose colours, then Jouer
    F1_SCREEN_RULES,     // rules of the game
    F1_SCREEN_SCORES     // wins / losses (opened with the yellow menu button)
} Feuille1Screen;

// what feuille1_handle_event() tells the caller
typedef enum {
    F1_RESULT_NONE,      // nothing special, keep showing the menu
    F1_RESULT_START,     // the player clicked "Jouer"
    F1_RESULT_QUIT       // the player clicked "Quitter" (or Esc on the main screen)
} Feuille1Result;

#define MENU_NUM_POINTS 500   // number of moving points on the main screen

typedef struct {
    Feuille1Screen screen;   // page currently shown
    GameConfig config;       // choices made so far
    int hovered;             // button under the mouse, or -1

    // moving points of the main screen (from the SDL3 "points" example)
    SDL_FPoint points[MENU_NUM_POINTS];        // x, y of each point
    float      point_speeds[MENU_NUM_POINTS];  // pixels per second of each point
    Uint64     last_time;                      // time of the last update, in ms
} Feuille1;

void           feuille1_init(Feuille1 *m);
Feuille1Result feuille1_handle_event(Feuille1 *m, const SDL_Event *event);
void           feuille1_render(Feuille1 *m, SDL_Renderer *r, const Scores *scores);
GameConfig     feuille1_get_config(const Feuille1 *m);

#endif
