// mini3_libgpu.h: MINI3.EXE's copy of Psy-Q LIBGPU's internal state, shared by the library functions under
// src/minigames/banana/psyq (MINI3 links the library as code built from the dump, not from Sony's objects). The
// jump-table slot names are the sys.o routines they point to (_addque, _cwc, ... in the Psy-Q objects).
// Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef MINI3_LIBGPU_H
#define MINI3_LIBGPU_H

#include "libgpu.h"

// The GPU jump table D_80116440_gpuJtbPtr points to: one routine per slot, called without prototypes.
typedef struct GpuJtb {
    s32 unk0;               // 0x00 libgpu's jump-table slot 0 (Sony's code); MINI3's linked libgpu never calls it
    s32 (*addque)();        // 0x04 sys.o _addque
    s32 (*addque2)();       // 0x08 sys.o _addque2: queue a routine with its parameter block
    s32 (*clr)();           // 0x0C sys.o _clr
    s32 (*ctl)();           // 0x10 sys.o _ctl
    s32 (*cwb)();           // 0x14 sys.o _cwb
    s32 (*cwc)();           // 0x18 sys.o _cwc
    s32 (*drs)();           // 0x1C sys.o _drs
    s32 (*dws)();           // 0x20 sys.o _dws
    s32 (*exeque)();        // 0x24 sys.o _exeque
    s32 (*getctl)();        // 0x28 sys.o _getctl
    s32 (*otc)();           // 0x2C sys.o _otc
    s32 (*param)();         // 0x30 sys.o _param
    s32 (*reset)();         // 0x34 sys.o _reset
    u32 (*status)();        // 0x38 sys.o _status
    s32 (*sync)();          // 0x3C sys.o _sync
} GpuJtb;

// The library's state block D_80116448_gpuEnv.
typedef struct GpuEnv {
    u8 version;             // 0x00 GPU type from LibGpu_reset (ResetGraph)
    u8 que;                 // 0x01 queue mode (ResetGraph / SetGraphQueue)
    u8 debug;               // 0x02 debug level (SetGraphDebug / GetGraphDebug)
    u8 reverse;             // 0x03
    s16 w;                  // 0x04
    s16 h;                  // 0x06
    s32 unk8;               // 0x08
    void *drawSyncCb;       // 0x0C DrawSync callback (DrawSyncCallback, cleared by ResetGraph)
    DRAWENV draw;           // 0x10 the last PutDrawEnv
    DISPENV disp;           // 0x6C the last PutDispEnv
} GpuEnv;

extern GpuJtb *D_80116440_gpuJtbPtr;
extern GpuEnv D_80116448_gpuEnv;

// defined elsewhere; declared here for the prototypes below
struct S_801084B4;

extern DRAWENV *SetDefDrawEnv_80108400(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
extern struct S_801084B4 *SetDefDispEnv_801084B4(struct S_801084B4 *env, s16 x, s16 y, s16 w, s32 h);
extern void LibGpu_checkRECT_801088D4(char *s, RECT *r);
#ifndef DECLARES_ClearImage_801089F0
extern s32 ClearImage_801089F0(RECT *rect, u8 r, u8 g, u8 b);
#endif
extern void LoadImage_80108B18(RECT *rect, u32 *p);
extern u32 *ClearOTag_80108C90(u32 *ot, s32 n);
extern void DrawOTag_80108E60(s32 ot);
extern DRAWENV *PutDrawEnv_80108ED0(DRAWENV *env);
extern void LibGpu_SetDrawEnv2_8010998C(u8 *d, DRAWENV *env);
extern void LibGpu_cwc_8010A644(u32 addr);
extern s32 LibGpu_addque2_8010A6E0(s32 (*exec)(u32 *, u32), u32 *param, s32 n, u32 mode);
extern void LibGpu_memset_8010B4D4(s8 *dst, s8 val, s32 n);
extern void LibEtc_memclr_80111A40(s32 *dst, s32 n);

#endif // MINI3_LIBGPU_H
