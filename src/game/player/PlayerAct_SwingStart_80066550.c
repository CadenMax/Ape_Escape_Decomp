#include "ctx.h"

extern void PlayerAct_AimRightStick_800661F8(void);
extern u16 D_800EC32E_playerAnimSpeed;

typedef struct {
    u8 unk00[0x62];
    u16 rightFlick;                     // 0x62 copy of Pad.rightFlick (flick bits 4 / 8 raised this frame)
} ScratchPad;

void PlayerAct_SwingStart_80066550(void) {
    volatile ScratchPad *sp = (volatile ScratchPad *)0x1F800000;
    PlayerAct_AimRightStick_800661F8();

    if (sp->rightFlick & 4) {
        D_800EC32E_playerAnimSpeed = 0x800;
    }
}
