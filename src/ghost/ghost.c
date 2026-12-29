#include "ghost.h"
#include "pacman.h"
#include "maps.h"
#include "integration.h"
#include "score.h"
#include "sound.h"


Ghost ghost[4];
int ghost_count;        /* Nombre de fantômes. Dépend de la difficulté : 3 ou 4 */
int ghost_points = 200;     /* Points du prochain fantôme mangé : 200, 400, 800 puis 1600 */
Uint64 ghost_move_time;     /* Moment du dernier déplacement des fantômes */
int ghost_step = 1;         /* Durée de ce déplacement, en millisecondes */
int corner_time;        /* Durée pendant laquelle ils se dirigent vers leurs coins, en millisecondes */
Uint64 start_time;      /* Moment où la partie a commencé */

int target_x, target_y; /* Position que le fantôme veut atteindre */
int dist[H][W];         /* Distance entre chaque case et la cible */

/* Tous les fantômes commencent dans la boîte et en sortent un par un. */
void start_ghosts(void)
{
    start_time = game_time;
    ghost_move_time = game_time;
    for (int i = 0; i < 4; i++) {
        ghost[i].pos.x = BOX_X - 1 + i;
        ghost[i].pos.y = BOX_Y;
        ghost[i].old = ghost[i].pos;
        ghost[i].dir = 0;
        ghost[i].wait = i * 10;
    }
}

/* ---- Recherche de chemin ---- */

/* Remplit dist : la cible vaut 0, les cases voisines valent 1,
 * puis 2, 3... Imagine une grille où 0 représente la cible,
 * puis pars de là. On répète jusqu'à ce qu'il n'y ait plus de changement. */
void find_path(void)
{
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++)
            dist[y][x] = 999;               /* 999 = case jamais atteinte */
    dist[target_y][target_x] = 0;

    bool changed = true;
    while (changed) {
        changed = false;
        for (int y = 1; y < H - 1; y++) {
            for (int x = 1; x < W - 1; x++) {
                if (map[y][x] == '#') continue;
                for (int d = 0; d < 4; d++) {
                    int next = dist[y + DY[d]][x + DX[d]] + 1;
                    if (next < dist[y][x]) {
                        dist[y][x] = next;
                        changed = true;
                    }
                }
            }
        }
    }
}

/* La cible doit être un couloir. Si elle se trouve en dehors
 * de la carte, on la ramène à l'intérieur. Ensuite, on utilise
 * des nombres impairs : ces cases ne sont jamais des murs. */
void set_target(int x, int y)
{
    if (x < 1) x = 1;
    if (y < 1) y = 1;
    if (x > W - 2) x = W - 2;
    if (y > H - 2) y = H - 2;
    if (x % 2 == 0) x++;
    if (y % 2 == 0) y++;
    target_x = x;
    target_y = y;
}

/* Chaque fantôme possède sa propre cible. */
void choose_target(int i)
{
    int corner_x[4] = { W - 2, 1, W - 2, 1 };
    int corner_y[4] = { 1, 1, H - 2, H - 2 };
    int far = SDL_abs(ghost[i].pos.x - pacman_pos.x) + SDL_abs(ghost[i].pos.y - pacman_pos.y);

    /* Toutes les 27 secondes, ils se dirigent momentanément vers leurs coins. */
    bool corner = (game_time - start_time) % 27000 < (Uint64)corner_time;

    target_x = pacman_pos.x;               /* 0, rouge : Pac-Man lui-même */
    target_y = pacman_pos.y;
    if (i == 1)                     /* 1, rose : 4 cases devant lui */
        set_target(pacman_pos.x + 4 * pacman_dir.x, pacman_pos.y + 4 * pacman_dir.y);
    if (i == 2)                     /* 2, orange : de l'autre côté du fantôme rouge */
        set_target(2 * (pacman_pos.x + 2 * pacman_dir.x) - ghost[0].pos.x, 2 * (pacman_pos.y + 2 * pacman_dir.y) - ghost[0].pos.y);
    if (corner || (i == 3 && far < 8))   /* 3, violet : s'enfuit lorsqu'il est proche */
        set_target(corner_x[i], corner_y[i]);
}

