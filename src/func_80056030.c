#include "ctx.h"

typedef struct UnkPair80056030 {
    u16 unk0;
    u16 unk2;
} UnkPair80056030;

typedef struct UnkStruct80056030 {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 pad80[0x88 - 0x80];
    u32 unk88;
} UnkStruct80056030;

extern s32 func_8002FB70(s16);

s16 func_80056030(UnkStruct80056030 *arg0, s16 arg1, s16 arg2, s32 arg3) {
    UnkPair80056030 *p;
    s32 len;
    s32 t;

    p = (UnkPair80056030 *)(arg0->unk7F * 4 + arg0->unk88);
    len = p->unk2 - p->unk0;
    t = (((arg0->unk5C - p->unk0 + arg3) % len) << 13) / len;
    return ((func_8002FB70((t + 0xC00) % 0x1000) * (arg1 - arg2)) >> 13) + ((arg1 + arg2) / 2);
}
