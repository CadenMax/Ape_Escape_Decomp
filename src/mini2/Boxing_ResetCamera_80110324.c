#include "ctx.h"

extern s16 D_800BCEDE;
extern s16 D_800BCEE2;
extern s16 D_800BCEE0;
extern s16 D_800BCE40;
extern s16 D_800BCE3E;
extern s16 D_800BCE3C;
extern u8 D_801360E0[];
extern void func_8011CF98(s16 *, u8 *);

void Boxing_ResetCamera_80110324(void) {
    D_800BCEDE = 0;
    D_800BCEE2 = 0;
    D_800BCEE0 = 0;
    D_800BCE40 = 0;
    D_800BCE3E = 0;
    D_800BCE3C = 0;
    func_8011CF98(&D_800BCE3C, D_801360E0);
}
