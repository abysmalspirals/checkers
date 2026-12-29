//MAGRI ALA et MESKINI RIM
#include <math.h>
#include "ui.h"

const SDL_Color COL_PURPLE_DARK   = {  69,  20, 100, 255 };
const SDL_Color COL_PURPLE_LIGHT  = {  86,  30, 122, 255 };
const SDL_Color COL_BLUE_DARK     = {  20,  28,  66, 255 };
const SDL_Color COL_BLUE_LIGHT    = {  30,  41,  88, 255 };
const SDL_Color COL_PINK          = { 214,  51, 132, 255 };
const SDL_Color COL_PINK_HOVER    = { 232,  86, 158, 255 };
const SDL_Color COL_PINK_SELECTED = { 140,  18,  82, 255 };
const SDL_Color COL_PINK_LIGHT    = { 255, 182, 217, 255 };
const SDL_Color COL_PINK_PALE     = { 255, 228, 240, 255 };
const SDL_Color COL_YELLOW        = { 255, 214, 102, 255 };
const SDL_Color COL_YELLOW_HOVER  = { 255, 232, 160, 255 };
const SDL_Color COL_YELLOW_DARK   = { 214, 156,  36, 255 };
const SDL_Color COL_SHADOW        = {   0,   0,   0, 110 };
const SDL_Color COL_WHITE         = { 255, 255, 255, 255 };
const SDL_Color COL_BOARD_LIGHT   = { 250, 222, 236, 255 };
const SDL_Color COL_BOARD_DARK    = { 112,  52, 128, 255 };

//sizes
#define CHAR_PX          8.0f    /* SDL debug font: 8 x 8 pixels per character */
#define SHADOW_OFFSET    5.0f    /* how far the button shadow is drawn         */
#define OUTLINE_WIDTH    3       /* thickness of the yellow outline            */
#define BACKGROUND_CELL  80.0f   /* size of the background squares             */

//HELPERS basic
void ui_set_color(SDL_Renderer *r, SDL_Color c)
{
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
}

bool ui_point_in(SDL_FRect rect, float x, float y)
{
    SDL_FPoint p;
    p.x = x;
    p.y = y;
    return SDL_PointInRectFloat(&p, &rect);
}

/* Width du texte en pixel (SDL_utf8strlen compte lettre, strlen compte bytes) */
float ui_text_width(const char *text, float scale)
{
    return (float)SDL_utf8strlen(text) * CHAR_PX * scale;
}

/* dessine texte TLC sans ombres. */
static void draw_text_raw(SDL_Renderer *r, const char *text, float x, float y,
                          float scale, SDL_Color color)
{
    ui_set_color(r, color);
    SDL_SetRenderScale(r, scale, scale);
    /* with a render scale, coordinates are divided by the scale */
    SDL_RenderDebugText(r, x / scale, y / scale, text);
    SDL_SetRenderScale(r, 1.0f, 1.0f);
}

void ui_text_left(SDL_Renderer *r, const char *text, float x, float y,
                  float scale, SDL_Color color)
{
    float offset = scale;             /* shadow 1 "font pixel" down-right */
    if (offset < 1.0f) {
        offset = 1.0f;
    }
    draw_text_raw(r, text, x + offset, y + offset, scale, COL_SHADOW);
    draw_text_raw(r, text, x, y, scale, color);
}

void ui_text_centered(SDL_Renderer *r, const char *text, float cx, float y,
                      float scale, SDL_Color color)
{
    float x = cx - ui_text_width(text, scale) / 2.0f;
    ui_text_left(r, text, x, y, scale, color);
}

/* Draws a rectangle outline "width" pixels thick, inside the rectangle. */
static void draw_thick_rect(SDL_Renderer *r, SDL_FRect rect, int width)
{
    for (int i = 0; i < width; i++) {
        SDL_FRect line = rect;
        line.x = rect.x + i;
        line.y = rect.y + i;
        line.w = rect.w - 2 * i;
        line.h = rect.h - 2 * i;
        SDL_RenderRect(r, &line);
    }
}

