#ifndef PACMAN_H
#define PACMAN_H

#include <stdbool.h>
#include <SDL3/SDL.h>

typedef struct {
    int x;
    int y;
} Pos;

extern Pos pacman_pos;
extern Pos pacman_dir;
extern Pos pacman_want_dir;

extern int power_length;
extern Uint64 power_end;

void start_pacman(void);
void move_pacman(void);
bool has_power(void);
void draw_pacman(void);



#endif