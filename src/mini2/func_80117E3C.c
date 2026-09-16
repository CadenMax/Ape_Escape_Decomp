#include "ctx.h"

extern s16 D_800BCF1E;
extern s16 D_800BCF1C;
extern s16 D_800BCF44;
extern u16 D_80146722[];
extern void func_80110464(void);
extern s16 func_8010CE00(s32, s32, s32);
extern s16 func_80116FCC(s32);
extern void func_80112038(s32);

void func_80117E3C(void) {
    s16 r;

    D_800BCF1E = -1;
    D_800BCF1C = -1;
    func_80110464();
    r = func_8010CE00(D_800BCF44, 0, 3);
    if (r >= 0) {
        D_800BCF44 = r;
    }
    D_80146722[0] = D_800BCF44;
    while (func_80116FCC(0x800) == -2) {
        func_80112038(3);
    }
}
