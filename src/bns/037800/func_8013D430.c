#include "ctx.h"

typedef struct Entity8013D430 {
    u8 pad00[0x24];
    u16 unk24;
    u16 unk26;
    s16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2E[0x60 - 0x2E];
    s16 unk60;
    u16 unk62;
    s16 unk64;
    u8 pad66[0xB4 - 0x66];
    s32 unkB4;
} Entity8013D430;

extern s32 func_80058240(Entity8013D430 *arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6);

void func_8013D430(Entity8013D430 *arg0, s32 arg1, s16 arg2, s16 arg3) {
    arg0->unkB4 = func_80058240(arg0, 0xC8,
                                arg0->unk24 - ((arg0->unk60 * arg1) >> 12),
                                arg0->unk28,
                                arg0->unk2C - ((arg0->unk64 * arg1) >> 12),
                                arg2, arg3);
}
