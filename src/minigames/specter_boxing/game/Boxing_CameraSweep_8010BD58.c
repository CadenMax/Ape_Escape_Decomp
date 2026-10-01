#include "ctx.h"

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} Cfg;

extern s16 D_800BCE16_sceneTimer;
extern s16 D_800BCED4_camSweepDone;
extern s16 D_800BCE3C_camRot;
extern s16 D_800BCE3E_camRotY;
extern s16 D_800BCE40_camRotZ;
extern Cfg D_801360E0_camMatrix;
extern Cfg D_80147450_camMatrix2;
extern void func_8011CF98(s16 *, Cfg *);

void Boxing_CameraSweep_8010BD58(void) {
    s16 w = D_800BCE16_sceneTimer;
    s16 half;
    s16 *p;

    if (!(D_800BCE16_sceneTimer < 0x1C3) || D_800BCED4_camSweepDone != 0) {
        w = 0x1C2;
        D_800BCED4_camSweepDone = 1;
    }
    p = &D_800BCE3C_camRot;
    half = w >> 1;
    D_800BCE3C_camRot = 0x15A - half;
    D_800BCE3E_camRotY = half - 0x7D;
    D_800BCE40_camRotZ = 0;
    func_8011CF98(p, &D_801360E0_camMatrix);
    D_800BCE3E_camRotY = half - 0x7D;
    func_8011CF98(p, &D_80147450_camMatrix2);
    D_80147450_camMatrix2.unk14 = 0;
    D_801360E0_camMatrix.unk14 = 0;
    D_80147450_camMatrix2.unk18 = 0x90;
    D_801360E0_camMatrix.unk18 = 0x90;
    D_80147450_camMatrix2.unk1C = 0x11F4 - w * 2;
    D_801360E0_camMatrix.unk1C = 0x11F4 - w * 2;
}
