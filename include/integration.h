#ifndef INTEGRATION_H
#define INTEGRATION_H

#include <SDL3/SDL.h>

typedef enum {
    MENU,
    READY,      /* Petit temps d'attente avant de jouer */
    PLAY,
    PAUSE,
    DEAD,       /* Pac-Man vient d'être attrapé */
    WON,        /* Niveau terminé */
    LOST        /* Plus aucune vie */
} Game;

/* Horloge du jeu en millisecondes. Elle s'arrête pendant la pause. */
extern Uint64 game_time;

#endif
