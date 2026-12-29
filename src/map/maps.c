/* maps.c - '#' = mur   '.' = pastille   'o' = bonus de puissance   ' ' = vide   '-' = porte de la boîte des fantômes */
#include "maps.h"

char map[H][W];
int pellets;        /* Nombre de pastilles restantes à manger */

/* Les 4 directions : haut, gauche, bas, droite. */
int DX[4] = { 0, -1, 0, 1 };
int DY[4] = { -1, 0, 1, 0 };

/* Peut-on se déplacer sur cette case ? (La porte est réservée aux fantômes qui sortent de la boîte.) */
bool is_free(int x, int y)
{
    return map[y][x] != '#' && map[y][x] != '-';
}

void make_map(void)
{
    /* Des murs sur les bordures et sur chaque case de coordonnées paires, des pastilles ailleurs. */
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            if (x == 0 || y == 0 || x == W - 1 || y == H - 1 || (x % 2 == 0 && y % 2 == 0))
                map[y][x] = '#';
            else
                map[y][x] = '.';
        }
    }

    /* Chaque mur intérieur s'étend vers la droite, vers le bas ou ne s'étend pas du tout.
     * Jamais vers la gauche ni vers le haut : ainsi, aucune zone ne peut être complètement fermée. */
    for (int y = 2; y < H - 1; y += 2) {
        for (int x = 2; x < W - 1; x += 2) {
            /* Aucun mur ne doit s'étendre à proximité de la boîte des fantômes. */
            if (SDL_abs(x - BOX_X) <= 3 && SDL_abs(y - BOX_Y) <= 1) continue;
            int r = SDL_rand(3);            /* 0, 1 ou 2 */
            if (r == 0) map[y][x + 1] = '#';
            if (r == 1) map[y + 1][x] = '#';
        }
    }

    /* La boîte des fantômes */
    for (int y = BOX_Y - 1; y <= BOX_Y + 1; y++)
        for (int x = BOX_X - 3; x <= BOX_X + 3; x++)
            map[y][x] = '#';
    for (int x = BOX_X - 2; x <= BOX_X + 2; x++)
        map[BOX_Y][x] = ' ';
    /* La porte de la boîte des fantômes */
    map[BOX_Y - 1][BOX_X] = '-';

    /* Un bonus de puissance dans chaque coin. */
    map[1][1] = map[1][W - 2] = map[H - 2][1] = map[H - 2][W - 2] = 'o';

    /* Pac-Man commence sur une case vide. */
    map[START_Y][BOX_X] = ' ';

    /* Compter le nombre de pastilles à manger. */
    pellets = 0;
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++)
            if (map[y][x] == '.' || map[y][x] == 'o') pellets++;
}

/* Affichage de la carte. */
void draw_map(void)
{
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            if (map[y][x] == '#') draw_tile(wall_img, x, y, TILE, 30, 40, 180);
            if (map[y][x] == '-') draw_tile(door_img, x, y, 18, 255, 150, 200);
            if (map[y][x] == '.') draw_tile(pellet_img, x, y, 4, 255, 255, 255);
            if (map[y][x] == 'o' && (SDL_GetTicks() / 200) % 4 != 0)     /* Il clignote */
                draw_tile(power_img, x, y, 14, 255, 255, 255);
        }
    }
}

