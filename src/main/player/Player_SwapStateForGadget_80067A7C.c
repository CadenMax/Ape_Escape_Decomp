#include "ctx.h"

extern void Player_SetState_80064268(s32 arg0);
extern s32 PlayerCond_HoldsRadarPunchOrCar_800656F4(void);
extern u16 D_800EC2FE_playerState;

void Player_SwapStateForGadget_80067A7C(void) {
    if (PlayerCond_HoldsRadarPunchOrCar_800656F4()) {
        switch (D_800EC2FE_playerState) {
        case 0: Player_SetState_80064268(1); break;
        case 3: Player_SetState_80064268(4); break;
        case 5: Player_SetState_80064268(7); break;
        case 0x13: Player_SetState_80064268(0x14); break;
        }
    } else {
        switch (D_800EC2FE_playerState) {
        case 1: Player_SetState_80064268(0); break;
        case 4: Player_SetState_80064268(3); break;
        case 7: Player_SetState_80064268(5); break;
        case 0x14: Player_SetState_80064268(0x13); break;
        }
    }
}
