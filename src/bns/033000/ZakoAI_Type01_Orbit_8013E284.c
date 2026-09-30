#include "ctx.h"
#include "zako.h"

extern s32 D_8014115C_type01OrbitRadius;
extern s32 Zako_AnimPhaseWave_80056030(Zako *, s32, s32, s32);
extern void Zako_OrbitPoint_80056258(Zako *, s32, s32, s32, s32);

void ZakoAI_Type01_Orbit_8013E284(Zako *arg0) {
    s32 tmp;
    tmp = (s16) Zako_AnimPhaseWave_80056030(arg0, 5, 2, 6);
    Zako_OrbitPoint_80056258(arg0, arg0->homeX, arg0->homeZ, D_8014115C_type01OrbitRadius, tmp);
}
