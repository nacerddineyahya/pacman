#include <SDL3/SDL.h>
#include "menu.h"
#include "embedded.h"
#include "score.h"
#include "sound.h"

SDL_Window *window;
SDL_Renderer *renderer;     /* L'outil qui permet de dessiner dans la fenêtre */

/* Les images. Elles restent à NULL (aucune image) si le chargement échoue. */
SDL_Texture *pacman_img, *pacman_closed_img, *ghost_img[4], *blue_img, *wall_img, *pellet_img, *power_img, *door_img;
int angle = 0;              /* Pour faire pivoter l'image de Pac-Man */
int menu_choice = 0;

static SDL_Color text_color = { 255, 255, 255, 255 };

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
    pacman_closed_img = load_image(pacman_closed_png, pacman_closed_png_size);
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

/* Dessine une image n'importe où sur l'écran. x et y sont en pixels. */
void draw_image(SDL_Texture *image, float x, float y, float size, int rotation)
{
    SDL_FRect place = { x, y, size, size };
    if (rotation == 0) SDL_RenderTexture(renderer, image, NULL, &place);
    else SDL_RenderTextureRotated(renderer, image, NULL, &place, rotation, NULL, SDL_FLIP_NONE);
}

/* Dessine une case de la carte. x et y sont en cases : 2.5 est entre la case 2 et la case 3.
 * Si aucune image n'est disponible, dessine un carré coloré. */
void draw_tile(SDL_Texture *image, float x, float y, int size, int red, int green, int blue)
{
    if (image != NULL) {
        draw_image(image, x * TILE, y * TILE + TOP, TILE, angle);
        return;
    }
    int space = (TILE - size) / 2;
    SDL_FRect square = { x * TILE + space, y * TILE + TOP + space, size, size };
    SDL_SetRenderDrawColor(renderer, red, green, blue, 255);
    SDL_RenderFillRect(renderer, &square);
}

/* Choisit la couleur des prochains textes. */
void set_text_color(int red, int green, int blue)
{
    text_color.r = red;
    text_color.g = green;
    text_color.b = blue;
}

/* Affiche du texte. Une lettre fait 8 x size pixels. */
void draw_text_size(float x, float y, int size, const char *text)
{
    SDL_SetRenderDrawColor(renderer, text_color.r, text_color.g, text_color.b, 255);
    SDL_SetRenderScale(renderer, size, size);
    SDL_RenderDebugText(renderer, x / size, y / size, text);
    SDL_SetRenderScale(renderer, 1, 1);
}

/* Fonction permettant d'afficher du texte */
void draw_text(float x, float y, const char *text)
{
    draw_text_size(x, y, 3, text);
}

/* Affiche du texte au milieu de l'écran. */
void draw_text_center(float y, int size, const char *text)
{
    int width = (int)SDL_strlen(text) * 8 * size;
    draw_text_size((SCREEN_W - width) / 2, y, size, text);
}

/* Un cadre noir au milieu de l'écran, pour que le texte soit lisible sur la carte. */
void draw_panel(float y, float height)
{
    SDL_FRect panel = { 132, y, SCREEN_W - 264, height };
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderFillRect(renderer, &panel);
    SDL_SetRenderDrawColor(renderer, 80, 110, 255, 255);
    SDL_RenderRect(renderer, &panel);
}

/* Pac-Man traverse le menu, suivi par les quatre fantômes. */
static void draw_parade(float y)
{
    Uint64 time = SDL_GetTicks();
    float x = (float)((time / 5) % (SCREEN_W + 400));

    draw_image((time / 120) % 2 ? pacman_img : pacman_closed_img, x - 64, y, 56, 0);
    for (int i = 0; i < 4; i++)
        draw_image(ghost_img[i], x - 160 - 64 * i, y, 56, 0);
}

/* Texte du menu */
void draw_menu(void)
{
    char text[60];
    const char *names[2] = { "1  FACILE   ", "2  DIFFICILE" };

    set_text_color(255, 220, 0);
    draw_text_center(150, 10, "PAC-MAN");
    draw_parade(280);

    for (int i = 0; i < 2; i++) {
        float y = 420 + 60 * i;
        if (i == menu_choice) set_text_color(255, 220, 0);
        else set_text_color(255, 255, 255);
        draw_text_center(y, 4, names[i]);
        if (i == menu_choice) draw_image(pacman_img, 180, y - 6, 44, 0);
    }

    SDL_snprintf(text, sizeof(text), "Records : facile %d - difficile %d", best[0], best[1]);
    set_text_color(255, 150, 200);
    draw_text_center(580, 2, text);
    set_text_color(170, 185, 255);

    draw_text_center(680, 2, "Entree : jouer        Fleches ou ZQSD : bouger");
    draw_text_center(720, 2, "P ou Espace : pause   Echap : menu / quitter  ");
    draw_text_center(760, 2, sound_on ? "M : couper le son     F11 : plein ecran       "
                                      : "M : remettre le son   F11 : plein ecran       ");
    set_text_color(255, 255, 255);
}