static void draw_shadow(SDL_Renderer *r, SDL_FRect rect)
{
    SDL_FRect shadow = rect;
    shadow.x = rect.x + SHADOW_OFFSET;
    shadow.y = rect.y + SHADOW_OFFSET;
    ui_set_color(r, COL_SHADOW);
    SDL_RenderFillRect(r, &shadow);
}

/* BUTTONS, PANELS, BACKGROUNDS                                            */
void ui_button(SDL_Renderer *r, SDL_FRect rect, const char *label, ButtonKind kind,
               bool hovered, bool selected)
{
    SDL_Color fill;
    SDL_Color outline;
    SDL_Color text;
    float scale = 2.0f;

    if (kind == BUTTON_PINK) {
        fill = COL_PINK;
        if (hovered) {
            fill = COL_PINK_HOVER;
        }
        if (selected) {
            fill = COL_PINK_SELECTED;
        }
        outline = COL_YELLOW;
        text = COL_WHITE;
    } else {
        fill = COL_YELLOW;
        if (hovered) {
            fill = COL_YELLOW_HOVER;
        }
        outline = COL_YELLOW_DARK;
        text = COL_PURPLE_DARK;
    }

    /* 1. shadow, 2. body, 3. outline */
    draw_shadow(r, rect);
    ui_set_color(r, fill);
    SDL_RenderFillRect(r, &rect);
    ui_set_color(r, outline);
    draw_thick_rect(r, rect, OUTLINE_WIDTH);

    /* 4. label, smaller if it does not fit */
    if (ui_text_width(label, scale) > rect.w - 16) {
        scale = 1.5f;
    }
    float text_y = rect.y + (rect.h - CHAR_PX * scale) / 2.0f;
    if (kind == BUTTON_PINK) {
        ui_text_centered(r, label, rect.x + rect.w / 2.0f, text_y, scale, text);
    } else {
        /* dark text on yellow: no shadow, it would look dirty */
        float x = rect.x + rect.w / 2.0f - ui_text_width(label, scale) / 2.0f;
        draw_text_raw(r, label, x, text_y, scale, text);
    }
}

void ui_menu_icon(SDL_Renderer *r, SDL_FRect rect, bool hovered)
{
    ui_button(r, rect, "", BUTTON_YELLOW, hovered, false);

    /* three horizontal lines */
    ui_set_color(r, COL_PURPLE_DARK);
    float line_w = rect.w * 0.56f;
    float line_h = rect.h * 0.09f;
    float x = rect.x + (rect.w - line_w) / 2.0f;
    for (int i = 0; i < 3; i++) {
        SDL_FRect line;
        line.x = x;
        line.y = rect.y + rect.h * (0.28f + 0.20f * i);
        line.w = line_w;
        line.h = line_h;
        SDL_RenderFillRect(r, &line);
    }
}

void ui_panel(SDL_Renderer *r, SDL_FRect rect, SDL_Color fill)
{
    draw_shadow(r, rect);
    ui_set_color(r, fill);
    SDL_RenderFillRect(r, &rect);
    ui_set_color(r, COL_YELLOW);
    draw_thick_rect(r, rect, OUTLINE_WIDTH);
}

void ui_checker_background(SDL_Renderer *r, SDL_Color a, SDL_Color b)
{
    int cols = (int)(WIN_W / BACKGROUND_CELL) + 1;
    int rows = (int)(WIN_H / BACKGROUND_CELL) + 1;
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            SDL_FRect sq;
            sq.x = col * BACKGROUND_CELL;
            sq.y = row * BACKGROUND_CELL;
            sq.w = BACKGROUND_CELL;
            sq.h = BACKGROUND_CELL;
            if ((row + col) % 2 == 0) {
                ui_set_color(r, a);
            } else {
                ui_set_color(r, b);
            }
            SDL_RenderFillRect(r, &sq);
        }
    }
}

void ui_fill_circle(SDL_Renderer *r, float cx, float cy, float radius)
{
    for (float dy = -radius; dy <= radius; dy += 1.0f) {
        float dx = sqrtf(radius * radius - dy * dy);
        SDL_RenderLine(r, cx - dx, cy + dy, cx + dx, cy + dy);
    }
}
