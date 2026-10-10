#include "ctx.h"

// Sound driver u8 lerp a + (b - a) * d / t. Twin of main Snd_LerpU8_800A0BEC (defined in src/main/unsorted/Snd_LerpU8_800A0BEC.c, kept as handwritten asm) and MINI1 Snd_LerpU8_801322CC. Snd_UpdateVoices and Snd_StepFades call it.
u8 Snd_LerpU8_801267AC(u8 a, u8 b, u8 t, u8 d) {
    return a + (b - a) * d / t;
}
