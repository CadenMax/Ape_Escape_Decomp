#include "ctx.h"
typedef struct { s32 unk0[5]; } StructC;
typedef struct { s32 unk0[23]; } StructD;
extern volatile u16 D_80135E30_vsyncFlags;
extern s16 D_80135D98_bufIdx;
extern void *D_80135D50_hudOt;
extern volatile u16 D_80135E28_vsyncCount;
extern StructC D_8016A478_dispEnvs[];
extern StructD D_8016A4D0_drawEnvs[];
extern s32 DrawSync(s32);
extern void PutDispEnv(StructC *);
extern void PutDrawEnv(StructD *);
extern void DrawOTag(void *);
extern void Boxing_UpdateBgmFade_80112224(void);
extern void Snd_Tick_80121778(void);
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
