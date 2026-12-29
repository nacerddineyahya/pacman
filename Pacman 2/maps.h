#ifndef MAPS_H
#define MAPS_H

#include <stdbool.h>
#include "menu.h"

extern char map[H][W];
extern int pellets;

extern int DX[4];
extern int DY[4];

bool is_free(int x, int y);
void make_map(void);
void draw_map(void);

#endif