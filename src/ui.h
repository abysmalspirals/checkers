//MESKINI RIM et ALA MAGRI
#ifndef UI_H
#define UI_H

#include <stdbool.h>
#include <SDL3/SDL.h>

/*coleur palette */
extern const SDL_Color COL_PURPLE_DARK;    /* feuille1 background          */
extern const SDL_Color COL_PURPLE_LIGHT;   /* feuille1 background squares  */
extern const SDL_Color COL_BLUE_DARK;      /* feuille2 / feuille3 / scores */
extern const SDL_Color COL_BLUE_LIGHT;     /* dark blue background squares */
extern const SDL_Color COL_PINK;           /* pink buttons                 */
extern const SDL_Color COL_PINK_HOVER;
extern const SDL_Color COL_PINK_SELECTED;
extern const SDL_Color COL_PINK_LIGHT;     /* titles, board frame          */
extern const SDL_Color COL_PINK_PALE;      /* normal text                  */
extern const SDL_Color COL_YELLOW;         /* outlines, small buttons      */
extern const SDL_Color COL_YELLOW_HOVER;
extern const SDL_Color COL_YELLOW_DARK;    /* outline of the yellow buttons */
extern const SDL_Color COL_SHADOW;         /* transparent black            */
extern const SDL_Color COL_WHITE;
extern const SDL_Color COL_BOARD_LIGHT;    /* light squares of the game board */
extern const SDL_Color COL_BOARD_DARK;     /* dark squares of the game board  */

/* window */
#define WIN_W 720
#define WIN_H 800

/* Two kinds of buttons. */
typedef enum {
    BUTTON_PINK,    
    BUTTON_YELLOW  
} ButtonKind;

void  ui_set_color(SDL_Renderer *r, SDL_Color c);
bool  ui_point_in(SDL_FRect rect, float x, float y);
float ui_text_width(const char *text, float scale);

/* Text with a soft shadow. */
void ui_text_centered(SDL_Renderer *r, const char *text, float cx, float y,
                      float scale, SDL_Color color);
void ui_text_left(SDL_Renderer *r, const char *text, float x, float y,
                  float scale, SDL_Color color);

void ui_button(SDL_Renderer *r, SDL_FRect rect, const char *label, ButtonKind kind,
               bool hovered, bool selected);

void ui_menu_icon(SDL_Renderer *r, SDL_FRect rect, bool hovered);

void ui_panel(SDL_Renderer *r, SDL_FRect rect, SDL_Color fill);//box

void ui_checker_background(SDL_Renderer *r, SDL_Color a, SDL_Color b);//board

void ui_fill_circle(SDL_Renderer *r, float cx, float cy, float radius);

#endif
