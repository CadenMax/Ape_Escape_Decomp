#include "ctx.h"

typedef struct {
    s32 (*exec)(u32 *, u32);
    u32 *param_p;
    u32 mode;
    u32 param[21];
} Que;

typedef struct {
    u8 version;                         // GPU type (ResetGraph GEnv.version)
    u8 intr;
    u8 debug;
    u8 pad3[5];
    s32 unk8;
    s32 drawSyncCb;                     // DrawSync callback (set by DrawSyncCallback, func_80108774 in GetGraphDebug_80108764.c; cleared by ResetGraph)
} GEnv;

extern GEnv D_80116448_gpuEnv;
extern volatile s32 D_80116570_queueIn;
extern volatile s32 D_80116574_queueOut;
extern s32 D_80116578_i_mask_save;
extern volatile u32 *D_8011655C_gpuDmaChcr;
extern volatile u32 *D_80116550_gpuStatus;
extern volatile Que D_80118E58_gpuQueue[];
extern void LibGpu_set_alarm_8010AE7C(void);
extern s32 LibGpu_get_alarm_8010AEB0(void);
extern void func_8010A990(void);
extern s32 SetIntrMask(s32);
extern void DMACallback(s32, void (*)(void));

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_2114: runs a GPU command now or queues it in the 64-entry command queue.
s32 LibGpu_addque2_8010A6E0(s32 (*exec)(u32 *, u32), u32 *param, s32 n, u32 mode) {
    s32 i;
    GEnv *s;

    LibGpu_set_alarm_8010AE7C();

    while (((D_80116570_queueIn + 1) & 0x3F) == D_80116574_queueOut) {
        if (LibGpu_get_alarm_8010AEB0()) {
            return -1;
        }

        func_8010A990();
    }

    D_80116578_i_mask_save = SetIntrMask(0);
    s = &D_80116448_gpuEnv;
    s->unk8 = 1;

    if (s->intr == 0 ||
        (D_80116570_queueIn == D_80116574_queueOut && !(*D_8011655C_gpuDmaChcr & 0x1000000) && s->drawSyncCb == 0)) {
        while (!(*D_80116550_gpuStatus & 0x4000000)) {
        }

        exec(param, mode);
        SetIntrMask(D_80116578_i_mask_save);
        return 0;
    }

    DMACallback(2, func_8010A990);

    if (n) {
        for (i = 0; i < n / 4; i++) {
            volatile u32 *d = D_80118E58_gpuQueue[D_80116570_queueIn].param;
            d[i] = param[i];
        }

        D_80118E58_gpuQueue[D_80116570_queueIn].param_p = D_80118E58_gpuQueue[D_80116570_queueIn].param;
    } else {
        D_80118E58_gpuQueue[D_80116570_queueIn].param_p = param;
    }

    D_80118E58_gpuQueue[D_80116570_queueIn].mode = mode;
    D_80118E58_gpuQueue[D_80116570_queueIn].exec = exec;
    D_80116570_queueIn = (D_80116570_queueIn + 1) & 0x3F;
    SetIntrMask(D_80116578_i_mask_save);
    func_8010A990();
    return (D_80116570_queueIn - D_80116574_queueOut) & 0x3F;
}
