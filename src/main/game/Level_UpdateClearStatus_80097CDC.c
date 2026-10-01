#include "ctx.h"
#include "game.h"

typedef struct Entry {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 pad5[0xB];
} Entry;

typedef struct Info {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
} Info;

extern Game D_800EC410_game;
extern u8 D_800DFD70_specterLandMonkeysCaught;
extern u8 D_800DFD58_levelMonkeysCaught[];
extern s32 Save_BestTime_80096694(s32);
extern u16 Level_MonkeyCount_800966CC(s32);
extern s32 Save_LevelStatus_80096660(s32);

s32 Level_UpdateClearStatus_80097CDC(void) {
    if (D_800EC410_game.gameMode != 0xB || D_800EC410_game.stageKind == 3) {
        return 0;
    }
    switch (D_800EC410_game.level) {
    case 0x11:
    case 0x16:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
        if (D_800EC410_game.monkeysCaught >= D_800EC410_game.monkeysToCatch) {
            D_800EC410_game.clearStatus = 2;
        } else {
            D_800EC410_game.clearStatus = 1;
        }
        break;
    case 0x1E:
        D_800EC410_game.clearStatus = 2;
        break;
    default:
        if (D_800EC410_game.monkeysCaught >= D_800EC410_game.monkeysToCatch) {
            D_800EC410_game.clearStatus = 1;
        }
        if (D_800EC410_game.monkeysCaught >= D_800EC410_game.levelMonkeys) {
            D_800EC410_game.clearStatus = 2;
        }
        break;
    }
    return 0;
}

s32 func_80097DEC(u32 idx, Info *out) {
    Entry *e;
    s32 i;
    Entry *q;

    if (idx >= 0x20) {
        return -1;
    }
    e = (Entry *)0x80102400;
    out->unk0 = Save_BestTime_80096694(idx);
    out->unk8 = Level_MonkeyCount_800966CC(idx);
    out->unkA = e[idx].unk4;
    out->unk6 = e[idx].unk2;
    out->unk10 = Save_LevelStatus_80096660(idx);
    if (idx - 0x18 < 6) {
        out->unkE = 0;
        for (i = 0x18; i < 0x1E; i++) {
            out->unkE += ((Entry *)0x80102400)[i].unk3;
        }
    } else {
        out->unkE = e[idx].unk3;
    }
    if (D_800EC410_game.gameMode == 0xB || D_800EC410_game.gameMode == 0x13) {
        out->unkC = D_800EC410_game.coins;
        out->unk4 = D_800EC410_game.monkeysCaught;
    } else {
        out->unkC = 0;
        if (idx - 0x18 < 6) {
            out->unk4 = D_800DFD70_specterLandMonkeysCaught;
        } else {
            out->unk4 = D_800DFD58_levelMonkeysCaught[idx];
        }
    }
    return 0;
}
