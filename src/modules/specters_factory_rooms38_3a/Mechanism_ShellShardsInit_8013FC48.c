#include "ctx.h"

typedef struct Unk8014 {
    u8 unk0[10];
    u8 life;                            // frames left; 0 = free slot
    u8 unkB;
} Unk8014;

extern Unk8014 D_80141948_shellShards[];

s32 Mechanism_ShellShardsInit_8013FC48(void) {
    s32 i;

    for (i = 0x3F; i >= 0; i--) {
        D_80141948_shellShards[i].life = 0;
    }

    return 0;
}
