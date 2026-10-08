#include "ctx.h"
#include "game.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 x;                              // draw position x
    s16 y;                              // draw position y
    s16 z;                              // draw position z
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s8  unk14;
    s8  rotY;                           // Y rotation (angle >> 6; << 6 into Matrix_RotateY_80014770)
    s16 unk16;
} Unk80139304;

extern Game D_800EC410_game;
extern s32 Save_RaceFlags_80096590(s32);
extern void Results_DrawEnvMapModel_80139304(s32, Unk80139304 *);

// Five copies of shared model 0xD spin in a row. In rooms 0x13 and 0x24 only once
// race flags 0x18 are both set; in any other room always.
void Results_DrawRaceReward_801393F0(void) {
    Unk80139304 obj;
    s32 i;

    switch (D_800EC410_game.room) {
    case 0x13:
        if ((Save_RaceFlags_80096590(0x13) & 0x18) != 0x18) {
            return;
        }
        break;
    case 0x24:
        if ((Save_RaceFlags_80096590(0x24) & 0x18) != 0x18) {
            return;
        }
        break;
    }

    for (i = 0; i < 5; i++) {
        obj.x = (i * 0x100) - 0x200;
        obj.y = 0;
        obj.z = 0x500;
        obj.rotY = D_800EC410_game.frame + i * 8;
        Results_DrawEnvMapModel_80139304(0xD, &obj);
    }
}
