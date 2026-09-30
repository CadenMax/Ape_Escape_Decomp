#include "ctx.h"

typedef struct Unk80144858 {
    u8 unk0[10];
    u8 unkA;
    u8 unkB;
} Unk80144858;

extern Unk80144858 D_80144858[];

s32 Gimmick_ShellSparksInit_80142058(void) {
    s32 i;

    for (i = 0x3F; i >= 0; i--) {
        D_80144858[i].unkA = 0;
    }
    return 0;
}
