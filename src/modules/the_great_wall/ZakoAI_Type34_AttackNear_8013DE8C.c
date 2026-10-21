#include "ctx.h"
#include "zako.h"

extern int Player_WithinXZ_80057114(int, int, int);
extern void Zako_AddHitSphereNear_80058240(Zako *, int, int, int, int, int, int);

void ZakoAI_Type34_AttackNear_8013DE8C(Zako *actor)
{
    if (actor->anim == 4) {
        if (actor->animFrame == actor->animTable[actor->anim * 2 + 1]) {
            actor->anim = 2;
            actor->animFrame = actor->animTable[4];
        }
    } else if (Player_WithinXZ_80057114(actor->posX, actor->posZ, 200)) {
        actor->anim = 4;
        actor->animFrame = actor->animTable[8];
    }

    Zako_AddHitSphereNear_80058240(actor, 100, (short)actor->posX, actor->rootTrans[1],
                  (short)actor->posZ, 1, 0x202);
}
