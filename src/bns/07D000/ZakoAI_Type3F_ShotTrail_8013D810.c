#include "ctx.h"

extern void Effect_Spawn_80069918(int, SVECTOR *);

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Unk8013D810;

void ZakoAI_Type3F_ShotTrail_8013D810(Unk8013D810 *arg0) {
    SVECTOR sp10;

    sp10.vx = arg0->unk0;
    sp10.vy = arg0->unk2;
    sp10.vz = arg0->unk4;
    Effect_Spawn_80069918(4, &sp10);
}
