#include "ctx.h"
typedef struct { s32 unk0[5]; } StructC;
typedef struct { s32 unk0[23]; } StructD;
extern volatile u16 D_800BCFCA;
extern s16 D_800BCE98;
extern u16 D_800BCEC0;
extern void *D_800BCE08;
extern void *D_800BCE6C;
extern volatile u16 D_800BCFAC;
extern StructC D_80179C58[];
extern StructD D_80179C80[];
extern s32 func_801251F4(s32);
extern void func_80125A24(StructC *);
extern void func_80125858(StructD *);
extern void func_801257E8(void *);
extern void Ski_StepBGMFade_8011F500(void);
extern void Snd_Tick_8012D298(void);
void Ski_VSyncCallback_8011FDFC(void) {
    if (func_801251F4(1) == 0) {
        if (D_800BCFCA & 4) {
            func_80125A24(&D_80179C58[D_800BCE98]);
            func_80125858(&D_80179C80[D_800BCE98]);
            if (D_800BCEC0 & 0x400) {
                func_801257E8(D_800BCE08);
            }
            func_801257E8(D_800BCE6C);
            D_800BCFCA &= ~4;
        } else if (D_800BCFCA & 8) {
            D_800BCFAC++;
            func_80125A24((D_800BCFAC & 0x10) ? &D_80179C58[0] : &D_80179C58[1]);
        }
    }
    Ski_StepBGMFade_8011F500();
    if (D_800BCFCA & 2) {
        Snd_Tick_8012D298();
    }
}
