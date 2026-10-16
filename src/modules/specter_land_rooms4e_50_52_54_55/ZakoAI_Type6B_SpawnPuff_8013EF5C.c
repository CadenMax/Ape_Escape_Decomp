#include "ctx.h"
#include "zakoshots.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern s32 ZakoAI_Type6B_FindFreePuff_8013EF20(void);
extern ZakoType6BPuff D_80144A28_type6BPuffs[];

void ZakoAI_Type6B_SpawnPuff_8013EF5C(Vec3s *pos, Vec3s *vel, s8 slot, s8 kind) {
    s32 idx;
    ZakoType6BPuff *p;

    idx = ZakoAI_Type6B_FindFreePuff_8013EF20();
    if (idx != -1) {
        p = &D_80144A28_type6BPuffs[idx];
        p->x = pos->x;
        p->y = pos->y;
        p->z = pos->z;
        p->vx = vel->x;
        p->vy = vel->y;
        p->vz = vel->z;
        p->life = 8;
        p->owner = slot;
        p->hurts = kind;
    }
}
