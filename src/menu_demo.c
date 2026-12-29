/* ALA MAGRI. j ai pris ce code de neige du site https://examples.libsdl.org/SDL3/renderer/04-points/
je lai modifie pour quil marche avec mes autres codes
et utilise l AI pour voir pourquoi il ne fonctionne pas bien avec mon compilateur
prompt envoyee au kernel : based on the code i sent to you and the compilor that already exists on this laptop, 
help me find the problem and fix it so that it excecutes. the libraries already work on other files but not on this one */ 
#define SDL_MAIN_USE_CALLBACKS 1 //run
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "feuille1.h"
#include "ui.h"

static SDL_Window   *window; //privacy
static SDL_Renderer *renderer;
static Feuille1      menu;
static Scores        scores;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    (void)appstate;
    (void)argc;
    (void)argv;
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    if (!SDL_CreateWindowAndRenderer("Menu demo", WIN_W, WIN_H, 0, &window, &renderer)) {
        SDL_Log("Window creation failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderVSync(renderer, 1);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    scores_load(&scores);
    feuille1_init(&menu);
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    (void)appstate;
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }
    Feuille1Result res = feuille1_handle_event(&menu, event);
    if (res == F1_RESULT_QUIT) {
        return SDL_APP_SUCCESS;
    }
    if (res == F1_RESULT_START) {
        GameConfig cfg = feuille1_get_config(&menu);
        char title[128];
        SDL_snprintf(title, sizeof title, "JOUER : %s (%s) contre %s (%s)",
                     player_label(&cfg, PLAYER_WHITE), side_name(PLAYER_WHITE),
                     player_label(&cfg, PLAYER_BROWN), side_name(PLAYER_BROWN));
        SDL_Log("%s", title);
        SDL_SetWindowTitle(window, title);
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    (void)appstate;
    feuille1_render(&menu, renderer, &scores);
    SDL_RenderPresent(renderer);
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    (void)appstate;
    (void)result;
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
}