/* ---- Déplacement ---- */

/* Le fantôme i se trouve-t-il dans la boîte ou dans la porte ? */
bool in_box(int i)
{
    return SDL_abs(ghost[i].pos.x - BOX_X) <= 2 && (ghost[i].pos.y == BOX_Y || ghost[i].pos.y == BOX_Y - 1); 
}

void move_ghost(int i)
{
    ghost[i].old = ghost[i].pos;
    if (ghost[i].wait > 0) {
        ghost[i].wait--;
        return;
    }

    choose_target(i);
    if (in_box(i)) {                /* D'abord, il doit sortir de la boîte */
        target_x = BOX_X;
        target_y = BOX_Y - 2;
    }
    find_path();

    /* On examine les 4 directions et on choisit celle qui possède la plus petite distance. */
    int back = (ghost[i].dir + 2) % 4;
    int best = back;                /* Faire demi-tour uniquement s'il n'y a pas d'autre possibilité */
    int best_dist = 1000;
    for (int d = 0; d < 4; d++) {
        int x = ghost[i].pos.x + DX[d];
        int y = ghost[i].pos.y + DY[d];
        if (d == back || map[y][x] == '#') continue;
        if (map[y][x] == '-' && !in_box(i)) continue;   /* La porte sert uniquement à sortir */

        int distance = dist[y][x];
        if (has_power() && !in_box(i)) distance = SDL_rand(104);    /* En mode peur : déplacement aléatoire */
        if (distance < best_dist) {
            best_dist = distance;
            best = d;
        }
    }
    ghost[i].pos.x += DX[best];
    ghost[i].pos.y += DY[best];
    ghost[i].dir = best;
}

/* delay est le temps avant leur prochain déplacement. */
void move_all_ghosts(int delay)
{
    ghost_move_time = game_time;
    ghost_step = delay;
    for (int i = 0; i < ghost_count; i++) move_ghost(i);
}

float ghost_x(int i)
{
    return slide(ghost[i].old.x, ghost[i].pos.x, ghost_move_time, ghost_step);
}

float ghost_y(int i)
{
    return slide(ghost[i].old.y, ghost[i].pos.y, ghost_move_time, ghost_step);
}

/* Renvoie true si un fantôme attrape Pac-Man. Avec un bonus de puissance, Pac-Man le mange.
 * On compare les positions affichées : ils ne peuvent donc pas se croiser sans se toucher. */
bool ghost_touch(void)
{
    for (int i = 0; i < ghost_count; i++) {
        float far = SDL_fabsf(ghost_x(i) - pacman_x()) + SDL_fabsf(ghost_y(i) - pacman_y());
        if (far < 0.6f) {
            if (!has_power()) return true;
            score += ghost_points;
            show_points(pacman_pos.x, pacman_pos.y, ghost_points);
            ghost_points *= 2;
            sound_eat();
            ghost[i].pos.x = BOX_X;             /* Retour dans la boîte */
            ghost[i].pos.y = BOX_Y;
            ghost[i].old = ghost[i].pos;
            ghost[i].dir = 0;
            ghost[i].wait = 10;
        }
    }
    return false;
}

void draw_ghosts(void)
{
    int color[4][3] = { { 255, 50, 50 }, { 255, 150, 200 }, { 255, 150, 50 }, { 160, 110, 255 } };

    /* Les fantômes clignotent pendant les 2 dernières secondes du bonus. */
    bool blue = has_power();
    if (blue && power_end - game_time < 2000 && (game_time / 200) % 2 == 0) blue = false;

    for (int i = 0; i < ghost_count; i++) {
        if (blue)
            draw_tile(blue_img, ghost_x(i), ghost_y(i), 26, 100, 180, 255);
        else
            draw_tile(ghost_img[i], ghost_x(i), ghost_y(i), 26, color[i][0], color[i][1], color[i][2]);
    }
}
