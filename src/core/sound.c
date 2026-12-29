/* sound.c - Les sons sont calculés par le programme, il n'y a aucun fichier audio. */
#include <SDL3/SDL.h>
#include "sound.h"

#define RATE 44100              /* Nombre d'échantillons par seconde */
#define MAX_SAMPLES (RATE / 2)  /* Une note dure au maximum une demi-seconde */
#define VOLUME 0.06f

static SDL_AudioStream *stream;     /* Reste à NULL si l'ordinateur n'a pas de son */
bool sound_on = true;

void init_sound(void)
{
    SDL_AudioSpec spec = { SDL_AUDIO_F32, 1, RATE };

    if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) return;
    stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);
    if (stream != NULL) SDL_ResumeAudioStreamDevice(stream);
}

/* Ajoute une note qui glisse de la fréquence from à la fréquence to. */
static void add_note(int from, int to, int ms)
{
    static float samples[MAX_SAMPLES];
    int count = RATE * ms / 1000;
    float wave = 0;             /* Position dans l'onde, entre 0 et 1 */

    if (stream == NULL || !sound_on) return;
    if (count > MAX_SAMPLES) count = MAX_SAMPLES;

    for (int i = 0; i < count; i++) {
        float progress = (float)i / count;
        wave += (from + (to - from) * progress) / RATE;
        if (wave >= 1) wave -= 1;
        samples[i] = (wave < 0.5f) ? VOLUME : -VOLUME;
        samples[i] *= 1 - progress;     /* Le son diminue jusqu'à la fin de la note */
    }
    SDL_PutAudioStreamData(stream, samples, count * (int)sizeof(float));
}

/* Coupe le son en cours pour en jouer un plus important. */
static void stop_sound(void)
{
    if (stream != NULL) SDL_ClearAudioStream(stream);
}

void sound_pellet(void)
{
    /* Ce son est très fréquent : il ne doit pas couper les autres. */
    if (stream != NULL && SDL_GetAudioStreamQueued(stream) > 0) return;
    add_note(300, 600, 50);
}

void sound_power(void)
{
    stop_sound();
    add_note(200, 500, 120);
    add_note(300, 700, 120);
}

void sound_eat(void)
{
    stop_sound();
    add_note(400, 1400, 200);
}

void sound_dead(void)
{
    stop_sound();
    add_note(700, 400, 300);
    add_note(500, 250, 300);
    add_note(300, 80, 400);
}

void sound_start(void)
{
    stop_sound();
    add_note(262, 262, 150);
    add_note(330, 330, 150);
    add_note(392, 392, 150);
    add_note(523, 523, 300);
}

void sound_won(void)
{
    stop_sound();
    add_note(523, 523, 120);
    add_note(659, 659, 120);
    add_note(784, 784, 120);
    add_note(1047, 1047, 400);
}
