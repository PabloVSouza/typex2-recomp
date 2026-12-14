#pragma once
#include "../core.h"

typedef enum { DMUS_CLASS_DIRECTMUSIC, DMUS_CLASS_PERFORMANCE, DMUS_CLASS_LOADER } DMusicClass;
u32 x2_dmusic_create(DMusicClass cls);                /* guest object (CoCreateInstance) */
void x2_dmusic_mix(float *out, u32 frames, u32 rate); /* adds the music (x2_dsound_mix) */
