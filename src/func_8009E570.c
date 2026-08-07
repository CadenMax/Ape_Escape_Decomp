#include "ctx.h"

typedef struct {
    u8 unk0[0x14];
    u16 unk14;
    u16 unk16;
} UnkStruct800F7680;

extern UnkStruct800F7680 D_800F7680;

void func_8009E570(s32 arg0, u32 arg1) {
    UnkStruct800F7680 *p;
    u32 idx;

    p = &D_800F7680;
    idx = arg1 & 0xFF;
    if (idx < 0x10U) {
        p->unk14 |= 1 << idx;
        return;
    }
    p->unk16 |= 1 << (idx - 0x10);
}
