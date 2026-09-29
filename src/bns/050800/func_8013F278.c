#include "ctx.h"

typedef union {
    u32 w;
    struct { u16 lo; u16 hi; } h;
} Unk8013F278Flags;

typedef struct {
    u8 pad00[0x24];
    s16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    s16 unk2C;
    u8 pad2E[0x44 - 0x2E];
    u16 unk44;
    u8 pad46[0x60 - 0x46];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x94 - 0x66];
    u16 unk94;
    u16 unk96;
    u16 unk98;
    u8 pad9A[0xA8 - 0x9A];
    u16 unkA8;
    u8 padAA[0xB4 - 0xAA];
    s32 unkB4;
    u8 padB8[0xBC - 0xB8];
    s16 unkBC;
    s16 unkBE;
    s16 unkC0;
    u8 padC2[0xE0 - 0xC2];
    Unk8013F278Flags unkE0;
} Unk8013F278;

extern s32 func_8005830C(Unk8013F278 *, s32);
extern void Obj_PlaySE_80055424(Unk8013F278 *, s32);
extern void func_80056DE4(Unk8013F278 *, s32, s32, s32);
extern s32 func_80055738(Unk8013F278 *, s32, s32, s32, s32);
extern void func_8013F0EC(Unk8013F278 *);
extern void Obj_ApplyVelocity_80055510(Unk8013F278 *);
extern s32 func_80058240(Unk8013F278 *, s32, s32, s32, s32, s32, s32);

void func_8013F278(Unk8013F278 *arg0) {
    s16 *dst;

    if (func_8005830C(arg0, 0) == 6) {
        Obj_PlaySE_80055424(arg0, 0x5F);
        func_8013F0EC(arg0);
        return;
    }
    if (arg0->unkE0.h.hi & 1) {
        func_80056DE4(arg0, 0x53, 0x37, 0);
    }
    if (func_80055738(arg0, arg0->unkBC, arg0->unkBE, arg0->unkC0, (s32)((s32)(arg0->unkA8 << 16) >> 19)) != 0) {
        func_8013F0EC(arg0);
        return;
    }
    dst = &arg0->unk60;
    dst[0] = arg0->unk94;
    dst[1] = arg0->unk96;
    dst[2] = arg0->unk98;
    arg0->unkE0.w = (arg0->unkE0.w & 0xFF3FFFFF) | 0x800000;
    Obj_ApplyVelocity_80055510(arg0);
    arg0->unkB4 = func_80058240(arg0, (s16)(arg0->unk44 + 0x32), arg0->unk24, (s16)(arg0->unk28 - 0x1E), arg0->unk2C, 1, 0x103);
}
