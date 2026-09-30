#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern void func_8013DC78(Vec3s *, Vec3s *, s32);

void func_8013DF40(Zako *e) {
    Vec3s pos;
    Vec3s rot;

    rot.x = e->dir.vx / 48;
    rot.y = 0;
    rot.z = e->dir.vz / 48;
    pos.x = e->posX + ((e->dir.vx * 85) >> 11);
    pos.y = e->posY - 90;
    pos.z = e->posZ + ((e->dir.vz * 85) >> 11);
    func_8013DC78(&pos, &rot, e->slot);
}
