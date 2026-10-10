#include "ctx.h"

// u8 lerp a + (b - a) * d / t, twin of main Snd_LerpU8_800A0BEC (src/main/unsorted/Snd_LerpU8_800A0BEC.c, kept as handwritten asm); steps the voice volume/pan slides (Snd_UpdateVoices) and the sequence fades (Snd_StepFades).
u8 Snd_LerpU8_801322CC(u8 a, u8 b, u8 t, u8 d) {
    return a + (b - a) * d / t;
}
