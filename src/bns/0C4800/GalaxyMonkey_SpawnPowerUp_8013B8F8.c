#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} SoundSlot;

extern SoundSlot D_8013FD30[5];

void GalaxyMonkey_SpawnPowerUp_8013B8F8(s16 arg0, s16 *arg1, s16 *arg2) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_8013FD30[i].unk6 == 0) {
            D_8013FD30[i].unk6 = arg0;
            D_8013FD30[i].unk0 = arg1[0];
            D_8013FD30[i].unk2 = arg1[2];
            D_8013FD30[i].unk4 = 0xA40;
            D_8013FD30[i].unk8 = -arg2[0];
            D_8013FD30[i].unkA = -arg2[1];
            return;
        }
    }
}
