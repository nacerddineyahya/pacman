/* score.c - Meilleurs scores et points affichés pendant la partie. */
#include <stdio.h>
#include <SDL3/SDL.h>
#include "score.h"
#include "menu.h"
#include "integration.h"

int best[2] = { 0, 0 };

static int points_x, points_y;      /* Case où les points sont affichés */
static int points_value;
static Uint64 points_end;           /* Moment où ils disparaissent */

/* Ouvre le fichier des scores, rangé dans le dossier personnel du joueur. */
static FILE *open_file(const char *mode)
{
    char path[1024];
    char *folder = SDL_GetPrefPath("pacman", "pacman");

    if (folder == NULL) return NULL;
    SDL_snprintf(path, sizeof(path), "%sscores.txt", folder);
    SDL_free(folder);
    return fopen(path, mode);
}

void load_best(void)
{
    int easy, hard;
    FILE *file = open_file("r");

    if (file == NULL) return;       /* Première partie : le fichier n'existe pas encore */
    if (fscanf(file, "%d %d", &easy, &hard) == 2 && easy >= 0 && hard >= 0) {
        best[0] = easy;
        best[1] = hard;
    }
    fclose(file);
}

/* Renvoie true si le score est un nouveau record. */
bool save_best(int difficulty, int points)
{
    if (points <= best[difficulty]) return false;
    best[difficulty] = points;

    FILE *file = open_file("w");
    if (file != NULL) {
        fprintf(file, "%d %d\n", best[0], best[1]);
        fclose(file);
    }
    return true;
}

/* Affiche les points gagnés sur la carte pendant un court instant. */
void show_points(int x, int y, int points)
{
    points_x = x;
    points_y = y;
    points_value = points;
    points_end = game_time + 800;
}

void draw_points(void)
{
    char text[20];

    if (game_time >= points_end) return;
    SDL_snprintf(text, sizeof(text), "%d", points_value);
    draw_text_size(points_x * TILE - 8, points_y * TILE + TOP + 8, 2, text);
}
