#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "menu.h"
#include "maps.h"
#include "pacman.h"
#include "ghost.h"
#include "integration.h"

Game screen = MENU; /* Ce qui est actuellement affiché */
int ghost_delay;     /* Délai en millisecondes entre deux déplacements des fantômes */

/* Les arguments de start_game sont : le nombre de fantômes, la durée passée dans les coins, le délai entre les déplacements et la durée du bonus de puissance. Ces paramètres permettent de différencier les niveaux de difficulté. */
void start_game(int count, int corner, int delay, int power)
{
    ghost_count = count;
    corner_time = corner;
    ghost_delay = delay;
    power_length = power;
    make_map();             /* Une nouvelle carte aléatoire pour chaque partie */
    start_pacman();
    start_ghosts();
    screen = PLAY;
}

void press_key(SDL_Scancode key)
{
    if (key == SDL_SCANCODE_ESCAPE) screen = MENU;

    if (screen == MENU) {
        /* Nombre de fantômes, durée dans les coins, délai, durée du bonus de puissance */
        if (key == SDL_SCANCODE_1) start_game(3, 7000, 270, 8000); /* Facile */
        if (key == SDL_SCANCODE_2) start_game(4, 5000, 230, 7000); /* Difficile */
    }
    if (key == SDL_SCANCODE_UP)    { pacman_want_dir.x = 0;  pacman_want_dir.y = -1; }
    if (key == SDL_SCANCODE_DOWN)  { pacman_want_dir.x = 0;  pacman_want_dir.y = 1;  }
    if (key == SDL_SCANCODE_LEFT)  { pacman_want_dir.x = -1; pacman_want_dir.y = 0;  }
    if (key == SDL_SCANCODE_RIGHT) { pacman_want_dir.x = 1;  pacman_want_dir.y = 0;  }
}

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    bool running = true;
    Uint64 pac_time = 0, ghost_time = 0;    /* Moment des prochains déplacements */

    SDL_Init(SDL_INIT_VIDEO);
    SDL_CreateWindowAndRenderer("Pac-Man", W * 28, H * 28, SDL_WINDOW_RESIZABLE, &window, &renderer);
    SDL_SetRenderLogicalPresentation(renderer, W * TILE, H * TILE, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    load_images();

    while (running) {
        /* 1. Gestion du clavier et du bouton de fermeture */
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) running = false;
            if (event.type == SDL_EVENT_KEY_DOWN) press_key(event.key.scancode);
        }

        /* 2. Gestion des déplacements */
        Uint64 now = SDL_GetTicks();        /* Temps en millisecondes */
        if (screen == PLAY && now >= pac_time) 
        {
            move_pacman();
            pac_time = now + 150;
            if (pellets == 0) screen = WON;
            if (ghost_touch()) screen = LOST;
        }
        if (screen == PLAY && now >= ghost_time) 
        {
            for (int i = 0; i < ghost_count; i++) move_ghost(i);
            ghost_time = now + ghost_delay;
            if (has_power()) ghost_time += ghost_delay;     /* En mode peur : deux fois plus lentement */
            if (ghost_touch()) screen = LOST;
        }

        /* 3. Affichage du jeu */
        draw_ghosts();
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        if (screen == MENU) {
            draw_menu();
        } else {
            char text[50];
            draw_map();
            draw_pacman();
            draw_ghosts();
            SDL_snprintf(text, sizeof(text), "SCORE %d", score);
            draw_text(10, 8, text);
            if (screen == WON)  draw_text(350, 8, "GAGNE ! (Echap)");
            if (screen == LOST) draw_text(350, 8, "PERDU ! (Echap)");
        }
        SDL_RenderPresent(renderer);
        SDL_Delay(10);
    }

    SDL_Quit();
    return 0;
}
