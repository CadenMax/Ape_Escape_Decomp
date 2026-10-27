#include "ctx.h"
#include "ski.h"

void Ski_ApplySoundMode_8011F464(void) {
    Snd_SetMono_80133A6C(((D_8014040C_options >> 1) ^ 1) & 1);
}
