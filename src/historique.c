//AYMAN TIYAR
#include <SDL3/SDL.h>
#include "historique.h"

void history_clear(History *h)
{
    h->count = 0;
}

void history_add(History *h, Player player, const char *text)
{
    if (h->count >= HISTORY_MAX) {
        return;                       /* list full: very long game */
    }
    h->entries[h->count].player = player;
    SDL_strlcpy(h->entries[h->count].text, text, MOVE_TEXT_MAX);
    h->count = h->count + 1;
}

void history_remove_last(History *h)
{
    if (h->count > 0) {
        h->count = h->count - 1;
    }
}

void square_name(int row, int col, char out[3])
{
    out[0] = (char)('a' + col);             /* column 0 = a */
    out[1] = (char)('0' + (BOARD_SIZE - row));  /* row 7 (bottom) = 1 */
    out[2] = '\0';
}
