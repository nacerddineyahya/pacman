#ifndef MENU_H
#define MENU_H

#include <SDL3/SDL.h>

/* Dimensions de la carte */
#define W 27
#define H 27
#define TILE 32
#define TOP 48                      /* Hauteur du bandeau au-dessus de la carte */

/* Dimensions de l'écran de jeu, en pixels */
#define SCREEN_W (W * TILE)
#define SCREEN_H (H * TILE + TOP)

#define BOX_X (W / 2)
#define BOX_Y (H / 2)

/* Fenêtre et moteur de rendu */
extern SDL_Window *window;
extern SDL_Renderer *renderer;

/* Images */
extern SDL_Texture *pacman_img;
extern SDL_Texture *pacman_closed_img;
extern SDL_Texture *ghost_img[4];
extern SDL_Texture *blue_img;
extern SDL_Texture *wall_img;
extern SDL_Texture *pellet_img;
extern SDL_Texture *power_img;
extern SDL_Texture *door_img;

extern int angle;
extern int menu_choice;             /* 0 = facile, 1 = difficile */

/* Fonctions */
void load_images(void);
void draw_image(SDL_Texture *image, float x, float y, float size, int rotation);
void draw_tile(SDL_Texture *image, float x, float y,
               int size, int red, int green, int blue);
void set_text_color(int red, int green, int blue);
void draw_text(float x, float y, const char *text);
void draw_text_size(float x, float y, int size, const char *text);
void draw_text_center(float y, int size, const char *text);
void draw_panel(float y, float height);
void draw_menu(void);

#endif
