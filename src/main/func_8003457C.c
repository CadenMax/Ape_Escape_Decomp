#include "ctx.h"

typedef struct Unk800B4DC8 {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char unk30[0x60 - 0x30];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} Unk800B4DC8;

extern Unk800B4DC8 *D_800B4DC8_curMonkey;
extern Unk800B4DC8 *D_800B4DB8;

extern s32 func_800344E8(VECTOR *, VECTOR *);

s32 func_8003457C(void) {
    VECTOR sp10;
    VECTOR sp20;
    s32 var_v0;

    sp10.vx = D_800B4DC8_curMonkey->unk60;
    sp10.vy = 0;
    sp10.vz = D_800B4DC8_curMonkey->unk64;
    sp20.vx = D_800B4DB8->unk24 - D_800B4DC8_curMonkey->unk24;
    sp20.vy = 0;
    sp20.vz = D_800B4DB8->unk2C - D_800B4DC8_curMonkey->unk2C;
    var_v0 = func_800344E8(&sp10, &sp20);
    if (var_v0 <= 0) {
        var_v0 += 0x1000;
    }
    return var_v0;
}
