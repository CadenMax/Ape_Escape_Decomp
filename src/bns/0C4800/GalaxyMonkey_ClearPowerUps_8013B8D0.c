#include "ctx.h"

typedef struct Unk8013FD30 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Unk8013FD30;

extern Unk8013FD30 D_8013FD30_powerUps[];

void GalaxyMonkey_ClearPowerUps_8013B8D0(void) {
    s32 i;

    for (i = 4; i >= 0; i--) {
        D_8013FD30_powerUps[i].unk6 = 0;
    }
}
