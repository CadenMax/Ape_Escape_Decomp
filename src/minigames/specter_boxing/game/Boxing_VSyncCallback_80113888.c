// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_PutDispEnv
#define DECLARES_PutDrawEnv
#define DECLARES_D_8016A478_dispEnvs
#define DECLARES_D_8016A4D0_drawEnvs
#include "ctx.h"
#include "libgpu.h"
#include "boxing.h"
typedef struct { s32 unk0[5]; } StructC;
typedef struct { s32 unk0[23]; } StructD;

// Declared as `StructC D_8016A478_dispEnvs[]` (boxing.h declares `DISPENV D_8016A478_dispEnvs[]`): the shipped code in
// this file needs it.
extern StructC D_8016A478_dispEnvs[];

// Declared as `StructD D_8016A4D0_drawEnvs[]` (boxing.h declares `DRAWENV D_8016A4D0_drawEnvs[]`): the shipped code in
// this file needs it.
extern StructD D_8016A4D0_drawEnvs[];

// Declared as returning void and taking env as StructC * (Sony's declaration in libgpu.h: DISPENV *PutDispEnv(DISPENV
// *env)): the shipped code in this file needs it.
extern void PutDispEnv(StructC *);

// Declared as returning void and taking env as StructD * (Sony's declaration in libgpu.h: DRAWENV *PutDrawEnv(DRAWENV
// *env)): the shipped code in this file needs it.
extern void PutDrawEnv(StructD *);
void Boxing_VSyncCallback_80113888(void) {
    if (DrawSync(1) == 0) {
        if (D_80135E30_vsyncFlags & 4) {
            PutDispEnv(&D_8016A478_dispEnvs[D_80135D98_bufIdx]);
            PutDrawEnv(&D_8016A4D0_drawEnvs[D_80135D98_bufIdx]);
            DrawOTag(D_80135D50_hudOt);
            D_80135E30_vsyncFlags &= ~4;
        } else if (D_80135E30_vsyncFlags & 8) {
            D_80135E28_vsyncCount++;
            PutDispEnv((D_80135E28_vsyncCount & 0x10) ? &D_8016A478_dispEnvs[0] : &D_8016A478_dispEnvs[1]);
        }
    }

    Boxing_UpdateBgmFade_80112224();

    if (D_80135E30_vsyncFlags & 2) {
        Snd_Tick_80121778();
    }
}
