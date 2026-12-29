//ALA MAGRI
#ifndef GAME_CONFIG_H //si le nom nest pas encore defini
#define GAME_CONFIG_H //define it now then et read the file
//si c deja nomee et on le lance sans passer par ce if ca va creer un erreur

#include <stdbool.h>
#include "board.h"   //i will use for the player type (PLAYER_WHITE / PLAYER_BROWN)

typedef enum {
    MODE_COMP  = 1,   // human vs computer
    MODE_HUMAN = 2    // human vs human on the same machine
} GameMode; //SHORTCUT

typedef struct {
    GameMode mode;
    Player   player1_color;  // side chosen by player 1  the other side gets the rest
} GameConfig; //two variables en parallel

// Settings par defaut ,,before anything is clicked
static inline GameConfig game_config_default(void)
//inline est ecrite so that every .c file can access it without a seperate gameconfig.c
//static c pour que chaque .c fichier ait sa propre copie, si nn complaining about the same fonction definie plusieurs fois
{
    GameConfig c = { MODE_HUMAN, PLAYER_WHITE };
    return c;
}

// le reste of default
static inline Player config_player2_color(const GameConfig *c)
{
    if (c->player1_color == PLAYER_WHITE) {
        return PLAYER_BROWN;
    }
    return PLAYER_WHITE;
}

// true if a human controls this side, false if the computer does
static inline bool config_is_human(const GameConfig *c, Player side) //const pour que la fonction ne la modifie pas
{
    if (c->mode == MODE_HUMAN) {
        return true;
    }
    if (side == c->player1_color) {
        return true;
    }
    return false;
}

// display name of a side
static inline const char *side_name(Player side)
{
    if (side == PLAYER_WHITE) {
        return "Blanc";
    }
    return "Marron";
}

// name of who plays this side: "Joueur 1", "Joueur 2" or "Ordinateur"
static inline const char *player_label(const GameConfig *c, Player side)
{
    if (side == c->player1_color) {
        return "Joueur 1";
    }
    if (c->mode == MODE_COMP) {
        return "Ordinateur";
    }
    return "Joueur 2";
}

#endif
