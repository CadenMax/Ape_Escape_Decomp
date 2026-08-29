#include "ctx.h"

typedef struct {
    s16 unk000[222];
    s16 unk1BC;
    s16 unk1BE;
} UnkStruct_800E53E0;

extern UnkStruct_800E53E0 D_800E53E0;

s32 func_8013D770(void) {
    if ((D_800E53E0.unk1BC >= 0x641) || (D_800E53E0.unk1BE >= 0x641)) {
        return 1;
    }
    return 0;
}
