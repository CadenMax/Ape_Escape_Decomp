#include "ctx.h"

typedef struct {
    u16 x;                              // shot position x
    u16 y;                              // shot position y
    u16 z;                              // shot position z
} Struct8013D9CC;

extern void Effect_Spawn_80069918(int, Struct8013D9CC *);

void ZakoAI_Type42_ShotBurst_8013D9CC(Struct8013D9CC *pos) {
    Struct8013D9CC v;

    v.x = pos->x;
    v.y = pos->y;
    v.z = pos->z;
    Effect_Spawn_80069918(0x102, &v);
}
