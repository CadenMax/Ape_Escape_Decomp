#include "ctx.h"
#include "game.h"

typedef struct Unk800DFEC0 {
    u8 states[0x18];                    // bytes 0-7 = a room's monkey states (from Game.savedMonkeyStates, copied to D_800DF8E0_roomMonkeyStates); bytes 8-0x17 unused here
} Unk800DFEC0;

extern Game D_800EC410_game;
extern Unk800DFEC0 D_800DFEC0_stageMonkeyStates[];
extern u8 D_800DF8E0_roomMonkeyStates[][8];
extern u8 D_800DFD58_stageMonkeysCaught[];
extern u8 D_800DFD70_specterLandMonkeysCaught;

extern s32 Stage_IsTimed_80097758(void);
extern void Monkeys_SaveStates_800334E8(void);
extern s32 Stage_FirstRoom_8009772C(s32);

s32 Stage_StoreProgress_80096EEC(void) {
    s32 i;
    s32 j;
    s32 idx;

    if (Stage_IsTimed_80097758() != 0) {
        return 0;
    }

    Monkeys_SaveStates_800334E8();
    idx = D_800EC410_game.room - Stage_FirstRoom_8009772C(D_800EC410_game.stage);

    for (i = 0; i < 8; i++) {
        D_800DFEC0_stageMonkeyStates[idx].states[i] = D_800EC410_game.savedMonkeyStates[i];
    }

    for (i = 0; i < D_800EC410_game.roomCount; i++) {
        for (j = 0; j < 8; j++) {
            D_800DF8E0_roomMonkeyStates[Stage_FirstRoom_8009772C(D_800EC410_game.stage) + i][j] = D_800DFEC0_stageMonkeyStates[i].states[j];
        }
    }

    if (D_800EC410_game.stage >= 0x18 && D_800EC410_game.stage < 0x1E) {
        D_800DFD70_specterLandMonkeysCaught = D_800EC410_game.monkeysCaught;
    } else {
        D_800DFD58_stageMonkeysCaught[D_800EC410_game.stage] = D_800EC410_game.monkeysCaught;
    }

    return 0;
}
