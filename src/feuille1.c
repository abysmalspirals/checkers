/* MAGRI ALA, jai cherche un exemple de sdl3 ou on associe un boutton a des fonctions specifiques.
Pour la declaration de mes parametres jai cherche les codes qui existent deja sur le site selon chaque type:
https://wiki.libsdl.org/SDL3/CategoryHints */
/* MESKINI RIM, jai dessiner les ombres des textes et des bouttons, ainsi que d ecrire rules_texte
et afficher le score lorsquon qppuie sur le boutton menu dans la feuille 1 */
#include "feuille1.h"
#include "ui.h"

//1. TEXTES                        
typedef enum {
    BTN_COMP,
    BTN_HUMAN,
    BTN_RULES,
    BTN_QUIT,
    BTN_COLOR_WHITE,
    BTN_COLOR_BROWN,
    BTN_START,
    BTN_BACK,
    BTN_SCORES,          
    BTN_COUNT            //nombre de bouttons
} ButtonId;

static const char *const BUTTON_LABELS[BTN_COUNT] = {
    "Machine",           // BTN_COMP        
    "Humain",            // BTN_HUMAN       
    "Règles",            // BTN_RULES       
    "Quitter",           // BTN_QUIT        
    "Blanc",             // BTN_COLOR_WHITE 
    "Marron",            // BTN_COLOR_BROWN 
    "Jouer",             // BTN_START       
    "Retour",            // BTN_BACK        
    ""                   // BTN_SCORES
};

static const char *const TXT_TITLE      = "JEU DE DAMES";
static const char *const TXT_SETUP_1P   = "1 joueur : vous contre l'ordinateur";
static const char *const TXT_SETUP_2P   = "2 joueurs sur cette machine";
static const char *const TXT_CHOOSE     = "Joueur 1, choisis ta couleur :";
static const char *const TXT_OPPONENT1P = "L'ordinateur joue";
static const char *const TXT_OPPONENT2P = "Joueur 2 joue";
static const char *const TXT_FIRST_MOVE = "(Les Blancs jouent toujours en premier)";
static const char *const TXT_RULES      = "Règles du jeu";
static const char *const TXT_SCORES     = "SCORES";

static const char *const RULES_TEXT[] = {
    "- Le damier a 8 x 8 cases. Les pièces restent",
    "  toujours sur les cases foncées.",
    "- Chaque joueur commence avec 12 pions.",
    "- Les Blancs jouent toujours en premier.",
    "- Un pion avance d'une case en diagonale.",
    "- Pour prendre, on saute par-dessus une pièce",
    "  adverse et on atterrit sur la case vide",
    "  juste derrière.",
    "- La prise est obligatoire.",
    "- Après une prise, si la même pièce peut",
    "  encore prendre, elle continue.",
    "- Un pion qui arrive sur la dernière rangée",
    "  devient une dame (avec une couronne).",
    "- La dame avance et recule en diagonale.",
    "- Un joueur sans pièce ou bloqué a perdu.",
}; //MESKINI RIM partie de RULES_TEXT

// 2. POSITIONNEMENT window is WIN_W x WIN_H = 720 x 800)
typedef struct { // CENTRE cest (cx, cy)
    ButtonId id;
    float cx, cy;
    float w, h;
} ButtonPlace;

#define BIG_W 240.0f 
#define BIG_H 58.0f

static const ButtonPlace MAIN_LAYOUT[] = {
    { BTN_COMP,   360.0f, 304.0f, BIG_W, BIG_H },
    { BTN_HUMAN,  360.0f, 392.0f, BIG_W, BIG_H },
    { BTN_RULES,  360.0f, 480.0f, BIG_W, BIG_H },
    { BTN_QUIT,   360.0f, 568.0f, BIG_W, BIG_H },
    { BTN_SCORES,  48.0f,  48.0f, 48.0f, 48.0f },  
};

