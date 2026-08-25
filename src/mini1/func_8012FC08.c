#include "ctx.h"

typedef struct UnkStruct8017EBB8 {
    u8 unk00[0xDA];
    u16 unkDA;
    u16 unkDC;
    u8 unkDE[0x42];
} UnkStruct8017EBB8;

extern UnkStruct8017EBB8 D_8017EBB8[];

void func_8012FC08(u32 arg0, u32 arg1) {
    UnkStruct8017EBB8 *p;
    u32 idx;

    p = D_8017EBB8;
    p += arg0 & 0xFF;
    idx = arg1 & 0xFF;
    if (idx < 0x10U) {
        p->unkDA |= 1 << idx;
        return;
    }
    p->unkDC |= 1 << (idx - 0x10);
}
