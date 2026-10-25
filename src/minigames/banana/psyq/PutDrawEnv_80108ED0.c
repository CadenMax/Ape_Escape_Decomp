#include "ctx.h"
#include "libgpu.h"

typedef struct {
    u8 version;                         // GPU type from LibGpu_reset (ResetGraph GEnv.version)
    u8 que;                             // queue mode (ResetGraph / SetGraphQueue GEnv.que)
    u8 debug;
    u8 pad3[9];
    void *drawSyncCb;
    DRAWENV draw;
} GEnv;

typedef struct {
    u8 pad0[0x8];
    void (*addque2)(void *, void *, s32, s32); // LIBGPU sys.o _addque2 (GPU jump table +0x8)
    u8 padC[0x18 - 0xC];
    void *cwc;                          // LIBGPU sys.o _cwc (GPU jump table +0x18)
} GpuFuncs;

extern GEnv D_80116448_gpuEnv;
extern void (*D_80116444_gpuPrintf)();
extern GpuFuncs *D_80116440_gpuJtbPtr;
extern char D_80100428_putDrawEnvFmt[];
extern char D_80100440_drawOTagEnvFmt[];
extern void LibGpu_SetDrawEnv2_8010998C(void *, DRAWENV *);
extern void func_8010B510(void *, void *, s32);

DRAWENV *PutDrawEnv_80108ED0(DRAWENV *env) {
    if (D_80116448_gpuEnv.debug >= 2) {
        D_80116444_gpuPrintf(D_80100428_putDrawEnvFmt, env);
    }

    LibGpu_SetDrawEnv2_8010998C(&env->dr_env.tag, env);
    env->dr_env.tag |= 0xFFFFFF;
    D_80116440_gpuJtbPtr->addque2(D_80116440_gpuJtbPtr->cwc, &env->dr_env.tag, 0x40, 0);
    func_8010B510(&D_80116448_gpuEnv.draw, env, 0x5C);
    return env;
}

// libgpu DrawOTagEnv
void func_80108F90(u32 *ot, DRAWENV *env) {
    if (D_80116448_gpuEnv.debug >= 2) {
        D_80116444_gpuPrintf(D_80100440_drawOTagEnvFmt, ot, env);
    }

    LibGpu_SetDrawEnv2_8010998C(&env->dr_env.tag, env);
    env->dr_env.tag = (env->dr_env.tag & 0xFF000000) | ((u32)ot & 0xFFFFFF);
    D_80116440_gpuJtbPtr->addque2(D_80116440_gpuJtbPtr->cwc, &env->dr_env.tag, 0x40, 0);
    func_8010B510(&D_80116448_gpuEnv.draw, env, 0x5C);
}

// libgpu GetDrawEnv
DRAWENV *func_80109068(DRAWENV *env) {
    func_8010B510(env, &D_80116448_gpuEnv.draw, 0x5C);
    return env;
}
