#include "ctx.h"

typedef struct UnkStruct8016F3F8 {
    u8 unk0[0xDA];
    u16 unkDA;
    u16 unkDC;
    u8 unkDE[0x42];
} UnkStruct8016F3F8;

extern UnkStruct8016F3F8 D_8016F3F8[];

void func_801240E8(u32 arg0, u32 arg1) {
    UnkStruct8016F3F8 *p;
    u32 idx;

    p = D_8016F3F8;
    p += arg0 & 0xFF;
    idx = arg1 & 0xFF;
    if (idx < 0x10U) {
        p->unkDA |= 1 << idx;
        return;
    }
    p->unkDC |= 1 << (idx - 0x10);
}
