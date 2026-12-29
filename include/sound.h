#ifndef SOUND_H
#define SOUND_H

#include <stdbool.h>

extern bool sound_on;

void init_sound(void);
void sound_pellet(void);
void sound_power(void);
void sound_eat(void);
void sound_dead(void);
void sound_start(void);
void sound_won(void);

#endif
