//NNKOUMA JUNIOR ALEXANDROS et AMINE MOHAMED MARDAOUI
//MAGRI ALA jai fai la partie du deuxieme menu ou on trouve les regles du jeux en bref, et lorsquon quitte on fait un retour a feuille1
//les parties de ui sont faites par MESKINI RIM et MAGRI ALA
//les parties de lhistorique sont faites par MESKINI RIM et AYMAN TIYAR
#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "board.h"
#include "game_config.h"
#include "ui.h"
#include "feuille1.h"
#include "feuille3.h"
#include "scores.h"
#include "historique.h"
#include "ai.h"

//1. SIZES AND POSITIONS  (720 x 800)
#define CELL      66.0f                  /* size of one square            */
#define BOARD_PX  (CELL * BOARD_SIZE)    /* 528: size of the whole board  */
#define BOARD_X   96.0f                  /* left edge of the board        */
#define BOARD_Y   72.0f                  /* top edge of the board         */
#define FRAME     30.0f                  /* pink frame with a-h and 1-8   */

#define COMPUTER_DELAY_MS 600            /* the computer "thinks" 0.6 s   */
#define END_DELAY_MS      1500           /* pause before feuille3         */
#define MESSAGE_MS        2000           /* how long a message is shown   */

typedef enum {
    G_BTN_UNDO,        
    G_BTN_RESTART,     
    G_BTN_MENU,        
    G_BTN_CONTINUE,    
    G_BTN_QUIT,        
    G_BTN_COUNT
} GameButton;

static const SDL_FRect G_RECTS[G_BTN_COUNT] = {
    { 115.0f, 676.0f, 180.0f, 50.0f },   /* Retour      */
    { 315.0f, 676.0f, 220.0f, 50.0f },   /* Recommencer */
    { 555.0f, 676.0f,  50.0f, 50.0f },   /* menu icon   */
    { 130.0f, 540.0f, 210.0f, 54.0f },   /* Continuer   */
    { 380.0f, 540.0f, 210.0f, 54.0f },   /* Quitter     */
};

static const char *const G_LABELS[G_BTN_COUNT] = {
    "Retour", "Recommencer", "", "Continuer", "Quitter"
};

static const char *const SHORT_RULES[] = {
    "- Les pièces avancent en diagonale.",
    "- La prise est obligatoire.",
    "- Après une prise, on continue de",
    "  sauter si c'est possible.",
    "- Dernière rangée = dame (couronne).",
    "- La dame avance et recule.",
    "- Plus de pièce ou bloqué = perdu.",
};
#define SHORT_RULES_COUNT ((int)(sizeof(SHORT_RULES) / sizeof(SHORT_RULES[0])))

// 2. THE APP STRUCT      
typedef enum { SCENE_FEUILLE1, SCENE_FEUILLE2, SCENE_FEUILLE3 } Scene;

/* Index of each picture in App.pictures */
enum { PIC_WHITE_PION, PIC_WHITE_DAME, PIC_BROWN_PION, PIC_BROWN_DAME, PIC_CROWN, PIC_COUNT };

typedef struct {
    SDL_Window   *window;
    SDL_Renderer *renderer;
    SDL_Texture  *pictures[PIC_COUNT];

    Scene    scene;
    Feuille1 menu;            /* feuille1 */
    Feuille3 fin;             /* feuille3 */
    Scores   scores;
    GameConfig config;        /* settings of the current game */

    /* the game */
    Board board;
    int   sel_row, sel_col;   /* selected square, -1 if none */
    bool  chain;              /* a multi-capture is in progress */
    bool  game_over;
    Player winner;
    Uint64 end_time;          /* when to show feuille3 */
    Uint64 ai_time;           /* when the computer will play (0 = not waiting) */
    bool  popup_open;         /* the 3-lines menu is open */
    int   hovered;            /* game button under the mouse, or -1 */

    /* history and undo */
    History history;
    char  current_move[MOVE_TEXT_MAX];     /* text of the turn being played  */
    Board turn_start;                      /* board before the current turn  */
    Board undo_boards[HISTORY_MAX];        /* board before each played turn  */
    int   undo_count;

    /* a short message under the board ("Prise obligatoire !") */
    char  message[64];
    Uint64 message_until;
} App;

