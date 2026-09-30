#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} SoundSlot;

extern SoundSlot D_8013FD30_powerUps[5];

void GalaxyMonkey_SpawnPowerUp_8013B8F8(s16 kind, s16 *pos, s16 *vel) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_8013FD30_powerUps[i].unk6 == 0) {
            D_8013FD30_powerUps[i].unk6 = kind;
            D_8013FD30_powerUps[i].unk0 = pos[0];
            D_8013FD30_powerUps[i].unk2 = pos[2];
            D_8013FD30_powerUps[i].unk4 = 0xA40;
            D_8013FD30_powerUps[i].unk8 = -vel[0];
            D_8013FD30_powerUps[i].unkA = -vel[1];
            return;
        }
    }
}
