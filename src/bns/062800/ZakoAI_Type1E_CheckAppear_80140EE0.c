#include "ctx.h"
#include "zako.h"

extern s32 TrickCastle_BossIntroDone_8013D0C8(void);
extern s32 func_8013D118(void);
extern s32 Player_WithinXZ_80057114(s16 a, s16 b, s16 c);
extern void Obj_Countdown_800558AC(Zako *e, s32 v);
extern void ZakoAI_Type1E_SetStrikeCentre_80140530(Zako *e);
extern s32 D_80145D20_type1EPhase;

void ZakoAI_Type1E_CheckAppear_80140EE0(Zako *arg0) {
    if (TrickCastle_BossIntroDone_8013D0C8() != 0) {
        if (func_8013D118() == 0) {
            if (Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, arg0->searchRadius) != 0) {
                arg0->state = 0xB;
                Obj_Countdown_800558AC(arg0, 0x3C);
                ZakoAI_Type1E_SetStrikeCentre_80140530(arg0);
                D_80145D20_type1EPhase = 2;
            }
        }
    }
}
