#include "ctx.h"
#include "game.h"

extern Game D_800EC410;
extern s16 D_800B38A4;
extern s16 D_800B38A6;
extern s32 Stage_IsTimed_80097758(void);
extern void Cd_PlayXA_80011F6C(s32);

s32 Transition_StageStartInit_80095028(void) {
    D_800B38A6 = 0x5A;
    if (Stage_IsTimed_80097758() == 0) {
        D_800EC410.freezeFlags = 0;
        D_800B38A4 = 0;
    } else if (D_800EC410.stageKind != 3) {
        D_800EC410.freezeFlags = 0;
        D_800B38A4 = 2;
    } else {
        D_800B38A4 = 1;
    }
    if ((D_800EC410.level != 0x1F) && (D_800EC410.room != 0x4E) &&
        (D_800EC410.room != 0x56) && (D_800EC410.level != 0x21)) {
        Cd_PlayXA_80011F6C((D_800EC410.frame % 5) + 4);
    }
    return 0;
}
