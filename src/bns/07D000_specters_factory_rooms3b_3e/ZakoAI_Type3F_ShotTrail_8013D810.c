#include "ctx.h"

extern void Effect_Spawn_80069918(int, SVECTOR *);

typedef struct {
    u16 x;                              // shot position x
    u16 y;                              // shot position y
    u16 z;                              // shot position z
} Unk8013D810;

void ZakoAI_Type3F_ShotTrail_8013D810(Unk8013D810 *pos) {
    SVECTOR v;

    v.vx = pos->x;
    v.vy = pos->y;
    v.vz = pos->z;
    Effect_Spawn_80069918(4, &v);
}
