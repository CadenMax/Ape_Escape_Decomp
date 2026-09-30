#include "ctx.h"

extern u16 D_800BCED4;
extern void Snd_SetMono_80133A6C(s32);

void Ski_ApplySoundMode_8011F464(void) {
    Snd_SetMono_80133A6C(((D_800BCED4 >> 1) ^ 1) & 1);
}
