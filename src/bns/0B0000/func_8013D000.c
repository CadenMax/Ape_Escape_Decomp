#include "ctx.h"

typedef struct AnimHdr {
    /* 0x00 */ s8 pad0[8];
    /* 0x08 */ s32 unk8;
} AnimHdr;

typedef struct AnimEntry {
    /* 0x00 */ s8 pad0[0x18];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
} AnimEntry;

typedef struct AnimTarget {
    /* 0x00 */ s8 pad0[0x18];
    /* 0x18 */ u32 *unk18;
} AnimTarget;

typedef struct UnkEC410 {
    /* 0x0000 */ u8 pad0[0x824C];
    /* 0x824C */ AnimHdr *unk824C;
} UnkEC410;

extern UnkEC410 D_800EC410;
extern void *D_80144410[];
extern u16 *D_80144438[];

extern void func_80015BC0(AnimTarget *, void *);

void func_8013D000(s32 idx, AnimTarget *arg1, u32 **arg2) {
    AnimEntry *tbl;
    u16 **dst;
    u16 *p;
    u32 *q;

    tbl = (AnimEntry *)((u8 *)D_800EC410.unk824C + D_800EC410.unk824C->unk8);
    D_80144410[idx] = (void *)((u8 *)D_800EC410.unk824C + tbl[idx].unk18);
    dst = &D_80144438[idx];
    p = (u16 *)((u8 *)D_800EC410.unk824C + tbl[idx].unk1C);
    q = (u32 *)(p + 2);
    *dst = p;
    *arg2 = q;
    arg1->unk18 = q + *p;
    func_80015BC0(arg1, D_80144410[idx]);
}
