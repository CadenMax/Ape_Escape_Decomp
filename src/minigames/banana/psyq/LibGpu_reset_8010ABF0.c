#include "ctx.h"

extern volatile s32 D_80116570_queueIn;
extern volatile s32 D_80116574_queueOut;
extern s32 D_80116580_i_mask_save;
extern volatile u32 *D_8011655C_gpuDmaChcr;
extern volatile u32 *D_8011656C_dmaDpcr;
extern volatile u32 *D_80116550_gpuStatus;
extern u8 D_80118D50_gpuCtlCache[];
extern u8 D_80118E58_gpuQueue[];
extern s32 SetIntrMask(s32);
extern void LibGpu_memset_8010B4D4(void *, s32, s32);
extern s32 LibGpu_version_8010AFF4(s32);
extern void LibGpu_set_alarm_8010AE7C(void);
extern s32 LibGpu_get_alarm_8010AEB0(void);
extern void func_8010A990(void);

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_2624: resets the GPU and the command queue by ResetGraph mode (same file: 8010AD40 is the sync/queue-wait routine).
s32 LibGpu_reset_8010ABF0(s32 mode) {
    D_80116580_i_mask_save = SetIntrMask(0);
    D_80116570_queueIn = D_80116574_queueOut = 0;

    switch (mode & 7) {
    case 0:
    case 5:
        *D_8011655C_gpuDmaChcr = 0x401;
        *D_8011656C_dmaDpcr |= 0x800;
        *D_80116550_gpuStatus = 0;
        LibGpu_memset_8010B4D4(D_80118D50_gpuCtlCache, 0, 0x100);
        LibGpu_memset_8010B4D4(D_80118E58_gpuQueue, 0, 0x1800);
        break;
    case 1:
    case 3:
        *D_8011655C_gpuDmaChcr = 0x401;
        *D_8011656C_dmaDpcr |= 0x800;
        *D_80116550_gpuStatus = 0x02000000;
        *D_80116550_gpuStatus = 0x01000000;
        break;
    }

    SetIntrMask(D_80116580_i_mask_save);

    if ((mode & 7) == 0) {
        return LibGpu_version_8010AFF4(mode);
    }

    return 0;
}

s32 LibGpu_sync_8010AD40(s32 mode) {
    s32 n;

    if (mode == 0) {
        LibGpu_set_alarm_8010AE7C();

        while (D_80116570_queueIn != D_80116574_queueOut) {
            func_8010A990();

            if (LibGpu_get_alarm_8010AEB0()) {
                return -1;
            }
        }
        while ((*D_8011655C_gpuDmaChcr & 0x1000000) || !(*D_80116550_gpuStatus & 0x4000000)) {
            if (LibGpu_get_alarm_8010AEB0()) {
                return -1;
            }
        }

        return 0;
    }

    n = (D_80116570_queueIn - D_80116574_queueOut) & 0x3F;
    if (n) {
        func_8010A990();
    }

    if ((*D_8011655C_gpuDmaChcr & 0x1000000) || !(*D_80116550_gpuStatus & 0x4000000)) {
        if (n != 0) {
            return n;
        }

        return 1;
    }

    return n;
}
