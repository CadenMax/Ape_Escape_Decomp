#include "ctx.h"
#include "boxing.h"

extern s32 D_80135D04_options;

void Boxing_ApplySoundMode_8011218C(void) {
    // Called through a cast where the bytes need it: it passes s32 where the function takes s16.
    ((void (*)(s32))Snd_SetMono_80127F4C)((D_80135D04_options ^ 1) & 1);
}
