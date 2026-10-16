#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec4s;

extern void memset(void *dst, s32 val, s32 len);
extern void Mechanism_DebrisSpawn_80140D88(Vec4s *p, s32 arg1);
extern void Effect_Spawn_80069918(s32 id, Vec4s *p);
extern void Effect_SpawnGlow_8006EDD8(Vec4s *p, s32 a, s32 b, s32 c);

// Called from main's handler for types 0x3A and 0x43 (ZakoAI_Type3A_43) in rooms other than 0x51/0x52. Same C as the
// 0x8013D6B8 burst in bns.0A3000 (DefeatBurst) and bns.0B9000 (BreakBurst); each calls its own module's debris spawner.
void ZakoAI_Type3A_BreakBurst_80141418(s16 x, s16 y, s16 z) {
    Vec4s pos;

    memset(&pos, 0, 8);
    pos.x = x;
    pos.y = y - 0x60;
    pos.z = z;
    Mechanism_DebrisSpawn_80140D88(&pos, 0x10);
    Effect_Spawn_80069918(0x112, &pos);
    Effect_SpawnGlow_8006EDD8(&pos, 5, 0x80, 0);
}
