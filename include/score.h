#ifndef SCORE_H
#define SCORE_H

#include <stdbool.h>

extern int best[2];     /* Meilleur score : 0 = facile, 1 = difficile */

void load_best(void);
bool save_best(int difficulty, int points);
void show_points(int x, int y, int points);
void draw_points(void);

#endif