static const ButtonPlace SETUP_LAYOUT[] = {
    { BTN_COLOR_WHITE, 230.0f, 336.0f, BIG_W, BIG_H },
    { BTN_COLOR_BROWN, 490.0f, 336.0f, BIG_W, BIG_H },
    { BTN_START,       360.0f, 576.0f, BIG_W, BIG_H },
    { BTN_BACK,        360.0f, 672.0f, BIG_W, BIG_H },
};

static const ButtonPlace RULES_LAYOUT[] = {
    { BTN_BACK, 360.0f, 720.0f, BIG_W, BIG_H },
};

static const ButtonPlace SCORES_LAYOUT[] = {
    { BTN_BACK, 360.0f, 672.0f, BIG_W, BIG_H },
};

#define COUNT_OF(a) ((int)(sizeof(a) / sizeof((a)[0]))) //pour savoir la taille du tableau


// 3. MOVING POINTS dapres le SDL3 "points" exemple 
#define MIN_PIXELS_PER_SECOND 30   
#define MAX_PIXELS_PER_SECOND 60  

static float random_speed(void)
{
    return MIN_PIXELS_PER_SECOND + SDL_randf() * (MAX_PIXELS_PER_SECOND - MIN_PIXELS_PER_SECOND);
}

static void points_init(Feuille1 *m)
{
    for (int i = 0; i < MENU_NUM_POINTS; i++) {
        m->points[i].x = SDL_randf() * (float)WIN_W;
        m->points[i].y = SDL_randf() * (float)WIN_H;
        m->point_speeds[i] = random_speed();
    }
    m->last_time = SDL_GetTicks();
}

static void points_update(Feuille1 *m) //FPS
{
    Uint64 now = SDL_GetTicks();
    float elapsed = (float)(now - m->last_time) / 1000.0f;   /* seconds since last frame */
    m->last_time = now;
    if (elapsed > 0.1f) {
        elapsed = 0.1f;   /* coming back from another page: don't make the points jump */
    }

    for (int i = 0; i < MENU_NUM_POINTS; i++) {
        float distance = elapsed * m->point_speeds[i];
        m->points[i].x += distance;
        m->points[i].y += distance;
        if (m->points[i].x >= WIN_W || m->points[i].y >= WIN_H) {
            if (SDL_rand(2)) {                       /* restart on the top edge */
                m->points[i].x = SDL_randf() * (float)WIN_W;
                m->points[i].y = 0.0f;
            } else {                                 /* or on the left edge */
                m->points[i].x = 0.0f;
                m->points[i].y = SDL_randf() * (float)WIN_H;
            }
            m->point_speeds[i] = random_speed();
        }
    }
}

// 4. HELPERS 
  /* jai utilise l AI dans cette partie
  prompt: based on the code that i had just sent to you,help me make my code better. i want to make my buttons be able to clicked
   so that i can choose the color as indicated (white or brown) and do other stuff like start the game
   or quit or read the rules that i will give later on.
   */                                                        
static const ButtonPlace *screen_layout(Feuille1Screen screen, int *count)//combien de boutton et leur liste
{
    if (screen == F1_SCREEN_SETUP) { //must have pointeur
        *count = COUNT_OF(SETUP_LAYOUT);
        return SETUP_LAYOUT;
    }
    if (screen == F1_SCREEN_RULES) {
        *count = COUNT_OF(RULES_LAYOUT);
        return RULES_LAYOUT;
    }
    if (screen == F1_SCREEN_SCORES) {
        *count = COUNT_OF(SCORES_LAYOUT);
        return SCORES_LAYOUT;
    }
    *count = COUNT_OF(MAIN_LAYOUT);
    return MAIN_LAYOUT;
}

static SDL_FRect button_rect(const ButtonPlace *p)
{
    SDL_FRect rect;
    rect.x = p->cx - p->w / 2.0f;
    rect.y = p->cy - p->h / 2.0f;
    rect.w = p->w;
    rect.h = p->h;
    return rect;
}

static int button_at(const Feuille1 *m, float x, float y)/* Which button is at pixel (x, y)? id, or -1  */
{
    int count;
    const ButtonPlace *layout = screen_layout(m->screen, &count); //LIEN
    for (int i = 0; i < count; i++) {
        if (ui_point_in(button_rect(&layout[i]), x, y)) {
            return layout[i].id;
        }
    }
    return -1;
}

