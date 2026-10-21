#include "ctx.h"

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} PTag;

typedef struct {
    s32 unk0;
    s32 addque;                         // LIBGPU sys.o _addque (GPU jump table +0x4)
    s32 addque2;                        // LIBGPU sys.o _addque2 (GPU jump table +0x8)
    s32 clr;                            // LIBGPU sys.o _clr (GPU jump table +0xC)
    s32 ctl;                            // LIBGPU sys.o _ctl (GPU jump table +0x10)
    void (*cwb)(u32 *, s32);
    s32 cwc;                            // LIBGPU sys.o _cwc (GPU jump table +0x18)
    s32 drs;                            // LIBGPU sys.o _drs (GPU jump table +0x1C)
    s32 dws;                            // LIBGPU sys.o _dws (GPU jump table +0x20)
    s32 exeque;                         // LIBGPU sys.o _exeque (GPU jump table +0x24)
    s32 getctl;                         // LIBGPU sys.o _getctl (GPU jump table +0x28)
    void (*otc)(u32 *, s32);
    s32 param;                          // LIBGPU sys.o _param (GPU jump table +0x30)
    s32 reset;                          // LIBGPU sys.o _reset (GPU jump table +0x34)
    s32 status;                         // LIBGPU sys.o _status (GPU jump table +0x38)
    void (*sync)(s32);                  // LIBGPU sys.o _sync (GPU jump table +0x3C); NOT _reset, which is +0x34
} GpuCw;

typedef struct {
    u8 version;                         // GPU type from LibGpu_reset (ResetGraph GEnv.version)
    u8 que;                             // queue mode (ResetGraph / SetGraphQueue GEnv.que)
    u8 debug;
} GEnv;

extern GEnv D_80116448_gpuEnv;
extern GpuCw *D_80116440_gpuJtbPtr;
extern s32 (*D_80116444_gpuPrintf)(char *, ...);
extern char D_801003E4_clearOTagFmt[];
extern char D_801003FC_clearOTagRFmt[];
extern u32 D_80116508_nop2;
extern u32 D_801164F4_otTermNop;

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
    *t = ((u32)&D_801164F4_otTermNop & 0xFFFFFF) | 0x04000000;
    *ot = (u32)t & 0xFFFFFF;
    return ot;
}

// libgpu ClearOTagR
u32 *func_80108D58(u32 *ot, s32 n) {
    u32 *t;

    if (D_80116448_gpuEnv.debug >= 2) {
        D_80116444_gpuPrintf(D_801003FC_clearOTagRFmt, ot, n);
    }

    D_80116440_gpuJtbPtr->otc(ot, n);
    t = &D_80116508_nop2;
    *t = ((u32)&D_801164F4_otTermNop & 0xFFFFFF) | 0x04000000;
    *ot = (u32)t & 0xFFFFFF;
    return ot;
}

// libgpu DrawPrim
void func_80108E04(u32 *p) {
    s32 len = ((PTag *)p)->len;
    D_80116440_gpuJtbPtr->sync(0);
    D_80116440_gpuJtbPtr->cwb(p + 1, len);
}
