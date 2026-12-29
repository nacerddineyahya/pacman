#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "menu.h"
#include "maps.h"
#include "pacman.h"
#include "ghost.h"
#include "fruit.h"
#include "score.h"
#include "sound.h"
#include "integration.h"

Game screen = MENU; /* Ce qui est actuellement affiché */
Uint64 screen_time; /* Moment où cet écran est apparu */
Uint64 game_time;   /* Horloge du jeu : elle avance seulement pendant l'écran PLAY */
Uint64 pac_time, ghost_time;    /* Moment des prochains déplacements */
bool running = true;

int lives;          /* Vies restantes, celle en cours comprise */
int level;
int first_delay;    /* Vitesse des fantômes au niveau 1 */
int first_power;    /* Durée du bonus de puissance au niveau 1 */
int ghost_delay;    /* Délai en millisecondes entre deux déplacements des fantômes */
bool new_best;      /* La dernière partie est-elle un record ? */

void change_screen(Game next)
{
    screen = next;
    screen_time = SDL_GetTicks();
}

/* Replace tout le monde au départ, au début d'un niveau ou après une vie perdue. */
void start_round(void)
{
    start_pacman();
    start_ghosts();
    hide_fruit();
    pac_time = game_time;
    ghost_time = game_time;
    change_screen(READY);
}

/* À chaque niveau, les fantômes vont plus vite et le bonus dure moins longtemps.
 * Ils ne sont jamais plus rapides que Pac-Man. */
void start_level(void)
{
    ghost_delay = SDL_max(first_delay - 15 * (level - 1), PACMAN_DELAY + 10);
    power_length = SDL_max(first_power - 500 * (level - 1), 3000);
    make_map();             /* Une nouvelle carte aléatoire pour chaque niveau */
    start_fruit();
    start_round();
    sound_start();
}

/* Les arguments de start_game sont : le nombre de fantômes, la durée passée dans les coins, le délai entre les déplacements et la durée du bonus de puissance. Ces paramètres permettent de différencier les niveaux de difficulté. */
void start_game(int count, int corner, int delay, int power)
{
    ghost_count = count;
    corner_time = corner;
    first_delay = delay;
    first_power = power;
    score = 0;
    lives = 3;
    level = 1;
    start_level();
}

void start_choice(void)
{
    /* Nombre de fantômes, durée dans les coins, délai, durée du bonus de puissance */
    if (menu_choice == 0) start_game(3, 7000, 270, 8000); /* Facile */
    if (menu_choice == 1) start_game(4, 5000, 230, 7000); /* Difficile */
}

void press_menu_key(SDL_Scancode key)
{
    if (key == SDL_SCANCODE_ESCAPE) running = false;
    if (key == SDL_SCANCODE_UP || key == SDL_SCANCODE_W)   menu_choice = 0;
    if (key == SDL_SCANCODE_DOWN || key == SDL_SCANCODE_S) menu_choice = 1;
    if (key == SDL_SCANCODE_RETURN || key == SDL_SCANCODE_KP_ENTER) start_choice();
    if (key == SDL_SCANCODE_1 || key == SDL_SCANCODE_KP_1) { menu_choice = 0; start_choice(); }
    if (key == SDL_SCANCODE_2 || key == SDL_SCANCODE_KP_2) { menu_choice = 1; start_choice(); }
}

/* Un scancode est la position de la touche : W A S D donne donc Z Q S D sur un clavier français. */
void press_key(SDL_Scancode key)
{
    if (screen == MENU) {
        press_menu_key(key);
        return;
    }
    if (key == SDL_SCANCODE_ESCAPE) {
        if (screen != LOST) save_best(menu_choice, score);
        change_screen(MENU);
        return;
    }
    if (screen == LOST) {
        if (key == SDL_SCANCODE_RETURN || key == SDL_SCANCODE_KP_ENTER) start_choice();
        return;
    }
    if (key == SDL_SCANCODE_P || key == SDL_SCANCODE_SPACE) {
        if (screen == PLAY) change_screen(PAUSE);
        else if (screen == PAUSE) change_screen(PLAY);
    }
    if (key == SDL_SCANCODE_UP || key == SDL_SCANCODE_W)    { pacman_want_dir.x = 0;  pacman_want_dir.y = -1; }
    if (key == SDL_SCANCODE_DOWN || key == SDL_SCANCODE_S)  { pacman_want_dir.x = 0;  pacman_want_dir.y = 1;  }
    if (key == SDL_SCANCODE_LEFT || key == SDL_SCANCODE_A)  { pacman_want_dir.x = -1; pacman_want_dir.y = 0;  }
    if (key == SDL_SCANCODE_RIGHT || key == SDL_SCANCODE_D) { pacman_want_dir.x = 1;  pacman_want_dir.y = 0;  }
}

