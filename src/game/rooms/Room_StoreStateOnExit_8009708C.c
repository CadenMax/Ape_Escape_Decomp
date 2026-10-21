#include "ctx.h"
#include "game.h"

typedef struct Unk800DFEC0 {
    u8 states[0x18];                    // monkey state bytes of one room
} Unk800DFEC0;

extern Game D_800EC410_game;
extern Unk800DFEC0 D_800DFEC0_stageMonkeyStates[];
extern Unk800DFEC0 D_800DFFE0_timeAttackMonkeyStates[];
extern u8 D_800DF8E0_roomMonkeyStates[][8];
extern u8 D_800DFD70_specterLandMonkeysCaught;

extern s32 Stage_IsTimed_80097758(void);
extern void Monkeys_SaveStates_800334E8(void);
extern s32 Stage_FirstRoom_8009772C(s32);
extern void Mechanisms_SaveRoomStates_8005AE18(void);
extern void Mechanisms_WriteSaveProgress_8005B4A0(void);
extern void Items_StoreCollected_800848BC(void);
extern void Zako_SaveRoomKills_800509EC(void);

s32 Room_StoreStateOnExit_8009708C(s32 next) {
    s16 i;
    s16 j;
    s16 roomIdx;

    Mechanisms_SaveRoomStates_8005AE18();
    Mechanisms_WriteSaveProgress_8005B4A0();

    if (D_800EC410_game.room == 0x45 && D_800EC410_game.transitionReq.b == 6) {
        if (Stage_IsTimed_80097758() == 0) {
            D_800DFD70_specterLandMonkeysCaught = D_800EC410_game.monkeysCaught;
        }

        return 0;
    }

    Items_StoreCollected_800848BC();
    Zako_SaveRoomKills_800509EC();
    Monkeys_SaveStates_800334E8();
    roomIdx = D_800EC410_game.room - Stage_FirstRoom_8009772C(D_800EC410_game.stage);

    for (i = 0; i < 8; i++) {
        D_800DFEC0_stageMonkeyStates[roomIdx].states[i] = D_800EC410_game.savedMonkeyStates[i];
    }

    if (next == 0x45 && Stage_FirstRoom_8009772C(D_800EC410_game.stage) == D_800EC410_game.room && D_800EC410_game.transitionReq.b == 6) {
        if (Stage_IsTimed_80097758() != 0) {
            if (D_800EC410_game.stage == 0x1C) {
                for (j = 0; j < 8; j++) {
                    D_800DFFE0_timeAttackMonkeyStates[0].states[j] = D_800DFEC0_stageMonkeyStates[0].states[j];
                }
            } else if (D_800EC410_game.stage == 0x1B) {
                for (j = 0; j < 8; j++) {
                    D_800DFFE0_timeAttackMonkeyStates[1].states[j] = D_800DFEC0_stageMonkeyStates[0].states[j];
                    D_800DFFE0_timeAttackMonkeyStates[2].states[j] = D_800DFEC0_stageMonkeyStates[1].states[j];
                    D_800DFFE0_timeAttackMonkeyStates[3].states[j] = D_800DFEC0_stageMonkeyStates[2].states[j];
                    D_800DFFE0_timeAttackMonkeyStates[4].states[j] = D_800DFEC0_stageMonkeyStates[3].states[j];
                    D_800DFFE0_timeAttackMonkeyStates[5].states[j] = D_800DFEC0_stageMonkeyStates[4].states[j];
                }
            }
        } else {
            for (i = 0; i < D_800EC410_game.roomCount; i++) {
                for (j = 0; j < 8; j++) {
                    D_800DF8E0_roomMonkeyStates[Stage_FirstRoom_8009772C(D_800EC410_game.stage) + i][j] = D_800DFEC0_stageMonkeyStates[i].states[j];
                }
            }

            D_800DFD70_specterLandMonkeysCaught = D_800EC410_game.monkeysCaught;
        }
    }

    return 0;
}
