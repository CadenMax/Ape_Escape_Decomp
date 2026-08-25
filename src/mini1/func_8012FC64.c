#include "ctx.h"

typedef struct UnkStruct801806C0 {
    u8 unk00[0x14];
    u16 unk14;
    u16 unk16;
} UnkStruct801806C0;

extern UnkStruct801806C0 D_801806C0;

void func_8012FC64(s32 arg0, u32 arg1) {
    UnkStruct801806C0 *p;
    u32 idx;

    p = &D_801806C0;
    idx = arg1 & 0xFF;
    if (idx < 0x10U) {
        p->unk14 |= 1 << idx;
        return;
    }
    p->unk16 |= 1 << (idx - 0x10);
}
