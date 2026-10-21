#include "ctx.h"
#include "zako.h"

extern ZakoCtl D_800E7890_zakoCtl;

extern void Zako_ChasePlayer_80055C20(Zako *arg0, s32 arg1);
extern s16 Zako_WalkOnGround_80056364(Zako *arg0, s32 arg1);
extern void ZakoAI_Type03_0E_49_Footsteps_80052F48(Zako *arg0);
extern s32 Zako_IsOutsideArea_80055390(Zako *arg0, s32 arg1);
extern s32 Zako_StepSpeedRamp_80056DE4(Zako *arg0, s32 arg1, s16 arg2, s16 arg3);
extern void ZakoAI_Type03_0E_49_EnterGoHome_80052EF4(Zako *arg0);

// ZakoAI types 0x03/0x0E/0x49 state 3: chase the player at unkA8, return home when outside area or speed ramp ends (type 0x49 ramps to 0x14 instead of 0x28, and skips the ramp while flags bit 16, 0x10000, is clear)
void ZakoAI_Type03_0E_49_Chase_80053008(Zako *z) {
    s32 speed;

    speed = 0x28;
    Zako_ChasePlayer_80055C20(z, z->unkA8 >> 3);
    Zako_WalkOnGround_80056364(z, 0x40);
    ZakoAI_Type03_0E_49_Footsteps_80052F48(z);

    if (Zako_IsOutsideArea_80055390(z, 0) != 0) {
        z->state = 4;
    }

    if (z->type == 0x49) {
        if ((z->flags.h[1] & 1) == 0) {
            return;
        }

        speed = 0x14;
    }

    if (Zako_StepSpeedRamp_80056DE4(z, speed, D_800E7890_zakoCtl.value1 + 0xA, -0x15 - D_800E7890_zakoCtl.value2) != 0) {
        ZakoAI_Type03_0E_49_EnterGoHome_80052EF4(z);
    }
}
