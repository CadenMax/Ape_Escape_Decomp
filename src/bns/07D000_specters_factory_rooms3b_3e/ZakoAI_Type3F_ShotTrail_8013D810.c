#include "ctx.h"

extern void Effect_Spawn_80069918(int, SVECTOR *);

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Unk8013D810;

void ZakoAI_Type3F_ShotTrail_8013D810(Unk8013D810 *pos) {
    SVECTOR v;

    v.vx = pos->unk0;
    v.vy = pos->unk2;
    v.vz = pos->unk4;
    Effect_Spawn_80069918(4, &v);
}
