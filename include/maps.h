#ifndef MAPS_H
#define MAPS_H

#include <stdbool.h>
#include "menu.h"

#define START_Y (BOX_Y + 4)     /* Ligne de départ de Pac-Man */

extern char map[H][W];
extern int pellets;

extern int DX[4];
extern int DY[4];

bool is_free(int x, int y);
void make_map(void);
void draw_map(void);

#endif