static bool button_is_selected(const Feuille1 *m, int id)
{
    if (id == BTN_COLOR_WHITE && m->config.player1_color == PLAYER_WHITE) {
        return true;
    }
    if (id == BTN_COLOR_BROWN && m->config.player1_color == PLAYER_BROWN) {
        return true;
    }
    return false;
}

static Feuille1Result press_button(Feuille1 *m, int id)//boutton clique
{
    Feuille1Screen before = m->screen;
    Feuille1Result result = F1_RESULT_NONE;

    switch (id) {
    case BTN_COMP:
        m->config.mode = MODE_COMP;
        m->config.player1_color = PLAYER_WHITE;   // par defaut blanc
        m->screen = F1_SCREEN_SETUP;
        break;
    case BTN_HUMAN:
        m->config.mode = MODE_HUMAN;
        m->config.player1_color = PLAYER_WHITE; // m choice, result
        m->screen = F1_SCREEN_SETUP;
        break;
    case BTN_RULES:
        m->screen = F1_SCREEN_RULES;
        break;
    case BTN_QUIT:
        result = F1_RESULT_QUIT;
        break;
    case BTN_COLOR_WHITE:
        m->config.player1_color = PLAYER_WHITE;
        break;
    case BTN_COLOR_BROWN:
        m->config.player1_color = PLAYER_BROWN;
        break;
    case BTN_START:
        m->screen = F1_SCREEN_MAIN;   // pour que menu soit excecute
        result = F1_RESULT_START;
        break;
    case BTN_BACK:
        m->screen = F1_SCREEN_MAIN;
        break;
    case BTN_SCORES:
        m->screen = F1_SCREEN_SCORES;
        break;
    default:                          // en dehors du boutton
        break;
    }

    if (m->screen != before) {
        m->hovered = -1;              //si boutton es deplace, on oublie ca place ancienne
    }
    return result;
}


// 5. DRAWING EACH PAGE 
static void draw_buttons(const Feuille1 *m, SDL_Renderer *r)
{
    int count;
    const ButtonPlace *layout = screen_layout(m->screen, &count);
    for (int i = 0; i < count; i++) {
        SDL_FRect rect = button_rect(&layout[i]);
        bool hovered = (m->hovered == (int)layout[i].id);
        if (layout[i].id == BTN_SCORES) {
            ui_menu_icon(r, rect, hovered);
        } else {
            ui_button(r, rect, BUTTON_LABELS[layout[i].id], BUTTON_PINK, hovered,
                      button_is_selected(m, layout[i].id));
        }
    }
}

static void draw_title(SDL_Renderer *r, const char *text)
{
    ui_text_centered(r, text, WIN_W / 2.0f, 80.0f, 5.0f, COL_PINK_LIGHT);
}


static void draw_setup(const Feuille1 *m, SDL_Renderer *r)
{
    char line[96];
    const char *subtitle = TXT_SETUP_2P;
    const char *opponent = TXT_OPPONENT2P;
    if (m->config.mode == MODE_COMP) {
        subtitle = TXT_SETUP_1P;
        opponent = TXT_OPPONENT1P;
    }

    SDL_FRect box = { 60.0f, 170.0f, 600.0f, 340.0f };
    ui_panel(r, box, COL_PURPLE_DARK); //shadow et outline

    ui_text_centered(r, subtitle, WIN_W / 2.0f, 200.0f, 2.0f, COL_PINK_PALE); //text et soft shadow
    ui_text_centered(r, TXT_CHOOSE, WIN_W / 2.0f, 260.0f, 2.0f, COL_PINK_PALE);
    SDL_snprintf(line, sizeof line, "%s %s.", opponent, //nb de bytes
                 side_name(config_player2_color(&m->config))); //quel joueur
    ui_text_centered(r, line, WIN_W / 2.0f, 410.0f, 2.0f, COL_PINK_PALE);
    ui_text_centered(r, TXT_FIRST_MOVE, WIN_W / 2.0f, 460.0f, 1.5f, COL_YELLOW);
}

