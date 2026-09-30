#include "ctx.h"

typedef struct {
    volatile u16 unk0;
    volatile u16 pad1;
    volatile u16 unk4;
    volatile u16 pad2;
    volatile u16 unk8;
    volatile u16 unkA;
    volatile u16 unkC;
} ScratchXZ;

// Player action 10: scratch 0x1F800008 = -(scratch 0x1F800000) (reverses the blocked-movement vector). Walk/run -> 0x26 on cond 21.
void PlayerAct_NegateScratchXZ_8006617C(void) {
    ScratchXZ *reg = (ScratchXZ *)0x1F800000;
    u16 v1 = reg->unk0;
    u16 a0 = reg->unk4;
    reg->unkA = 0;
    v1 = -v1;
    a0 = -a0;
    reg->unk8 = v1;
    reg->unkC = a0;
}
