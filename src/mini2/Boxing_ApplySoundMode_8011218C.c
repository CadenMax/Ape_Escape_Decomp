#include "ctx.h"

extern s32 D_800BCE00;
extern void Snd_SetMono_80127F4C(s32);

void Boxing_ApplySoundMode_8011218C(void) {
    Snd_SetMono_80127F4C((D_800BCE00 ^ 1) & 1);
}
