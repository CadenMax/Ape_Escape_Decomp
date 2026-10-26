// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_Snd_SetMono_80127F4C
#include "ctx.h"
#include "boxing.h"

// Declared as taking on as s32 (the definition takes s16): the shipped code in this file needs it.
void Snd_SetMono_80127F4C(s32 on);

extern s32 D_80135D04_options;

void Boxing_ApplySoundMode_8011218C(void) {
    Snd_SetMono_80127F4C((D_80135D04_options ^ 1) & 1);
}
