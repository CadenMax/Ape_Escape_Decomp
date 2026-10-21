#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type0A_MoveToPathPoint_8013DBAC(Zako *, s16);
extern void ZakoAI_Type0A_StartDecelerate_8013DB6C(Zako *);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Zako_WalkToXZ_80055AC0(Zako *, s16, s16, s16);
extern void ZakoAI_Type0A_Bob_8013DAD8(Zako *);

s32 ZakoAI_Type0A_Patrol_8013DC34(Zako *z, s16 speed) {
    s32 arrived;

    arrived = 0;

    if (z->pathLen != 0) {
        if (ZakoAI_Type0A_MoveToPathPoint_8013DBAC(z, speed) != 0) {
            ZakoAI_Type0A_StartDecelerate_8013DB6C(z);
            arrived = 1;
        }

        Obj_ApplyVelocity_80055510(z);
    } else {
        if (Zako_WalkToXZ_80055AC0(z, z->unkBC, z->unkC0, speed) != 0) {
            ZakoAI_Type0A_StartDecelerate_8013DB6C(z);
            arrived = 1;
        }

        ZakoAI_Type0A_Bob_8013DAD8(z);
        z->posX = z->posX + z->velX;
        z->posZ = z->posZ + z->velZ;
    }

    return arrived;
}
