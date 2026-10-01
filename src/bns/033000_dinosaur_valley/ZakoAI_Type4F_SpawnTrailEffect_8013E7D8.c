#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern void Effect_Spawn_80069918(int, Vec3s *);

void ZakoAI_Type4F_SpawnTrailEffect_8013E7D8(Zako *z) {
    Vec3s pos;

    if (z->size != 0) {
        pos.x = z->posX;
        pos.y = z->posY - 0xAA;
        pos.z = z->posZ;
        Effect_Spawn_80069918(0x10B, &pos);
    }
}
