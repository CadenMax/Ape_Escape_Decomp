#include "ctx.h"
typedef struct { s32 unk0[5]; } StructC;
typedef struct { s32 unk0[23]; } StructD;
extern volatile u16 D_800BCFCA_vsyncFlags;
extern s16 D_800BCE98_bufIdx;
extern u16 D_800BCEC0_raceFlags;
extern void *D_800BCE08_curOt2;
extern void *D_800BCE6C_curOt;
extern volatile u16 D_800BCFAC_vsyncCount;
extern StructC D_80179C58_dispEnvs[];
extern StructD D_80179C80_drawEnvs[];
extern s32 func_801251F4(s32);
extern void func_80125A24(StructC *);
extern void func_80125858(StructD *);
extern void func_801257E8(void *);
extern void Ski_StepBGMFade_8011F500(void);
extern void Snd_Tick_8012D298(void);
void Ski_VSyncCallback_8011FDFC(void) {
    if (func_801251F4(1) == 0) {
        if (D_800BCFCA_vsyncFlags & 4) {
            func_80125A24(&D_80179C58_dispEnvs[D_800BCE98_bufIdx]);
            func_80125858(&D_80179C80_drawEnvs[D_800BCE98_bufIdx]);
            if (D_800BCEC0_raceFlags & 0x400) {
                func_801257E8(D_800BCE08_curOt2);
            }
            func_801257E8(D_800BCE6C_curOt);
            D_800BCFCA_vsyncFlags &= ~4;
        } else if (D_800BCFCA_vsyncFlags & 8) {
            D_800BCFAC_vsyncCount++;
            func_80125A24((D_800BCFAC_vsyncCount & 0x10) ? &D_80179C58_dispEnvs[0] : &D_80179C58_dispEnvs[1]);
        }
    }
    Ski_StepBGMFade_8011F500();
    if (D_800BCFCA_vsyncFlags & 2) {
        Snd_Tick_8012D298();
    }
}
