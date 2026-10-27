// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_PutDispEnv
#define DECLARES_PutDrawEnv
#define DECLARES_D_801404E4_vsyncCount
#define DECLARES_D_80179C58_dispEnvs
#define DECLARES_D_80179C80_drawEnvs
#include "ctx.h"
#include "ski.h"

// Declared as `volatile u16 D_801404E4_vsyncCount` (ski.h declares `s16 D_801404E4_vsyncCount`): the shipped code in
// this file needs it.
extern volatile u16 D_801404E4_vsyncCount;

typedef struct { s32 unk0[5]; } StructC;
typedef struct { s32 unk0[23]; } StructD;

// Declared as `StructC D_80179C58_dispEnvs[]` (ski.h declares `DISPENV D_80179C58_dispEnvs[]`): the shipped code in
// this file needs it.
extern StructC D_80179C58_dispEnvs[];

// Declared as `StructD D_80179C80_drawEnvs[]` (ski.h declares `DRAWENV D_80179C80_drawEnvs[]`): the shipped code in
// this file needs it.
extern StructD D_80179C80_drawEnvs[];

// Declared as returning void and taking env as StructC * (Sony's declaration in libgpu.h: DISPENV *PutDispEnv(DISPENV
// *env)): the shipped code in this file needs it.
extern void PutDispEnv(StructC *);

// Declared as returning void and taking env as StructD * (Sony's declaration in libgpu.h: DRAWENV *PutDrawEnv(DRAWENV
// *env)): the shipped code in this file needs it.
extern void PutDrawEnv(StructD *);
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
