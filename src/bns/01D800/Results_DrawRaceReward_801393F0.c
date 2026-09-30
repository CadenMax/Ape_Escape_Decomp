#include "ctx.h"
#include "game.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s8  unk14;
    s8  unk15;
    s16 unk16;
} Unk80139304;

extern Game D_800EC410_game;
extern s32 Save_RaceFlags_80096590(s32);
extern void Results_DrawEnvMapModel_80139304(s32, Unk80139304 *);

// First Buzz race win only: five copies of shared model 0xD spin in a row.
void Results_DrawRaceReward_801393F0(void) {
    Unk80139304 sp10;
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
        sp10.unk4 = (i * 0x100) - 0x200;
        sp10.unk6 = 0;
        sp10.unk8 = 0x500;
        sp10.unk15 = D_800EC410_game.frame + i * 8;
        Results_DrawEnvMapModel_80139304(0xD, &sp10);
    }
}
