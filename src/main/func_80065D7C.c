#include "ctx.h"

typedef struct Unk800EC2A0 {
    char unk0[0x124];
    s32 unk124;
} Unk800EC2A0;

extern int (*D_800B03DC)(void);
extern s32 D_800EC0DC_jump2;
extern Unk800EC2A0 D_800EC2A0_player;

// Player action 2 (jump take-off -> airborne): adds jump2 to the vertical
// velocity if condition 25 (D_800B03DC = PlayerCond_JumpHeld: R1/R2 still held)
// holds, so holding jump gives a higher jump.
void func_80065D7C(void) {
    if (D_800B03DC() != 0) {
        D_800EC2A0_player.unk124 += D_800EC0DC_jump2 << 7;
    }
}
