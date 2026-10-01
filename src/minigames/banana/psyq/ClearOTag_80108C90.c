#include "ctx.h"

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} PTag;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    void (*cwb)(u32 *, s32);
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    void (*otc)(u32 *, s32);
    s32 unk30;
    s32 unk34;
    s32 unk38;
    void (*reset)(s32);
} GpuCw;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 debug;
} GEnv;

extern GEnv D_80116448_gpuEnv;
extern GpuCw *D_80116440_gpuJtbPtr;
extern s32 (*D_80116444_gpuPrintf)(char *, ...);
extern char D_801003E4_clearOTagFmt[];
extern char D_801003FC_clearOTagRFmt[];
extern u32 D_80116508_nop2;
extern u32 D_801164F4_nop;

u32 *ClearOTag_80108C90(u32 *ot, s32 n) {
    u32 *t;
    if (D_80116448_gpuEnv.debug >= 2) {
        D_80116444_gpuPrintf(D_801003E4_clearOTagFmt, ot, n);
    }
    while (--n) {
        ((PTag *)ot)->len = 0;
        ((PTag *)ot)->addr = (u32)(ot + 1);
        ot++;
    }
    t = &D_80116508_nop2;
    *t = ((u32)&D_801164F4_nop & 0xFFFFFF) | 0x04000000;
    *ot = (u32)t & 0xFFFFFF;
    return ot;
}

u32 *func_80108D58(u32 *ot, s32 n) {
    u32 *t;
    if (D_80116448_gpuEnv.debug >= 2) {
        D_80116444_gpuPrintf(D_801003FC_clearOTagRFmt, ot, n);
    }
    D_80116440_gpuJtbPtr->otc(ot, n);
    t = &D_80116508_nop2;
    *t = ((u32)&D_801164F4_nop & 0xFFFFFF) | 0x04000000;
    *ot = (u32)t & 0xFFFFFF;
    return ot;
}

void func_80108E04(u32 *p) {
    s32 len = ((PTag *)p)->len;
    D_80116440_gpuJtbPtr->reset(0);
    D_80116440_gpuJtbPtr->cwb(p + 1, len);
}
