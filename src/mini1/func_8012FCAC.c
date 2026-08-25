#include "ctx.h"

typedef struct UnkStruct8017EBB8 {
    u8 pad0[0xDA];
    u16 unkDA;
    u16 unkDC;
    u16 unkDE;
    u16 unkE0;
    u8 padE2[0x120 - 0xE2];
} UnkStruct8017EBB8;

extern UnkStruct8017EBB8 D_8017EBB8[];

void func_8012FCAC(u32 arg0, u32 arg1) {
    UnkStruct8017EBB8 *p;
    u32 idx;

    p = D_8017EBB8;
    p += arg0 & 0xFF;
    idx = arg1 & 0xFF;
    if (idx < 0x10U) {
        p->unkDE |= 1 << idx;
        return;
    }
    p->unkE0 |= 1 << (idx - 0x10);
}
