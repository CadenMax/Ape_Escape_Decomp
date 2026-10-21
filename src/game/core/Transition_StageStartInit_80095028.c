#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern s16 D_800B38A4_stageStartState;
extern s16 D_800B38A6_stageStartTimer;
extern s32 Stage_IsTimed_80097758(void);
extern void Cd_PlayXA_80011F6C(s32);

s32 Transition_StageStartInit_80095028(void) {
    D_800B38A6_stageStartTimer = 0x5A;

    if (Stage_IsTimed_80097758() == 0) {
        D_800EC410_game.freezeFlags = 0;
        D_800B38A4_stageStartState = 0;
    } else if (D_800EC410_game.stageKind != 3) {
        D_800EC410_game.freezeFlags = 0;
        D_800B38A4_stageStartState = 2;
    } else {
        D_800B38A4_stageStartState = 1;
    }

    if ((D_800EC410_game.stage != 0x1F) && (D_800EC410_game.room != 0x4E) &&
        (D_800EC410_game.room != 0x56) && (D_800EC410_game.stage != 0x21)) {
        Cd_PlayXA_80011F6C((D_800EC410_game.frame % 5) + 4);
    }

    return 0;
}
