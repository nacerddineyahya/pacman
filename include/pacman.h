#ifndef PACMAN_H
#define PACMAN_H

#include <stdbool.h>
#include <SDL3/SDL.h>

#define PACMAN_DELAY 150        /* Temps entre deux déplacements, en millisecondes */

typedef struct {
    int x;
    int y;
} Pos;

extern Pos pacman_pos;
extern Pos pacman_dir;
extern Pos pacman_want_dir;

extern int score;
extern int power_length;
extern Uint64 power_end;

void start_pacman(void);
void move_pacman(void);
bool has_power(void);
float slide(int from, int to, Uint64 start, int delay);
float pacman_x(void);
float pacman_y(void);
void draw_pacman(void);
void draw_dead_pacman(float progress);



#endif
