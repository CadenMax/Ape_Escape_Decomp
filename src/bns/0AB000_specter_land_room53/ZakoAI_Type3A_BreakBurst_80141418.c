#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec4s;

extern void func_800A3820(void *dst, s32 val, s32 len);
extern void Gimmick_DebrisSpawn_80140D88(Vec4s *p, s32 arg1);
extern void Effect_Spawn_80069918(s32 id, Vec4s *p);
extern void Effect_SpawnGlow_8006EDD8(Vec4s *p, s32 a, s32 b, s32 c);

void ZakoAI_Type3A_BreakBurst_80141418(s16 x, s16 y, s16 z) {
    Vec4s pos;

    func_800A3820(&pos, 0, 8);
    pos.x = x;
    pos.y = y - 0x60;
    pos.z = z;
    Gimmick_DebrisSpawn_80140D88(&pos, 0x10);
    Effect_Spawn_80069918(0x112, &pos);
    Effect_SpawnGlow_8006EDD8(&pos, 5, 0x80, 0);
}
