#include "ctx.h"

typedef struct UnkStruct8016F3F8 {
    u8 pad0[0xDE];
    u16 unkDE;
    u16 unkE0;
    u8 padE2[0x3E];
} UnkStruct8016F3F8;

extern UnkStruct8016F3F8 D_8016F3F8[];

void func_8012418C(u32 arg0, u32 arg1) {
    UnkStruct8016F3F8 *p;
    u32 idx;

    p = D_8016F3F8;
    p += arg0 & 0xFF;
    idx = arg1 & 0xFF;
    if (idx < 0x10U) {
        p->unkDE |= 1 << idx;
        return;
    }
    p->unkE0 |= 1 << (idx - 0x10);
}
