#include "ctx.h"
#include "zako.h"

extern void Effect_SpawnSmokeStill_8006D5C8(SVECTOR *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type0D_MoveShot_80142218(Zako *z) {
    SVECTOR pos;

    if (z->unk8F != 0) {
        z->unk8F = z->unk8F + 1;
        z->unkBC = z->unkBC + z->velX;
        z->unkBE = z->unkBE + z->velY;
        z->unkC0 = z->unkC0 + z->velZ;
        pos.vx = z->unkBC;
        pos.vy = z->unkBE;
        pos.vz = z->unkC0;
        Effect_SpawnSmokeStill_8006D5C8(&pos);
        z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0x50, pos.vx, pos.vy, pos.vz, z->attack, z->collFlags);
        if (z->unk8F >= 0x33) {
            z->unk8F = 0;
        }
    }
}
