#ifndef MENU_H
#define MENU_H

#include <SDL3/SDL.h>

/* Dimensions de la carte */
#define W 27
#define H 27
#define TILE 32

#define BOX_X (W / 2)
#define BOX_Y (H / 2)

/* Fenêtre et moteur de rendu */
extern SDL_Window *window;
extern SDL_Renderer *renderer;

/* Images */
extern SDL_Texture *pacman_img;
extern SDL_Texture *ghost_img[4];
extern SDL_Texture *blue_img;
extern SDL_Texture *wall_img;
extern SDL_Texture *pellet_img;
extern SDL_Texture *power_img;
extern SDL_Texture *door_img;

extern int angle;

/* Fonctions */
void load_images(void);
void draw_tile(SDL_Texture *image, int x, int y,
               int size, int red, int green, int blue);
void draw_text(int x, int y, const char *text);
void draw_menu(void);

#endif