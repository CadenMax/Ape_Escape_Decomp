#include "ctx.h"
#include "game.h"

typedef struct {
    s16 x;
    s16 y;                              // muzzle y
    s16 z;                              // muzzle z (the existing name `y` is wrong)
    s16 unk6;
} Unk8013FE94;

extern Game D_800EC410_game;

extern void ZakoAI_Type52_MuzzlePos_8013FA90(s32 arg0, Unk8013FE94 *arg1);
extern s32 Player_WithinXZ_80057114(s32 x, s32 z, s32 r);
extern void ZakoAI_Type52_Zap_8013FAF4(s32 arg0, Unk8013FE94 *arg1);
extern void Zako_SetTypeModel_80052058(s32 arg0, s32 arg1);
extern void ZakoAI_Type52_StopZap_8013FE4C(s32 arg0);

void ZakoAI_Type52_ZapIfPlayerNear_8013FE94(s32 self) {
    Unk8013FE94 muzzle;

    ZakoAI_Type52_MuzzlePos_8013FA90(self, &muzzle);
    if (Player_WithinXZ_80057114(muzzle.x, muzzle.z, 0x400) != 0) {
        ZakoAI_Type52_Zap_8013FAF4(self, &muzzle);
        if (D_800EC410_game.frame & 1) {
            Zako_SetTypeModel_80052058(self, 0x52);
        } else {
            Zako_SetTypeModel_80052058(self, 0x8A);
        }
    } else {
        ZakoAI_Type52_StopZap_8013FE4C(self);
    }
}
