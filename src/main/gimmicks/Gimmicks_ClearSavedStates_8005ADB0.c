#include "ctx.h"
#include "game.h"

typedef struct Struct800B90F0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8  unk6[0x18];
} Struct800B90F0;

extern Struct800B90F0 D_800B90F0_gimmickSaves[0x40];
extern Game D_800EC410_game;
extern s16 D_800AFB00_slideZFlag;
extern s16 D_800AFB02_barrierFlag;
extern s16 D_800AFB04_poweredRideFlag;

s32 Gimmicks_ClearSavedStates_8005ADB0(void) {
    s32 i;

    for (i = 0; i < 0x40; i++) {
        D_800B90F0_gimmickSaves[i].unk0 = -1;
        D_800B90F0_gimmickSaves[i].unk2 = -1;
        D_800B90F0_gimmickSaves[i].unk4 = -1;
    }
    if (D_800EC410_game.exitReason.b != 2) {
        D_800AFB00_slideZFlag = 0;
        D_800AFB02_barrierFlag = 0;
        D_800AFB04_poweredRideFlag = 0;
    }
    return 0;
}
