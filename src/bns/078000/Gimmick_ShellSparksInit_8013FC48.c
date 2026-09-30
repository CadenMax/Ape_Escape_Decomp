#include "ctx.h"

typedef struct Unk8014 {
    u8 unk0[10];
    u8 unkA;
    u8 unkB;
} Unk8014;

extern Unk8014 D_80141948[];

s32 Gimmick_ShellSparksInit_8013FC48(void) {
    s32 i;

    for (i = 0x3F; i >= 0; i--) {
        D_80141948[i].unkA = 0;
    }
    return 0;
}
