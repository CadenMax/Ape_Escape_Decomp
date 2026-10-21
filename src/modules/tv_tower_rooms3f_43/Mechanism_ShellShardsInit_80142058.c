#include "ctx.h"

typedef struct Unk80144858 {
    u8 unk0[10];
    u8 life;                            // frames left, 0 = free slot
    u8 unkB;
} Unk80144858;

extern Unk80144858 D_80144858_shellShards[];

s32 Mechanism_ShellShardsInit_80142058(void) {
    s32 i;

    for (i = 0x3F; i >= 0; i--) {
        D_80144858_shellShards[i].life = 0;
    }

    return 0;
}
