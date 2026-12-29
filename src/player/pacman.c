#include "pacman.h"
#include "ghost.h"
#include "integration.h"
#include "maps.h"
#include "menu.h"
#include "sound.h"


Pos pacman_pos;       /* Sa position sur la carte (en cases) */
Pos pacman_old;       /* La case qu'il vient de quitter */
Pos pacman_dir;       /* Direction dans laquelle il se déplace : (1, 0) = droite, (0, -1) = haut, etc. */
Pos pacman_want_dir;     /* Direction souhaitée par le joueur selon les touches utilisées */
Uint64 pacman_move_time;    /* Moment de son dernier déplacement */
int pacman_angle;       /* Rotation de son image */
int score;
int power_length;       /* Durée du bonus de puissance, en millisecondes */
Uint64 power_end;       /* Moment où le bonus de puissance prend fin */

/* Replace Pac-Man à son point de départ. Le score ne change pas. */
void start_pacman(void)
{
    pacman_pos.x = BOX_X;
    pacman_pos.y = START_Y;      /* En dessous de la boîte des fantômes */
    pacman_old = pacman_pos;
    pacman_dir.x = pacman_dir.y = pacman_want_dir.x = pacman_want_dir.y = 0;
    pacman_move_time = game_time;
    pacman_angle = 0;
    power_end = 0;
}

void move_pacman(void)
{
    pacman_old = pacman_pos;
    pacman_move_time = game_time;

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
        sound_pellet();
    }
    if (map[pacman_pos.y][pacman_pos.x] == 'o') {
        map[pacman_pos.y][pacman_pos.x] = ' ';
        pellets--;
        score += 50;
        power_end = game_time + power_length;
        ghost_points = 200;     /* Le premier fantôme mangé vaut 200 points */
        sound_power();
    }
}

/* Le bonus de puissance est-il actif ? */
bool has_power(void)
{
    return game_time < power_end;
}

/* Position entre deux cases, pour que les déplacements soient fluides.
 * Au début du déplacement on est sur la case from, à la fin sur la case to. */
float slide(int from, int to, Uint64 start, int delay)
{
    float progress = (float)(game_time - start) / delay;
    if (progress > 1) progress = 1;
    return from + (to - from) * progress;
}

float pacman_x(void)
{
    return slide(pacman_old.x, pacman_pos.x, pacman_move_time, PACMAN_DELAY);
}

float pacman_y(void)
{
    return slide(pacman_old.y, pacman_pos.y, pacman_move_time, PACMAN_DELAY);
}

/* Dessine Pac-Man en faisant pivoter son sprite selon sa direction. */
void draw_pacman(void)
{
    SDL_Texture *image = pacman_img;
    bool moving = pacman_pos.x != pacman_old.x || pacman_pos.y != pacman_old.y;

    /* Il ouvre et ferme la bouche quand il avance. */
    if (moving && (game_time / 100) % 2 == 0) image = pacman_closed_img;

    if (pacman_dir.x == 1)  pacman_angle = 0;
    if (pacman_dir.y == 1)  pacman_angle = 90;
    if (pacman_dir.x == -1) pacman_angle = 180;
    if (pacman_dir.y == -1) pacman_angle = 270;
    angle = pacman_angle;
    draw_tile(image, pacman_x(), pacman_y(), 26, 255, 220, 0);
    angle = 0;
}

/* Pac-Man tourne sur lui-même et rétrécit. progress va de 0 (début) à 1 (fin). */
void draw_dead_pacman(float progress)
{
    if (progress > 1) return;
    float size = TILE * (1 - progress);
    float space = (TILE - size) / 2;
    draw_image(pacman_img, pacman_x() * TILE + space, pacman_y() * TILE + TOP + space,
               size, pacman_angle + (int)(720 * progress));
}
