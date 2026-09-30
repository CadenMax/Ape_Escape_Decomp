#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern VECTOR D_80141168_type01BodyBox;

void ZakoAI_Type01_AddBodyHitSphere_8013E214(Zako *arg0) {
    if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
        arg0->countdown = 0;
        return;
    }
    arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, 0x12C, (s16) D_80141168_type01BodyBox.vx, (s16) D_80141168_type01BodyBox.vy, (s16) D_80141168_type01BodyBox.vz, 1, 0x203);
}
