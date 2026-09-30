#include "ctx.h"

// Sound driver u8 lerp a + (b - a) * d / t. It is a twin of main func_800A0BEC, which is still unnamed (see docs/sound.md). Snd_UpdateVoices and Snd_StepFades call it.
u8 Snd_LerpU8_801267AC(u8 a, u8 b, u8 t, u8 d) {
    return a + (b - a) * d / t;
}
