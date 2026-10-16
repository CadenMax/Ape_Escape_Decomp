#include "ctx.h"
#include "finalget.h"

typedef struct UnkVec {
    u16 x;
    u16 y;
    u16 z;
    u16 w;
} UnkVec;

extern FinalGetShockwave D_801427A0_shockwave[];
extern void VectorNormalSS(s16 *a, s16 *b);

void FinalGet_ShockwaveFire_8013E044(UnkVec *pos) {
    FinalGetShockwave *wave;
    s32 i;
    s32 flag;
    s32 offXZ;
    s32 offY;

    i = 0;
    flag = 1;
    offXZ = -0x100;
    offY = -0xA00;
    wave = D_801427A0_shockwave;
    for (; i >= 0; i--, wave++) {
        if (wave->state == 0) {
            wave->state = flag;
            wave->timer = 0;
            wave->ring = 0;
            wave->pos.vx = pos->x;
            wave->pos.vy = pos->y;
            wave->pos.vz = pos->z;
            *(UnkVec *)&wave->start = *pos;
            wave->vx = offXZ - pos->x;
            wave->vy = offY - pos->y;
            wave->vz = offXZ - pos->z;
            VectorNormalSS(&wave->vx, &wave->vx);
            return;
        }
    }
}
