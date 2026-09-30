#include "ctx.h"
#include "zako.h"

extern void Effect_SpawnSmokeStill_8006D5C8(SVECTOR *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type0D_MoveShot_80142218(Zako *arg0) {
    SVECTOR sp20;

    if (arg0->unk8F != 0) {
        arg0->unk8F = arg0->unk8F + 1;
        arg0->unkBC = arg0->unkBC + arg0->velX;
        arg0->unkBE = arg0->unkBE + arg0->velY;
        arg0->unkC0 = arg0->unkC0 + arg0->velZ;
        sp20.vx = arg0->unkBC;
        sp20.vy = arg0->unkBE;
        sp20.vz = arg0->unkC0;
        Effect_SpawnSmokeStill_8006D5C8(&sp20);
        arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, 0x50, sp20.vx, sp20.vy, sp20.vz, arg0->attack, arg0->collFlags);
        if (arg0->unk8F >= 0x33) {
            arg0->unk8F = 0;
        }
    }
}
