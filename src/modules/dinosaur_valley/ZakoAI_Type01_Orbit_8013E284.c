#include "ctx.h"
#include "zako.h"

extern s32 D_8014115C_type01OrbitRadius;
extern s32 Zako_AnimPhaseWave_80056030(Zako *, s32, s32, s32);
extern void Zako_OrbitPoint_80056258(Zako *, s32, s32, s32, s32);

void ZakoAI_Type01_Orbit_8013E284(Zako *z) {
    s32 phase;
    phase = (s16) Zako_AnimPhaseWave_80056030(z, 5, 2, 6);
    Zako_OrbitPoint_80056258(z, z->homeX, z->homeZ, D_8014115C_type01OrbitRadius, phase);
}
