#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern void Effect_Spawn_80069918(int, Vec3s *);

void ZakoAI_Type4F_SpawnTrailEffect_8013E7D8(Zako *arg0) {
    Vec3s sp10;

    if (arg0->size != 0) {
        sp10.x = arg0->posX;
        sp10.y = arg0->posY - 0xAA;
        sp10.z = arg0->posZ;
        Effect_Spawn_80069918(0x10B, &sp10);
    }
}