// 3. PICTURES 
static SDL_Texture *load_picture(SDL_Renderer *r, const char *file)
{
    char path[512];
    const char *base = SDL_GetBasePath();       /*fichier .exe */
    if (base == NULL) {
        base = "";
    }
    SDL_snprintf(path, sizeof path, "%sassets/%s", base, file);

    SDL_Surface *surface = SDL_LoadPNG(path);
    if (surface == NULL) {
        SDL_Log("Image introuvable : %s (%s)", path, SDL_GetError());
        return NULL;
    }
    SDL_Texture *texture = SDL_CreateTextureFromSurface(r, surface);
    SDL_DestroySurface(surface);
    return texture;
}


/* 4. PLAYING A MOVE, UNDO, RESTART                                        */
static void show_message(App *app, const char *text)
{
    SDL_strlcpy(app->message, text, sizeof app->message);
    app->message_until = SDL_GetTicks() + MESSAGE_MS;
}

static void clear_selection(App *app)
{
    app->sel_row = -1;
    app->sel_col = -1;
}

static void start_game(App *app)
{
    board_init(&app->board);
    history_clear(&app->history);
    app->undo_count = 0;
    app->chain = false;
    app->game_over = false;
    app->ai_time = 0;
    app->popup_open = false;
    app->hovered = -1;
    app->message[0] = '\0';
    clear_selection(app);
    app->scene = SCENE_FEUILLE2;
}


static void end_turn(App *app)
{
    Player mover = app->board.turn;

    if (app->undo_count < HISTORY_MAX) {
        app->undo_boards[app->undo_count] = app->turn_start;
        app->undo_count = app->undo_count + 1;
    }
    history_add(&app->history, mover, app->current_move);

    app->chain = false;
    clear_selection(app);
    app->board.turn = other_player(mover);

    /* pas de mouvement : the game is over */
    if (!board_has_any_move(&app->board, app->board.turn)) {
        app->game_over = true;
        app->winner = mover;
        app->end_time = SDL_GetTicks() + END_DELAY_MS;
        scores_add_game(&app->scores, &app->config, mover);
    }
}

/* Plays one step (a move or one jump) and writes it in the history text. */
static void do_step(App *app, int fr, int fc, int tr, int tc, bool capture)
{
    char from[3];
    char to[3];
    char part[8];

    if (!app->chain) {
        /* first step of the turn: save the board and start the text "p c3" */
        app->turn_start = app->board;
        square_name(fr, fc, from);
        if (is_dame(app->board.cells[fr][fc])) {
            SDL_snprintf(app->current_move, MOVE_TEXT_MAX, "d %s", from);
        } else {
            SDL_snprintf(app->current_move, MOVE_TEXT_MAX, "p %s", from);
        }
    }

    /* add "-d4" for a move or "xe5" for a capture */
    square_name(tr, tc, to);
    if (capture) {
        SDL_snprintf(part, sizeof part, "x%s", to);
    } else {
        SDL_snprintf(part, sizeof part, "-%s", to);
    }
    SDL_strlcat(app->current_move, part, MOVE_TEXT_MAX);

    bool promoted = board_apply_move(&app->board, fr, fc, tr, tc, capture);

    /* after a capture, the same piece must continue if it can */
    if (capture && !promoted && board_piece_can_capture(&app->board, tr, tc)) {
        app->chain = true;
        app->sel_row = tr;
        app->sel_col = tc;
        return;
    }
    end_turn(app);
}

/* Takes back the last turn from the undo list. */
static void pop_turn(App *app)
{
    app->undo_count = app->undo_count - 1;
    app->board = app->undo_boards[app->undo_count];
    history_remove_last(&app->history);
}

static void undo(App *app)
{
    if (app->chain) {
        /* in the middle of a multi-capture: go back to the start of the turn */
        app->board = app->turn_start;
        app->chain = false;
        clear_selection(app);
        return;
    }
    if (app->undo_count == 0) {
        show_message(app, "Rien à annuler.");
        return;
    }

    pop_turn(app);
    /* against the computer, also take back its move: go back to YOUR turn */
    if (app->config.mode == MODE_COMP) {
        while (app->undo_count > 0 && !config_is_human(&app->config, app->board.turn)) {
            pop_turn(app);
        }
    }
    clear_selection(app);
    app->ai_time = 0;
}


