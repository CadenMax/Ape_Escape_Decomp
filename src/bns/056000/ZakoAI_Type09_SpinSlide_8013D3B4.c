#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type09_Slide_8013D2FC(Zako *, s32, s32);
extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

s32 ZakoAI_Type09_SpinSlide_8013D3B4(Zako *arg0) {
    s32 var_s1;
    s32 temp_v1;
    s32 temp_v0;
    s32 temp_a1_2;

    if ((arg0->flags.h[1] & 1) == 0) {
        var_s1 = (ZakoAI_Type09_Slide_8013D2FC(arg0, -1, 0) != 0) * 2;
    } else {
        var_s1 = 1;
        arg0->velX = 0;
        arg0->velZ = 0;
    }
    if (Zako_IsOutsideArea_80055390(arg0, 0) != 0) {
        var_s1 = 1;
    }
    if (var_s1 == 0) {
        Obj_ApplyVelocity_80055510(arg0);
    }
    temp_v1 = (arg0->heading + 0x16) % 0x1000;
    temp_v0 = arg0->orbitAngle - 0x1000;
    temp_a1_2 = temp_v1 - temp_v0;
    if ((u32) (((temp_a1_2 + 0x800) % 0x1000) - 0x2AA) >= 0xAACU) {
        arg0->heading = temp_v1;
        arg0->dir.vx = func_8002FC40((s16) temp_v1);
        arg0->dir.vz = func_8002FB70(arg0->heading);
    }
    return var_s1;
}