/* Gestion du clavier et de la fenêtre */
void read_events(void)
{
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            if (screen != MENU && screen != LOST) save_best(menu_choice, score);
            running = false;
        }
        /* Le jeu se met en pause si le joueur change de fenêtre. */
        if (event.type == SDL_EVENT_WINDOW_FOCUS_LOST && screen == PLAY) change_screen(PAUSE);

        if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
            if (event.key.key == SDLK_M) sound_on = !sound_on;
            else if (event.key.scancode == SDL_SCANCODE_F11)
                SDL_SetWindowFullscreen(window, !(SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN));
            else press_key(event.key.scancode);
        }
    }
}

/* Pac-Man perd une vie. */
void lose_life(void)
{
    lives--;
    sound_dead();
    change_screen(DEAD);
}

/* Fait avancer la partie. */
void play(void)
{
    if (game_time >= pac_time) {
        move_pacman();
        pac_time = game_time + PACMAN_DELAY;
        update_fruit(level);
        if (pellets == 0) {
            sound_won();
            change_screen(WON);
            return;
        }
    }
    if (game_time >= ghost_time) {
        int delay = ghost_delay;
        if (has_power()) delay *= 2;    /* En mode peur : deux fois plus lentement */
        move_all_ghosts(delay);
        ghost_time = game_time + delay;
    }
    if (ghost_touch()) lose_life();
}

/* Passe à la suite quand un écran temporaire est terminé. */
void update_screen(void)
{
    Uint64 time = SDL_GetTicks() - screen_time;

    if (screen == READY && time > 1500) change_screen(PLAY);
    if (screen == DEAD && time > 1500) {
        if (lives > 0) {
            start_round();
        } else {
            new_best = save_best(menu_choice, score);
            change_screen(LOST);
        }
    }
    if (screen == WON && time > 2000) {
        level++;
        start_level();
    }
}

/* Le bandeau du haut : score, niveau et vies */
void draw_top(void)
{
    char text[50];

    SDL_snprintf(text, sizeof(text), "SCORE %d", score);
    draw_text(12, 12, text);
    SDL_snprintf(text, sizeof(text), "NIVEAU %d", level);
    draw_text_center(12, 3, text);
    for (int i = 0; i < lives; i++)
        draw_image(pacman_img, SCREEN_W - 44 - 38 * i, 8, 32, 0);
}

/* Les messages affichés par-dessus la carte */
void draw_message(void)
{
    char text[50];

    if (screen == READY) {
        draw_panel(390, 100);
        draw_text_center(424, 4, "PRET ?");
    }
    if (screen == PAUSE) {
        draw_panel(370, 140);
        draw_text_center(396, 5, "PAUSE");
        draw_text_center(464, 2, "P ou Espace : continuer");
    }
    if (screen == WON) {
        draw_panel(390, 100);
        draw_text_center(424, 4, "NIVEAU TERMINE !");
    }
    if (screen == LOST) {
        draw_panel(320, 240);
        draw_text_center(346, 5, "PERDU !");
        SDL_snprintf(text, sizeof(text), "Score : %d", score);
        draw_text_center(410, 3, text);
        SDL_snprintf(text, sizeof(text), "Record : %d", best[menu_choice]);
        draw_text_center(450, 3, new_best ? "NOUVEAU RECORD !" : text);
        draw_text_center(516, 2, "Entree : rejouer   Echap : menu");
    }
}

/* Affichage du jeu */
void draw_screen(void)
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    if (screen == MENU) {
        draw_menu();
    } else {
        draw_top();
        draw_map();
        draw_fruit();
        if (screen == DEAD) draw_dead_pacman((SDL_GetTicks() - screen_time) / 1200.0f);
        else if (screen != LOST) draw_pacman();
        if (screen != DEAD && screen != LOST) draw_ghosts();
        draw_points();
        draw_message();
    }
    SDL_RenderPresent(renderer);
}

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    if (!SDL_Init(SDL_INIT_VIDEO) ||
        !SDL_CreateWindowAndRenderer("Pac-Man", SCREEN_W * 3 / 4, SCREEN_H * 3 / 4, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Pac-Man", SDL_GetError(), NULL);
        return 1;
    }
    SDL_SetRenderLogicalPresentation(renderer, SCREEN_W, SCREEN_H, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    SDL_SetRenderVSync(renderer, 1);
    load_images();
    init_sound();
    load_best();

    Uint64 last = SDL_GetTicks();
    while (running) {
        Uint64 now = SDL_GetTicks();        /* Temps en millisecondes */
        Uint64 elapsed = SDL_min(now - last, 50);   /* Évite un grand saut si l'ordinateur ralentit */
        last = now;

        read_events();
        if (screen == PLAY) {
            game_time += elapsed;
            play();
        }
        update_screen();
        draw_screen();
        SDL_Delay(5);
    }

    SDL_Quit();
    return 0;
}
