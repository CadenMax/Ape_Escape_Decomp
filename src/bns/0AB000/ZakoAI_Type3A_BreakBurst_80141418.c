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

void ZakoAI_Type3A_BreakBurst_80141418(s16 arg0, s16 arg1, s16 arg2) {
    Vec4s sp10;

    func_800A3820(&sp10, 0, 8);
    sp10.x = arg0;
    sp10.y = arg1 - 0x60;
    sp10.z = arg2;
    Gimmick_DebrisSpawn_80140D88(&sp10, 0x10);
    Effect_Spawn_80069918(0x112, &sp10);
    Effect_SpawnGlow_8006EDD8(&sp10, 5, 0x80, 0);
}
