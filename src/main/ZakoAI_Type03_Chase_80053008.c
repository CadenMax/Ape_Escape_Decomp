#include "ctx.h"
#include "zako.h"

typedef struct {
    u8 pad0[0x1A];
    s8 unk1A;
    u8 pad1B[1];
    s8 unk1C;
} Struct800E7890;

extern Struct800E7890 D_800E7890_zakoCtl;

extern void Zako_ChasePlayer_80055C20(Zako *arg0, s32 arg1);
extern s16 Zako_WalkOnGround_80056364(Zako *arg0, s32 arg1);
extern void ZakoAI_Type03_Footsteps_80052F48(Zako *arg0);
extern s32 Zako_IsOutsideArea_80055390(Zako *arg0, s32 arg1);
extern s32 Zako_StepSpeedRamp_80056DE4(Zako *arg0, s32 arg1, s16 arg2, s16 arg3);
extern void ZakoAI_Type03_EnterGoHome_80052EF4(Zako *arg0);

// ZakoAI type 0x03 state 3: chase the player at unkA8, return home when outside area or speed ramp ends
void ZakoAI_Type03_Chase_80053008(Zako *arg0) {
    s32 var_s1;

    var_s1 = 0x28;
    Zako_ChasePlayer_80055C20(arg0, arg0->unkA8 >> 3);
    Zako_WalkOnGround_80056364(arg0, 0x40);
    ZakoAI_Type03_Footsteps_80052F48(arg0);
    if (Zako_IsOutsideArea_80055390(arg0, 0) != 0) {
        arg0->state = 4;
    }
    if (arg0->type == 0x49) {
        if ((arg0->flags.h[1] & 1) == 0) {
            return;
        }
        var_s1 = 0x14;
    }
    if (Zako_StepSpeedRamp_80056DE4(arg0, var_s1, D_800E7890_zakoCtl.unk1A + 0xA, -0x15 - D_800E7890_zakoCtl.unk1C) != 0) {
        ZakoAI_Type03_EnterGoHome_80052EF4(arg0);
    }
}
