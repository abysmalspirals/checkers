//MESKINI RIM
#include <stdio.h>
#include <SDL3/SDL.h>
#include "scores.h"

/* Builds the full path of scores.txt (in the folder of the .exe). */
static void scores_path(char *out, int size)
{
    const char *base = SDL_GetBasePath();
    if (base == NULL) {
        base = "";
    }
    SDL_snprintf(out, size, "%sscores.txt", base);
}

void scores_load(Scores *s)
{
    char path[512];
    for (int i = 0; i < SCORE_COUNT; i++) {
        s->wins[i] = 0;
        s->losses[i] = 0;
    }

    scores_path(path, sizeof path);
    FILE *f = fopen(path, "r");
    if (f == NULL) {
        return;                 /* first time: no file yet, all scores at 0 */
    }
    for (int i = 0; i < SCORE_COUNT; i++) {
        if (fscanf(f, "%d %d", &s->wins[i], &s->losses[i]) != 2) {
            s->wins[i] = 0;
            s->losses[i] = 0;
        }
    }
    fclose(f);
}

void scores_save(const Scores *s)
{
    char path[512];
    scores_path(path, sizeof path);
    FILE *f = fopen(path, "w");
    if (f == NULL) {
        SDL_Log("Impossible d'enregistrer les scores dans %s", path);
        return;
    }
    for (int i = 0; i < SCORE_COUNT; i++) {
        fprintf(f, "%d %d\n", s->wins[i], s->losses[i]);
    }
    fclose(f);
}

int scores_index(const GameConfig *c, Player side)
{
    if (side == c->player1_color) {
        return SCORE_JOUEUR1;
    }
    if (c->mode == MODE_COMP) {
        return SCORE_ORDINATEUR;
    }
    return SCORE_JOUEUR2;
}

void scores_add_game(Scores *s, const GameConfig *c, Player winner)
{
    int w = scores_index(c, winner);
    int l = scores_index(c, other_player(winner));
    s->wins[w] = s->wins[w] + 1;
    s->losses[l] = s->losses[l] + 1;
    scores_save(s);
}
