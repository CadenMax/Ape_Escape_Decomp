#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Vec3s;

extern void Effect_Spawn_80069918(s32, Vec3s *);

void ZakoAI_Type42_ShotTrail_8013D98C(Vec3s *pos) {
    Vec3s v;

    v.unk0 = pos->unk0;
    v.unk2 = pos->unk2;
    v.unk4 = pos->unk4;
    Effect_Spawn_80069918(4, &v);
}