// 5. MOUSE CLICKS ON THE GAME SCREEN 
static int game_button_at(const App *app, float x, float y)
{
    int first = G_BTN_UNDO;
    int last = G_BTN_MENU;
    if (app->popup_open) {
        first = G_BTN_CONTINUE;       /* only the pop-up buttons work */
        last = G_BTN_QUIT;
    }
    for (int i = first; i <= last; i++) {
        if (ui_point_in(G_RECTS[i], x, y)) {
            return i;
        }
    }
    return -1;
}

static void click_square(App *app, int row, int col)
{
    Board *b = &app->board;

    if (app->sel_row >= 0) {
        bool cap;
        if (board_can_move(b, app->sel_row, app->sel_col, row, col, &cap)) {
            bool must_capture = board_player_has_capture(b, b->turn);
            if (cap || !must_capture) {
                do_step(app, app->sel_row, app->sel_col, row, col, cap);
            } else {
                show_message(app, "Prise obligatoire !");
            }
            return;
        }
        if (app->chain) {
            show_message(app, "Continue la prise avec la même pièce !");
            return;
        }
    }

    if (piece_belongs_to(b->cells[row][col], b->turn)) {
        app->sel_row = row;
        app->sel_col = col;
    } else {
        clear_selection(app);
    }
}

/* Returns true if the program must go back to feuille1. */
static bool game_click(App *app, float x, float y)
{
    int id = game_button_at(app, x, y);

    if (app->popup_open) {
        if (id == G_BTN_CONTINUE) {
            app->popup_open = false;
        }
        if (id == G_BTN_QUIT) {
            return true;
        }
        return false;
    }

    if (id == G_BTN_UNDO) {
        if (!app->game_over) {
            undo(app);
        }
        return false;
    }
    if (id == G_BTN_RESTART) {
        start_game(app);
        return false;
    }
    if (id == G_BTN_MENU) {
        app->popup_open = true;
        app->hovered = -1;
        return false;
    }

    /* a click on the board */
    if (app->game_over) {
        return false;
    }
    if (!config_is_human(&app->config, app->board.turn)) {
        return false;                       /* computer's turn: ignore clicks */
    }
    if (x < BOARD_X || y < BOARD_Y || x >= BOARD_X + BOARD_PX || y >= BOARD_Y + BOARD_PX) {
        return false;
    }
    int col = (int)((x - BOARD_X) / CELL);
    int row = (int)((y - BOARD_Y) / CELL);
    click_square(app, row, col);
    return false;
}


// 6. THE COMPUTER                                                         
static void update_computer(App *app)
{
    if (app->game_over || app->popup_open) {
        return;
    }
    if (config_is_human(&app->config, app->board.turn)) {
        return;
    }

    Uint64 now = SDL_GetTicks();
    if (app->ai_time == 0) {
        app->ai_time = now + COMPUTER_DELAY_MS;
        return;
    }
    if (now < app->ai_time) {
        return;
    }
    app->ai_time = 0;

    /* play the whole turn, including multi-captures */
    int chain_row = -1;
    int chain_col = -1;
    Move mv;
    while (ai_choose_step(&app->board, chain_row, chain_col, &mv)) {
        do_step(app, mv.fr, mv.fc, mv.tr, mv.tc, mv.capture);
        if (!app->chain) {
            break;
        }
        chain_row = app->sel_row;
        chain_col = app->sel_col;
    }
}

//7. DRAWING THE GAME SCREEN                                              

static SDL_FRect square_rect(int row, int col)
{
    SDL_FRect sq;
    sq.x = BOARD_X + col * CELL;
    sq.y = BOARD_Y + row * CELL;
    sq.w = CELL;
    sq.h = CELL;
    return sq;
}

