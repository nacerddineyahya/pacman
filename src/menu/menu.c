#include <SDL3/SDL.h>
#include "menu.h"
#include "embedded.h"
SDL_Window *window;
SDL_Renderer *renderer;     /* L'outil qui permet de dessiner dans la fenêtre */

/* Les images. Elles restent à NULL (aucune image) si le fichier PNG n'existe pas. */
SDL_Texture *pacman_img, *ghost_img[4], *blue_img, *wall_img, *pellet_img, *power_img, *door_img;
int angle = 0;              /* Pour faire pivoter l'image de Pac-Man */
/* Charge une image PNG */
SDL_Texture *load_image(const unsigned char *data, size_t size)
{
    SDL_Surface *surface = SDL_LoadPNG_IO(SDL_IOFromConstMem(data, size), true);
    SDL_Texture *image = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
    return image;
}

/* Utilise une fonction de SDL pour charger les sprites */
void load_images(void)
{
 pacman_img = load_image(pacman_png, pacman_png_size);
 ghost_img[0] = load_image(ghost_0_png, ghost_0_png_size);
 ghost_img[1] = load_image(ghost_1_png, ghost_1_png_size);
 ghost_img[2] = load_image(ghost_2_png, ghost_2_png_size);
 ghost_img[3] = load_image(ghost_3_png, ghost_3_png_size);
 blue_img = load_image(ghost_blue_png, ghost_blue_png_size);
 wall_img = load_image(wall_png, wall_png_size);
 pellet_img = load_image(pellet_png, pellet_png_size);
 power_img = load_image(power_png, power_png_size);
 door_img = load_image(door_png, door_png_size);
}

/* Si aucune image n'est disponible, dessine un carré coloré. */
void draw_tile(SDL_Texture *image, int x, int y, int size, int red, int green, int blue)
{
    if (image != NULL) {
        SDL_FRect tile = { x * TILE, y * TILE, TILE, TILE };
        SDL_RenderTextureRotated(renderer, image, NULL, &tile, angle, NULL, SDL_FLIP_NONE);
        return;
    }
    int space = (TILE - size) / 2;
    SDL_FRect square = { x * TILE + space, y * TILE + space, size, size };
    SDL_SetRenderDrawColor(renderer, red, green, blue, 255);
    SDL_RenderFillRect(renderer, &square);
}

/* Fonction permettant d'afficher du texte */
void draw_text(int x, int y, const char *text)
{
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_SetRenderScale(renderer, 3, 3);
    SDL_RenderDebugText(renderer, x / 3, y / 3, text);
    SDL_SetRenderScale(renderer, 1, 1);
}

/* Texte du menu */
void draw_menu(void)
{
    draw_text(W * TILE / 2 , 150, "PAC-MAN");
    draw_text(93, 280, "1 : easy");
    draw_text(93, 340, "2 : hard");
}

