#include "ctx.h"

extern u16 D_8014040C_options;
extern void Snd_SetMono_80133A6C(s16 on);

void Ski_ApplySoundMode_8011F464(void) {
    Snd_SetMono_80133A6C(((D_8014040C_options >> 1) ^ 1) & 1);
}
