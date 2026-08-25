#include "ctx.h"

typedef struct UnkStruct80170F00 {
    u8 unk00[0x14];
    u16 unk14;
    u16 unk16;
} UnkStruct80170F00;

extern UnkStruct80170F00 D_80170F00;

void func_80124144(s32 arg0, u32 arg1) {
    UnkStruct80170F00 *p;
    u32 idx;

    p = &D_80170F00;
    idx = arg1 & 0xFF;
    if (idx < 0x10U) {
        p->unk14 |= 1 << idx;
        return;
    }
    p->unk16 |= 1 << (idx - 0x10);
}
