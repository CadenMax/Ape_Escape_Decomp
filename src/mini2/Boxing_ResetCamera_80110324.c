#include "ctx.h"

extern s16 D_800BCEDE;
extern s16 D_800BCEE2_orbitYawStep;
extern s16 D_800BCEE0;
extern s16 D_800BCE40_camRotZ;
extern s16 D_800BCE3E_camRotY;
extern s16 D_800BCE3C_camRot;
extern u8 D_801360E0_camMatrix[];
extern void func_8011CF98(s16 *, u8 *);

void Boxing_ResetCamera_80110324(void) {
    D_800BCEDE = 0;
    D_800BCEE2_orbitYawStep = 0;
    D_800BCEE0 = 0;
    D_800BCE40_camRotZ = 0;
    D_800BCE3E_camRotY = 0;
    D_800BCE3C_camRot = 0;
    func_8011CF98(&D_800BCE3C_camRot, D_801360E0_camMatrix);
}