static void draw_frame_and_labels(SDL_Renderer *r)
{
    char label[2];
    label[1] = '\0';

    SDL_FRect frame = { BOARD_X - FRAME, BOARD_Y - FRAME, BOARD_PX + 2 * FRAME, BOARD_PX + 2 * FRAME };
    ui_panel(r, frame, COL_PINK);

    for (int i = 0; i < BOARD_SIZE; i++) {
        float centre = i * CELL + CELL / 2.0f;

        /* letters a-h, under and above the board */
        label[0] = (char)('a' + i);
        ui_text_centered(r, label, BOARD_X + centre, BOARD_Y + BOARD_PX + 7.0f, 2.0f, COL_WHITE);
        ui_text_centered(r, label, BOARD_X + centre, BOARD_Y - FRAME + 7.0f, 2.0f, COL_WHITE);

        /* numbers 8-1, left and right (1 is at the bottom) */
        label[0] = (char)('0' + (BOARD_SIZE - i));
        ui_text_centered(r, label, BOARD_X - FRAME / 2.0f, BOARD_Y + centre - 8.0f, 2.0f, COL_WHITE);
        ui_text_centered(r, label, BOARD_X + BOARD_PX + FRAME / 2.0f, BOARD_Y + centre - 8.0f, 2.0f, COL_WHITE);
    }
}

static void draw_piece(App *app, Piece p, SDL_FRect sq)
{
    SDL_Texture *tex = NULL;
    if (p == WHITE_PION) {
        tex = app->pictures[PIC_WHITE_PION];
    }
    if (p == WHITE_DAME) {
        tex = app->pictures[PIC_WHITE_DAME];
    }
    if (p == BROWN_PION) {
        tex = app->pictures[PIC_BROWN_PION];
    }
    if (p == BROWN_DAME) {
        tex = app->pictures[PIC_BROWN_DAME];
    }

    if (tex != NULL) {
        SDL_FRect dst = { sq.x + 2.0f, sq.y + 2.0f, sq.w - 4.0f, sq.h - 4.0f };
        SDL_RenderTexture(app->renderer, tex, NULL, &dst);
        return;
    }
    /* picture missing: draw a simple circle instead */
    if (piece_belongs_to(p, PLAYER_WHITE)) {
        SDL_SetRenderDrawColor(app->renderer, 240, 235, 225, 255);
    } else {
        SDL_SetRenderDrawColor(app->renderer, 130, 80, 45, 255);
    }
    ui_fill_circle(app->renderer, sq.x + sq.w / 2.0f, sq.y + sq.h / 2.0f, sq.w * 0.38f);
}

static void draw_board(App *app)
{
    SDL_Renderer *r = app->renderer;
    Board *b = &app->board;
    bool human_turn = config_is_human(&app->config, b->turn) && !app->game_over;
    bool must_capture = board_player_has_capture(b, b->turn);

    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            SDL_FRect sq = square_rect(row, col);
            if (board_is_dark_square(row, col)) {
                ui_set_color(r, COL_BOARD_DARK);
            } else {
                ui_set_color(r, COL_BOARD_LIGHT);
            }
            SDL_RenderFillRect(r, &sq);

            /* selected square in yellow */
            if (row == app->sel_row && col == app->sel_col) {
                SDL_SetRenderDrawColor(r, COL_YELLOW.r, COL_YELLOW.g, COL_YELLOW.b, 170);
                SDL_RenderFillRect(r, &sq);
            }

            /* pieces that MUST capture get a yellow outline */
            if (human_turn && must_capture && app->sel_row < 0) {
                if (piece_belongs_to(b->cells[row][col], b->turn) && board_piece_can_capture(b, row, col)) {
                    ui_set_color(r, COL_YELLOW);
                    SDL_FRect inner = { sq.x + 2.0f, sq.y + 2.0f, sq.w - 4.0f, sq.h - 4.0f };
                    SDL_RenderRect(r, &sq);
                    SDL_RenderRect(r, &inner);
                }
            }

            if (b->cells[row][col] != EMPTY) {
                draw_piece(app, b->cells[row][col], sq);
            }
        }
    }

    /* small yellow dots where the selected piece can go */
    if (human_turn && app->sel_row >= 0) {
        for (int dr = -2; dr <= 2; dr++) {
            for (int dc = -2; dc <= 2; dc++) {
                bool cap;
                int tr = app->sel_row + dr;
                int tc = app->sel_col + dc;
                if (board_can_move(b, app->sel_row, app->sel_col, tr, tc, &cap)) {
                    if (cap || !must_capture) {
                        SDL_FRect sq = square_rect(tr, tc);
                        ui_set_color(r, COL_SHADOW);
                        ui_fill_circle(r, sq.x + CELL / 2.0f + 2.0f, sq.y + CELL / 2.0f + 2.0f, CELL * 0.14f);
                        ui_set_color(r, COL_YELLOW);
                        ui_fill_circle(r, sq.x + CELL / 2.0f, sq.y + CELL / 2.0f, CELL * 0.14f);
                    }
                }
            }
        }
    }
}

