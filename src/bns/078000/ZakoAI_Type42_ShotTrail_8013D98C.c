#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Vec3s;

extern void Effect_Spawn_80069918(s32, Vec3s *);

void ZakoAI_Type42_ShotTrail_8013D98C(Vec3s *arg0) {
    Vec3s sp10;

    sp10.unk0 = arg0->unk0;
    sp10.unk2 = arg0->unk2;
    sp10.unk4 = arg0->unk4;
    Effect_Spawn_80069918(4, &sp10);
}
