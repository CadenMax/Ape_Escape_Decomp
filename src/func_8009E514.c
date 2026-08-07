#include "ctx.h"

typedef struct UnkStruct800F5B80 {
    u8 pad[0xDA];
    u16 unkDA;
    u16 unkDC;
    u8 pad2[0x120 - 0xDE];
} UnkStruct800F5B80;

extern UnkStruct800F5B80 D_800F5B80[];

void func_8009E514(u32 arg0, u32 arg1) {
    UnkStruct800F5B80 *p;
    u32 idx;

    p = D_800F5B80;
    p += arg0 & 0xFF;
    idx = arg1 & 0xFF;
    if (idx < 0x10U) {
        p->unkDA |= 1 << idx;
        return;
    }
    p->unkDC |= 1 << (idx - 0x10);
}