static void draw_popup(App *app)
{
    SDL_Renderer *r = app->renderer;

    /* darken everything behind the pop-up */
    SDL_SetRenderDrawColor(r, 0, 0, 0, 140);
    SDL_RenderFillRect(r, NULL);

    SDL_FRect box = { 90.0f, 150.0f, 540.0f, 480.0f };
    ui_panel(r, box, COL_BLUE_DARK);
    ui_text_centered(r, "MENU", WIN_W / 2.0f, 180.0f, 4.0f, COL_PINK_LIGHT);
    ui_text_centered(r, "Rappel des règles", WIN_W / 2.0f, 240.0f, 2.0f, COL_YELLOW);
    for (int i = 0; i < SHORT_RULES_COUNT; i++) {
        ui_text_left(r, SHORT_RULES[i], 130.0f, 290.0f + i * 30.0f, 1.5f, COL_PINK_PALE);
    }
    ui_button(r, G_RECTS[G_BTN_CONTINUE], G_LABELS[G_BTN_CONTINUE], BUTTON_YELLOW,
              app->hovered == G_BTN_CONTINUE, false);
    ui_button(r, G_RECTS[G_BTN_QUIT], G_LABELS[G_BTN_QUIT], BUTTON_YELLOW,
              app->hovered == G_BTN_QUIT, false);
}

static void draw_game(App *app)
{
    SDL_Renderer *r = app->renderer;
    char line[96];

    ui_set_color(r, COL_BLUE_DARK);
    SDL_RenderClear(r);

    /* whose turn it is */
    if (app->game_over) {
        SDL_snprintf(line, sizeof line, "%s a gagné !", player_label(&app->config, app->winner));
    } else {
        SDL_snprintf(line, sizeof line, "Au tour de : %s (%s)",
                     player_label(&app->config, app->board.turn), side_name(app->board.turn));
    }
    ui_text_centered(r, line, WIN_W / 2.0f, 12.0f, 2.0f, COL_PINK_LIGHT);

    draw_frame_and_labels(r);
    draw_board(app);

    /* message under the board */
    if (app->message[0] != '\0' && SDL_GetTicks() < app->message_until) {
        ui_text_centered(r, app->message, WIN_W / 2.0f, 642.0f, 2.0f, COL_YELLOW);
    }

    /* small yellow buttons */
    ui_button(r, G_RECTS[G_BTN_UNDO], G_LABELS[G_BTN_UNDO], BUTTON_YELLOW,
              app->hovered == G_BTN_UNDO, false);
    ui_button(r, G_RECTS[G_BTN_RESTART], G_LABELS[G_BTN_RESTART], BUTTON_YELLOW,
              app->hovered == G_BTN_RESTART, false);
    ui_menu_icon(r, G_RECTS[G_BTN_MENU], app->hovered == G_BTN_MENU);

    /* who plays which colour */
    SDL_snprintf(line, sizeof line, "%s (%s)  contre  %s (%s)",
                 player_label(&app->config, PLAYER_WHITE), side_name(PLAYER_WHITE),
                 player_label(&app->config, PLAYER_BROWN), side_name(PLAYER_BROWN));
    ui_text_centered(r, line, WIN_W / 2.0f, 756.0f, 1.5f, COL_PINK_PALE);

    if (app->popup_open) {
        draw_popup(app);
    }
}


