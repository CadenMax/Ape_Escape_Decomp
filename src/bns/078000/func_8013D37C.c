#include "ctx.h"

typedef struct Bytes8 {
    u8 b[8];
} Bytes8;

typedef struct UnkDst {
    u8 pad00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x2C];
    s16 unk5C;
    s16 unk5E;
    union {
        Bytes8 raw;
        struct {
            s16 h0;
            s16 h2;
            s16 h4;
            s16 h6;
        } h;
    } unk60;
} UnkDst;

extern void func_80052058(UnkDst *, s32);
extern void func_800520C8(UnkDst *, s32);

void func_8013D37C(UnkDst *src, UnkDst *dst, s32 arg2)
{
    func_80052058(dst, arg2);
    func_800520C8(dst, arg2);
    dst->unk5C = 0;
    dst->unk60.h.h6 = 3;
    dst->unk60.raw = src->unk60.raw;
    dst->unk24 = src->unk24;
    dst->unk28 = src->unk28;
    dst->unk2C = src->unk2C;
}
