#include "ctx.h"
#include "ski.h"
typedef struct { s32 unk0[5]; } StructC;
typedef struct { s32 unk0[23]; } StructD;
extern volatile u16 D_80140502_vsyncFlags;
extern s16 D_801403D0_bufIdx;
extern u16 D_801403F8_raceFlags;
extern u32 *D_80140340_curOt2;
extern void *D_801403A4_curOt;
extern volatile u16 D_801404E4_vsyncCount;
extern StructC D_80179C58_dispEnvs[];
extern StructD D_80179C80_drawEnvs[];
extern s32 DrawSync(s32);
extern void PutDispEnv(StructC *);
extern void PutDrawEnv(StructD *);
extern void DrawOTag(void *);
extern void Ski_StepBGMFade_8011F500(void);
extern void Snd_Tick_8012D298(void);
void Ski_VSyncCallback_8011FDFC(void) {
    if (DrawSync(1) == 0) {
        if (D_80140502_vsyncFlags & 4) {
            PutDispEnv(&D_80179C58_dispEnvs[D_801403D0_bufIdx]);
            PutDrawEnv(&D_80179C80_drawEnvs[D_801403D0_bufIdx]);

            if (D_801403F8_raceFlags & 0x400) {
                DrawOTag(D_80140340_curOt2);
            }

            DrawOTag(D_801403A4_curOt);
            D_80140502_vsyncFlags &= ~4;
        } else if (D_80140502_vsyncFlags & 8) {
            D_801404E4_vsyncCount++;
            PutDispEnv((D_801404E4_vsyncCount & 0x10) ? &D_80179C58_dispEnvs[0] : &D_80179C58_dispEnvs[1]);
        }
    }

    Ski_StepBGMFade_8011F500();

    if (D_80140502_vsyncFlags & 2) {
        Snd_Tick_8012D298();
    }
}
