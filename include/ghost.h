#ifndef GHOST_H
#define GHOST_H

#include <stdbool.h>
#include <SDL3/SDL.h>
#include "menu.h"
#include "pacman.h"

typedef struct {
    Pos pos;
    int dir;
    int wait;
} Ghost;
extern Ghost ghost[4];

extern int ghost_count;
extern int corner_time;
extern Uint64 start_time;
extern int score;
extern int target_x, target_y;
extern int dist[H][W];

void start_ghosts(void);
void find_path(void);
void set_target(int x, int y);
void choose_target(int i);
bool in_box(int i);
void move_ghost(int i);
bool ghost_touch(void);
void draw_ghosts(void);


#endif