#include "ctx.h"
#include "player.h"
#include "monkey.h"
#include "game.h"

extern Game D_800EC410_game;
extern Monkey *D_800E55B0_nearMonkeys[4];
extern Monkey *D_800B4DC8_curMonkey;
extern Player D_800EC2A0_player;
extern u8 D_800F5B04_rcCarPosX[];
extern void *D_800B4DB8_monkeyTarget;
extern s8 D_800B4DC4_monkeyTargetIsRcCar;
extern u32 D_800AEC40_monkeyClock;
extern s16 D_800AEC46_aliveMonkeys;

extern s32 Vec_Distance_800346A4(VECTOR *, VECTOR *);
extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern void Monkey_NextGoal_8003ADBC(void);
extern void Monkey_SpreadGoalField_8004088C(void);
extern void Monkey_UpdateTargetInfo_80039B50(void);
extern void Monkey_Think_800412D0(void);

// Runs Monkey_Think for each monkey in D_800E55B0_nearMonkeys while the room
// has monkeys (D_800EC410_game+0x818C > 0). Called by Monkeys_Update.
s32 Monkeys_ThinkNear_800424F4(void) {
    s16 i;
    s32 d;

    if (D_800EC410_game.totalMonkeys > 0) {
        for (i = 0; i < 4; i++) {
            D_800B4DC8_curMonkey = D_800E55B0_nearMonkeys[i];

            if (D_800EC2A0_player.heldGadget == 7 &&
                (d = Vec_Distance_800346A4((VECTOR *)&D_800B4DC8_curMonkey->posX, (VECTOR *)&D_800EC2A0_player.posX),
                 Vec_Distance_800346A4((VECTOR *)&D_800B4DC8_curMonkey->posX, (VECTOR *)D_800F5B04_rcCarPosX) < d)) {
                D_800B4DC4_monkeyTargetIsRcCar = 1;
                D_800B4DB8_monkeyTarget = D_800F5B04_rcCarPosX - 0x24;
            } else {
                D_800B4DC4_monkeyTargetIsRcCar = 0;
                D_800B4DB8_monkeyTarget = &D_800EC2A0_player;
            }

            if (D_800B4DC8_curMonkey != 0 && D_800B4DC8_curMonkey->state != 2) {
                if ((u16)D_800B4DC8_curMonkey->goalAge > 0xA8C) {
                    Monkey_NextGoal_8003ADBC();
                } else if (D_800AEC40_monkeyClock % D_800AEC46_aliveMonkeys == D_800B4DC8_curMonkey->nearSlot % D_800AEC46_aliveMonkeys && Monkey_StageKind368OrRoom46_80033A0C() == 0) {
                    Monkey_SpreadGoalField_8004088C();
                }

                Monkey_UpdateTargetInfo_80039B50();
                Monkey_Think_800412D0();
            }
        }
    }
}
