//MESKINI RIM et AYMAN TIYAR
#include "feuille3.h"
#include "ui.h"

typedef enum {
    F3_BTN_HISTORY,
    F3_BTN_REPLAY,
    F3_BTN_BACK,          /* back to feuille1 */
    F3_BTN_PREV,          /* history: previous page */
    F3_BTN_NEXT,          /* history: next page */
    F3_BTN_HISTORY_BACK,  /* history: back to the result */
    F3_BTN_COUNT
} F3Button;

static const SDL_FRect F3_RECTS[F3_BTN_COUNT] = {
    { 230.0f, 520.0f, 260.0f, 58.0f },   /* Historique */
    { 230.0f, 604.0f, 260.0f, 58.0f },   /* Rejouer    */
    { 230.0f, 688.0f, 260.0f, 58.0f },   /* Retour     */
    {  60.0f, 660.0f,  64.0f, 44.0f },   /* <          */
    { 596.0f, 660.0f,  64.0f, 44.0f },   /* >          */
    { 240.0f, 722.0f, 240.0f, 58.0f },   /* Retour (history) */
};

static const char *const F3_LABELS[F3_BTN_COUNT] = {
    "Historique", "Rejouer", "Retour", "<", ">", "Retour"
};

#define ROWS_PER_PAGE 18   /* lines of the history shown on one page */

/* Number of lines of the history: one line = one white move + one brown move. */
static int history_rows(const History *h)
{
    return (h->count + 1) / 2;
}

static int history_pages(const History *h)
{
    int pages = (history_rows(h) + ROWS_PER_PAGE - 1) / ROWS_PER_PAGE;
    if (pages < 1) {
        pages = 1;
    }
    return pages;
}

/* Is this button visible on the current screen? */
static bool button_visible(const Feuille3 *f, int id)
{
    if (f->screen == F3_SCREEN_RESULT) {
        if (id == F3_BTN_HISTORY || id == F3_BTN_REPLAY || id == F3_BTN_BACK) {
            return true;
        }
        return false;
    }
    if (id == F3_BTN_PREV || id == F3_BTN_NEXT || id == F3_BTN_HISTORY_BACK) {
        return true;
    }
    return false;
}

static int button_at(const Feuille3 *f, float x, float y)
{
    for (int i = 0; i < F3_BTN_COUNT; i++) {
        if (button_visible(f, i) && ui_point_in(F3_RECTS[i], x, y)) {
            return i;
        }
    }
    return -1;
}

/* public functions */

void feuille3_open(Feuille3 *f, GameConfig config, Player winner)
{
    f->screen = F3_SCREEN_RESULT;
    f->config = config;
    f->winner = winner;
    f->page = 0;
    f->hovered = -1;
}

Feuille3Result feuille3_handle_event(Feuille3 *f, const SDL_Event *event, const History *h)
{
    if (event->type == SDL_EVENT_MOUSE_MOTION) {
        f->hovered = button_at(f, event->motion.x, event->motion.y);
        return F3_RESULT_NONE;
    }
    if (event->type == SDL_EVENT_KEY_DOWN && event->key.key == SDLK_ESCAPE) {
        if (f->screen == F3_SCREEN_HISTORY) {
            f->screen = F3_SCREEN_RESULT;
            return F3_RESULT_NONE;
        }
        return F3_RESULT_RETOUR;
    }
    if (event->type != SDL_EVENT_MOUSE_BUTTON_DOWN || event->button.button != SDL_BUTTON_LEFT) {
        return F3_RESULT_NONE;
    }

    int id = button_at(f, event->button.x, event->button.y);
    switch (id) {
    case F3_BTN_HISTORY:
        f->screen = F3_SCREEN_HISTORY;
        f->page = 0;
        break;
    case F3_BTN_REPLAY:
        return F3_RESULT_REJOUER;
    case F3_BTN_BACK:
        return F3_RESULT_RETOUR;
    case F3_BTN_PREV:
        if (f->page > 0) {
            f->page = f->page - 1;
        }
        break;
    case F3_BTN_NEXT:
        if (f->page < history_pages(h) - 1) {
            f->page = f->page + 1;
        }
        break;
    case F3_BTN_HISTORY_BACK:
        f->screen = F3_SCREEN_RESULT;
        break;
    default:
        break;
    }
    f->hovered = -1;
    return F3_RESULT_NONE;
}

