#include "ctx.h"
#include "zako.h"

// the two attach points at 0x74/0x78 (Zako attach0/attach1)
typedef struct AttachPoints {
    SVECTOR *p[2];
} AttachPoints;

void ZakoAI_Type50_FollowParent_8013F56C(Zako *actor, Zako *parent)
{
    int side = actor->unk8F;
    SVECTOR *position = ((AttachPoints *)&parent->attach0)->p[side];
    int x = (parent->dir.vz * 95) >> 11;
    int z = -((parent->dir.vx * 95) >> 11);

    if (side) {
        actor->posX = position->vx - x;
        actor->posZ = position->vz - z;
    } else {
        actor->posX = position->vx + x;
        actor->posZ = position->vz + z;
    }

    actor->posY = position->vy + 300;
}