static void draw_rules(SDL_Renderer *r) 
{
    SDL_FRect box = { 50.0f, 160.0f, 620.0f, 500.0f };
    ui_panel(r, box, COL_PURPLE_DARK);
    ui_text_centered(r, TXT_RULES, WIN_W / 2.0f, 185.0f, 3.0f, COL_YELLOW);
    for (int i = 0; i < COUNT_OF(RULES_TEXT); i++) {
        ui_text_left(r, RULES_TEXT[i], 82.0f, 245.0f + i * 26.0f, 1.5f, COL_PINK_PALE);
    }
}

static void draw_scores(SDL_Renderer *r, const Scores *scores)
{
    const char *names[SCORE_COUNT] = { "Joueur 1", "Joueur 2", "Ordinateur" };
    char number[16];

    SDL_FRect box = { 80.0f, 210.0f, 560.0f, 340.0f };
    ui_panel(r, box, COL_BLUE_DARK);

    ui_text_left(r, "Victoires", 330.0f, 250.0f, 2.0f, COL_YELLOW);
    ui_text_left(r, "Défaites", 490.0f, 250.0f, 2.0f, COL_YELLOW);
    for (int i = 0; i < SCORE_COUNT; i++) {
        float y = 330.0f + i * 70.0f;
        ui_text_left(r, names[i], 110.0f, y, 2.5f, COL_PINK_LIGHT);
        SDL_snprintf(number, sizeof number, "%d", scores->wins[i]);
        ui_text_centered(r, number, 402.0f, y, 2.5f, COL_WHITE);
        SDL_snprintf(number, sizeof number, "%d", scores->losses[i]);
        ui_text_centered(r, number, 554.0f, y, 2.5f, COL_WHITE);
    }
}

// 6. PUBLIC FUNCTIONS les parametres qui lie entre click et boutton
void feuille1_init(Feuille1 *m) 
{
    m->screen  = F1_SCREEN_MAIN;
    m->config  = game_config_default();
    m->hovered = -1;
    points_init(m);
}

Feuille1Result feuille1_handle_event(Feuille1 *m, const SDL_Event *event)
{
    if (event->type == SDL_EVENT_MOUSE_MOTION) {
        m->hovered = button_at(m, event->motion.x, event->motion.y);
    }
    if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        if (event->button.button == SDL_BUTTON_LEFT) {
            return press_button(m, button_at(m, event->button.x, event->button.y));
        }
    }
    if (event->type == SDL_EVENT_KEY_DOWN) {
        if (event->key.key == SDLK_ESCAPE) {
            if (m->screen == F1_SCREEN_MAIN) {
                return F1_RESULT_QUIT;
            }
            press_button(m, BTN_BACK);
        }
    }
    return F1_RESULT_NONE;
}

void feuille1_render(Feuille1 *m, SDL_Renderer *r, const Scores *scores)
{
    //MESKINI RIM
    if (m->screen == F1_SCREEN_SCORES) {
        ui_checker_background(r, COL_BLUE_DARK, COL_BLUE_LIGHT);
    } else {
        ui_checker_background(r, COL_PURPLE_DARK, COL_PURPLE_LIGHT);
    }

    //les points (neige)
    if (m->screen == F1_SCREEN_MAIN) {
        points_update(m);
        ui_set_color(r, COL_PINK_LIGHT);
        SDL_RenderPoints(r, m->points, MENU_NUM_POINTS);
    }

    if (m->screen == F1_SCREEN_SCORES) {//scores
        draw_title(r, TXT_SCORES);
    } else {
        draw_title(r, TXT_TITLE);
    }

    if (m->screen == F1_SCREEN_SETUP) {
        draw_setup(m, r);
    }
    if (m->screen == F1_SCREEN_RULES) {
        draw_rules(r);
    }
    if (m->screen == F1_SCREEN_SCORES) {
        draw_scores(r, scores);
    }

    draw_buttons(m, r);
}

GameConfig feuille1_get_config(const Feuille1 *m)
{
    return m->config;
}