/* One player column of the result: crown, name, colour, piece. */
static void draw_player(const Feuille3 *f, SDL_Renderer *r, const Feuille3Pictures *pics,
                        Player side, float cx)
{
    char colour[32];

    if (side == f->winner) {
        SDL_FRect crown = { cx - 55.0f, 140.0f, 110.0f, 110.0f };
        SDL_RenderTexture(r, pics->crown, NULL, &crown);
    }

    ui_text_centered(r, player_label(&f->config, side), cx, 254.0f, 2.0f, COL_PINK_LIGHT);
    SDL_snprintf(colour, sizeof colour, "(%s)", side_name(side));
    ui_text_centered(r, colour, cx, 286.0f, 1.5f, COL_PINK_PALE);

    SDL_FRect piece = { cx - 45.0f, 318.0f, 90.0f, 90.0f };
    if (side == PLAYER_WHITE) {
        SDL_RenderTexture(r, pics->white_piece, NULL, &piece);
    } else {
        SDL_RenderTexture(r, pics->brown_piece, NULL, &piece);
    }
}

static void draw_result(const Feuille3 *f, SDL_Renderer *r, const Feuille3Pictures *pics)
{
    char line[64];
    Player left = f->config.player1_color;       /* Joueur 1 always on the left */
    Player right = config_player2_color(&f->config);

    ui_text_centered(r, "FIN DE LA PARTIE", WIN_W / 2.0f, 50.0f, 4.0f, COL_PINK_LIGHT);

    SDL_FRect box = { 60.0f, 120.0f, 600.0f, 370.0f };
    ui_panel(r, box, COL_BLUE_DARK);

    draw_player(f, r, pics, left, 200.0f);
    draw_player(f, r, pics, right, 520.0f);

    /* 1 - 0 or 0 - 1 (left score - right score) */
    if (f->winner == left) {
        ui_text_centered(r, "1 - 0", WIN_W / 2.0f, 343.0f, 5.0f, COL_YELLOW);
    } else {
        ui_text_centered(r, "0 - 1", WIN_W / 2.0f, 343.0f, 5.0f, COL_YELLOW);
    }

    SDL_snprintf(line, sizeof line, "%s a gagné !", player_label(&f->config, f->winner));
    ui_text_centered(r, line, WIN_W / 2.0f, 440.0f, 2.0f, COL_YELLOW);
}

static void draw_history(const Feuille3 *f, SDL_Renderer *r, const History *h)
{
    char text[96];

    ui_text_centered(r, "HISTORIQUE", WIN_W / 2.0f, 40.0f, 4.0f, COL_PINK_LIGHT);

    SDL_FRect box = { 40.0f, 100.0f, 640.0f, 540.0f };
    ui_panel(r, box, COL_BLUE_DARK);
    ui_text_left(r, "N°", 64.0f, 120.0f, 1.5f, COL_YELLOW);
    SDL_snprintf(text, sizeof text, "Blanc (%s)", player_label(&f->config, PLAYER_WHITE));
    ui_text_left(r, text, 130.0f, 120.0f, 1.5f, COL_YELLOW);
    SDL_snprintf(text, sizeof text, "Marron (%s)", player_label(&f->config, PLAYER_BROWN));
    ui_text_left(r, text, 400.0f, 120.0f, 1.5f, COL_YELLOW);

    if (h->count == 0) {
        ui_text_centered(r, "Aucun coup joué.", WIN_W / 2.0f, 300.0f, 2.0f, COL_PINK_PALE);
    }

    /* the moves of this page: line i = white move (entry 2i) + brown move (entry 2i+1) */
    int first = f->page * ROWS_PER_PAGE;
    for (int i = 0; i < ROWS_PER_PAGE; i++) {
        int row = first + i;
        if (row >= history_rows(h)) {
            break;
        }
        float y = 156.0f + i * 26.0f;
        SDL_snprintf(text, sizeof text, "%d.", row + 1);
        ui_text_left(r, text, 64.0f, y, 1.5f, COL_PINK_LIGHT);
        ui_text_left(r, h->entries[2 * row].text, 130.0f, y, 1.5f, COL_PINK_PALE);
        if (2 * row + 1 < h->count) {
            ui_text_left(r, h->entries[2 * row + 1].text, 400.0f, y, 1.5f, COL_PINK_PALE);
        }
    }

    SDL_snprintf(text, sizeof text, "Page %d / %d", f->page + 1, history_pages(h));
    ui_text_centered(r, text, WIN_W / 2.0f, 674.0f, 2.0f, COL_PINK_PALE);
}

void feuille3_render(const Feuille3 *f, SDL_Renderer *r, const History *h,
                     const Feuille3Pictures *pics)
{
    ui_checker_background(r, COL_BLUE_DARK, COL_BLUE_LIGHT);

    if (f->screen == F3_SCREEN_RESULT) {
        draw_result(f, r, pics);
    } else {
        draw_history(f, r, h);
    }

    for (int i = 0; i < F3_BTN_COUNT; i++) {
        if (button_visible(f, i)) {
            ButtonKind kind = BUTTON_PINK;
            if (i == F3_BTN_PREV || i == F3_BTN_NEXT) {
                kind = BUTTON_YELLOW;      /* small buttons are yellow */
            }
            ui_button(r, F3_RECTS[i], F3_LABELS[i], kind, f->hovered == i, false);
        }
    }
}
