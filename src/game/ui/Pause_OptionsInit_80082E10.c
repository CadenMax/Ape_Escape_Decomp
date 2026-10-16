#include "ctx.h"

extern s32 D_800BF050_pauseOptions;
extern void Sound_GetVolume_8008658C(void *arg);

void Pause_OptionsInit_80082E10(void) {
    D_800BF050_pauseOptions = 0;
    Sound_GetVolume_8008658C((s8 *)&D_800BF050_pauseOptions + 4);
}