//8. SDL CALLBACKS                                                        
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    App *app = SDL_calloc(1, sizeof(App));
    if (app == NULL) {
        return SDL_APP_FAILURE;
    }
    *appstate = app;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    if (!SDL_CreateWindowAndRenderer("Jeu de dames", WIN_W, WIN_H, 0,
                                     &app->window, &app->renderer)) {
        SDL_Log("Window creation failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderVSync(app->renderer, 1);
    /* needed for the transparent shadows */
    SDL_SetRenderDrawBlendMode(app->renderer, SDL_BLENDMODE_BLEND);

    app->pictures[PIC_WHITE_PION] = load_picture(app->renderer, "pion_blanc.png");
    app->pictures[PIC_WHITE_DAME] = load_picture(app->renderer, "dame_blanc.png");
    app->pictures[PIC_BROWN_PION] = load_picture(app->renderer, "pion_marron.png");
    app->pictures[PIC_BROWN_DAME] = load_picture(app->renderer, "dame_marron.png");
    app->pictures[PIC_CROWN]      = load_picture(app->renderer, "couronne.png");

    scores_load(&app->scores);
    feuille1_init(&app->menu);
    app->scene = SCENE_FEUILLE1;
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    App *app = appstate;

    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }

    /* ----- feuille1: the menu ----- */
    if (app->scene == SCENE_FEUILLE1) {
        Feuille1Result res = feuille1_handle_event(&app->menu, event);
        if (res == F1_RESULT_QUIT) {
            return SDL_APP_SUCCESS;
        }
        if (res == F1_RESULT_START) {
            app->config = feuille1_get_config(&app->menu);
            start_game(app);
        }
        return SDL_APP_CONTINUE;
    }

    /* ----- feuille3: end of the game ----- */
    if (app->scene == SCENE_FEUILLE3) {
        Feuille3Result res = feuille3_handle_event(&app->fin, event, &app->history);
        if (res == F3_RESULT_REJOUER) {
            start_game(app);                  /* same settings */
        }
        if (res == F3_RESULT_RETOUR) {
            feuille1_init(&app->menu);
            app->scene = SCENE_FEUILLE1;
        }
        return SDL_APP_CONTINUE;
    }

    /* ----- feuille2: the game ----- */
    if (event->type == SDL_EVENT_MOUSE_MOTION) {
        app->hovered = game_button_at(app, event->motion.x, event->motion.y);
    }
    if (event->type == SDL_EVENT_KEY_DOWN && event->key.key == SDLK_ESCAPE) {
        app->popup_open = !app->popup_open;     /* Esc opens / closes the menu */
        app->hovered = -1;
    }
    if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN && event->button.button == SDL_BUTTON_LEFT) {
        bool back_to_menu = game_click(app, event->button.x, event->button.y);
        if (back_to_menu) {
            feuille1_init(&app->menu);
            app->scene = SCENE_FEUILLE1;
        }
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    App *app = appstate;
    SDL_Renderer *r = app->renderer;

    if (app->scene == SCENE_FEUILLE1) {
        feuille1_render(&app->menu, r, &app->scores);
    }

    if (app->scene == SCENE_FEUILLE2) {
        update_computer(app);
        draw_game(app);
        /* game finished: after a short pause, show feuille3 */
        if (app->game_over && SDL_GetTicks() >= app->end_time) {
            feuille3_open(&app->fin, app->config, app->winner);
            app->scene = SCENE_FEUILLE3;
        }
    }

    if (app->scene == SCENE_FEUILLE3) {
        Feuille3Pictures pics;
        pics.crown = app->pictures[PIC_CROWN];
        pics.white_piece = app->pictures[PIC_WHITE_PION];
        pics.brown_piece = app->pictures[PIC_BROWN_PION];
        feuille3_render(&app->fin, r, &app->history, &pics);
    }

    SDL_RenderPresent(r);
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    (void)result;
    App *app = appstate;
    if (app == NULL) {
        return;
    }
    for (int i = 0; i < PIC_COUNT; i++) {
        if (app->pictures[i] != NULL) {
            SDL_DestroyTexture(app->pictures[i]);
        }
    }
    SDL_DestroyRenderer(app->renderer);
    SDL_DestroyWindow(app->window);
    SDL_free(app);
}
