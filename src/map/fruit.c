/* fruit.c - Une cerise apparaît deux fois par niveau, sous la boîte des fantômes. */
#include <SDL3/SDL.h>
#include "fruit.h"
#include "integration.h"
#include "maps.h"
#include "menu.h"
#include "pacman.h"
#include "score.h"
#include "sound.h"

#define FRUIT_X BOX_X
#define FRUIT_Y (BOX_Y + 2)
#define FRUIT_SIZE 12           /* Le dessin fait 12 pixels sur 12 */
#define FRUIT_DURATION 9000     /* En millisecondes */

/* 'r' = rouge   'g' = vert   'w' = blanc   '.' = transparent */
static const char *cherry[FRUIT_SIZE] = {
    "........gg..",
    ".......g.g..",
    "......g..g..",
    ".....g...g..",
    "....g....g..",
    ".rrrr....g..",
    "rrrrrr.rrrr.",
    "rwrrrrrrrrrr",
    "rrwrrrrwrrrr",
    "rrrrrrrrwrrr",
    ".rrrr.rrrrrr",
    ".......rrrr."
};

static int first_pellets;       /* Nombre de pastilles au début du niveau */
static int fruit_count;         /* Nombre de cerises déjà apparues */
static bool visible;
static Uint64 fruit_end;        /* Moment où la cerise disparaît */

void start_fruit(void)
{
    first_pellets = pellets;
    fruit_count = 0;
    visible = false;
}

void hide_fruit(void)
{
    visible = false;
}

void update_fruit(int level)
{
    int eaten = first_pellets - pellets;

    /* La première apparaît après 60 pastilles, la seconde après 160. */
    if (!visible && fruit_count < 2 && eaten >= 60 + 100 * fruit_count) {
        visible = true;
        fruit_count++;
        fruit_end = game_time + FRUIT_DURATION;
    }
    if (visible && game_time >= fruit_end) visible = false;

    if (visible && pacman_pos.x == FRUIT_X && pacman_pos.y == FRUIT_Y) {
        visible = false;
        score += 100 * level;
        show_points(FRUIT_X, FRUIT_Y, 100 * level);
        sound_eat();
    }
}

void draw_fruit(void)
{
    if (!visible) return;
    for (int y = 0; y < FRUIT_SIZE; y++) {
        for (int x = 0; x < FRUIT_SIZE; x++) {
            char color = cherry[y][x];
            if (color == '.') continue;
            if (color == 'r') SDL_SetRenderDrawColor(renderer, 230, 30, 50, 255);
            if (color == 'g') SDL_SetRenderDrawColor(renderer, 60, 190, 70, 255);
            if (color == 'w') SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_FRect pixel = { FRUIT_X * TILE + 4 + x * 2, FRUIT_Y * TILE + TOP + 4 + y * 2, 2, 2 };
            SDL_RenderFillRect(renderer, &pixel);
        }
    }
}
