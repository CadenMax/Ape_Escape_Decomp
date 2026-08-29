#include "ctx.h"

typedef struct PadState {
    char pad[0x158];
    /* 0x158 */ s32 unk158;
    char pad2[4];
    /* 0x160 */ s32 unk160;
} PadState;

extern s16 D_8013AF8E;
extern PadState D_800E53E0;

s32 func_8013A454(void) {
    if (D_8013AF8E != 1) {
        return 0;
    }
    return (D_800E53E0.unk160 & D_800E53E0.unk158 & 0x90) != 0;
}
