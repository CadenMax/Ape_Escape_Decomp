#include "ctx.h"

typedef struct UnkStruct800F5B80 {
    u8 pad0[0xDE];
    u16 unkDE;
    u16 unkE0;
    u8 padE2[0x120 - 0xE2];
} UnkStruct800F5B80;

extern UnkStruct800F5B80 D_800F5B80[];

void func_8009E5B8(u32 arg0, u32 arg1) {
    UnkStruct800F5B80 *p;
    u32 idx;

    p = D_800F5B80;
    p += arg0 & 0xFF;
    idx = arg1 & 0xFF;
    if (idx < 0x10U) {
        p->unkDE |= 1 << idx;
        return;
    }
    p->unkE0 |= 1 << (idx - 0x10);
}
