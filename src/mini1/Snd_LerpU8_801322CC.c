#include "ctx.h"

// u8 lerp a + (b - a) * t / n, twin of main func_800A0BEC (0.98 op match); steps the SE volume/pan slides.
u8 Snd_LerpU8_801322CC(u8 a, u8 b, u8 t, u8 d) {
    return a + (b - a) * d / t;
}
