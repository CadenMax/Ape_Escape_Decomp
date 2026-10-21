#include "ctx.h"

typedef struct Scratch {
    u8 pad0[0x54];
    s32 held;                           // 0x54 copy of Pad.held (0 or masked while input is blocked)
    s32 changed;                        // 0x58 copy of Pad.changed; held & changed = newly pressed
} Scratch;

#define SCRATCH ((Scratch *)0x1F800000)

extern s32 D_800EC2D4_playerMoveY;
extern void Player_TwoStepJumpBurst_8006C5EC(void);

// Player condition 38: R1/R2 pressed again while |D_800EC2D4_playerMoveY| (player +0x34) < 0x26,
// near the top of a jump; it then calls Player_TwoStepJumpBurst. Airborne 9 / 0xA / 0xC / 0xD go to 0x35 (53) with action 19 on it; a
// second R1 at the apex did exactly that in PCSX-Redux (9 -> 53 -> 54). The game's help text calls this
// the "2-step jump", done by pressing jump again in the air (PAL .bin 0x2A0733 / 0x2A075F).
s32 PlayerCond_TwoStepJumpPressed_8006573C(void) {
    s32 temp;

    if (((SCRATCH->held & SCRATCH->changed) & 0xA) != 0) {
        temp = D_800EC2D4_playerMoveY;
        if (temp < 0) {
            temp = -temp;
        }

        if (temp < 0x26) {
            Player_TwoStepJumpBurst_8006C5EC();
            return 1;
        }

        return 0;
    }

    return 0;
}
