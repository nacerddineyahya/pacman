#include "pacman.h"
#include "maps.h"
#include "menu.h"


Pos pacman_pos;       /* Sa position sur la carte (en cases) */
Pos pacman_dir;       /* Direction dans laquelle il se déplace : (1, 0) = droite, (0, -1) = haut, etc. */
Pos pacman_want_dir;     /* Direction souhaitée par le joueur selon les touches utilisées */
int score;
int power_length;       /* Durée du bonus de puissance, en millisecondes */
Uint64 power_end;       /* Moment où le bonus de puissance prend fin */

void start_pacman(void)
{
    pacman_pos.x = BOX_X;
    pacman_pos.y = BOX_Y + 4;      /* En dessous de la boîte des fantômes */
    pacman_dir.x = pacman_dir.y = pacman_want_dir.x = pacman_want_dir.y = 0;
    score = -10;
    power_end = 0;
}

void move_pacman(void)
{
    /* Change de direction s'il n'y a pas de mur, sinon il continue dans sa direction actuelle. */
    if (is_free(pacman_pos.x + pacman_want_dir.x, pacman_pos.y + pacman_want_dir.y)) {
        pacman_dir.x = pacman_want_dir.x;
        pacman_dir.y = pacman_want_dir.y;
    }
    /* Avance s'il n'y a pas de mur devant lui. */
    if (is_free(pacman_pos.x + pacman_dir.x, pacman_pos.y + pacman_dir.y)) {
        pacman_pos.x += pacman_dir.x;
        pacman_pos.y += pacman_dir.y;
    }
    /* Mange une pastille ou récupère un bonus de puissance. */
    if (map[pacman_pos.y][pacman_pos.x] == '.') {
        map[pacman_pos.y][pacman_pos.x] = ' ';
        pellets--;
        score += 10;
    }
    if (map[pacman_pos.y][pacman_pos.x] == 'o') {
        map[pacman_pos.y][pacman_pos.x] = ' ';
        pellets--;
        score += 50;
        power_end = SDL_GetTicks() + power_length;
    }
}

/* Le bonus de puissance est-il actif ? */
bool has_power(void)
{
    return SDL_GetTicks() < power_end;
}

/* Dessine Pac-Man en faisant pivoter son sprite selon sa direction. */
void draw_pacman(void)
{
    if (pacman_dir.x == 1)  angle = 0;
    if (pacman_dir.y == 1)  angle = 90;
    if (pacman_dir.x == -1) angle = 180;
    if (pacman_dir.y == -1) angle = 270;
    draw_tile(pacman_img, pacman_pos.x, pacman_pos.y, 26, 255, 220, 0);
    angle = 0;
}