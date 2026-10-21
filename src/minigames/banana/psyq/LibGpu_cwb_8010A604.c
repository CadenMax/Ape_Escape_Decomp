#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

extern u32 *D_8011654C_gpuData;
extern u32 *D_80116550_gpuStatus;
extern u32 *D_80116554_gpuDmaMadr;
extern u32 *D_80116558_gpuDmaBcr;
extern u32 *D_8011655C_gpuDmaChcr;
extern u32 *D_80116560_otcDmaMadr;
extern u32 *D_80116564_otcDmaBcr;
extern u32 *D_80116568_otcDmaChcr;
extern u32 *D_8011656C_dmaDpcr;
extern s16 D_8011644C_vramWidth;
extern s16 D_8011644E_vramHeight;
extern u32 D_80118D08_p0[];
extern u32 D_80118D30_p1[];
extern u8 D_80118D50_gpuCtlCache[];
extern void LibGpu_set_alarm_8010AE7C(void);
extern s32 LibGpu_get_alarm_8010AEB0(void);
extern u32 LibGpu_param_8010A68C(u32);
extern void LibGpu_cwc_8010A644(u32 *);

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_2038: writes n words to GP0 by CPU.
s32 LibGpu_cwb_8010A604(u32 *p, s32 n) {
    s32 i;

    *D_80116550_gpuStatus = 0x04000000;

    for (i = n - 1; i != -1; i--) {
        *D_8011654C_gpuData = *p++;
    }

    return 0;
}
