#include "ctx.h"

typedef struct {
    s16 x;                              // burst position x
    s16 y;                              // burst position y
    s16 z;                              // burst position z
    s16 unk6;
} Struct8013D6B8;

extern void func_800A3820(void *, s32, s32);
extern void Gimmick_DebrisSpawn_8013D028(Struct8013D6B8 *, s32);
extern void Effect_Spawn_80069918(s32, Struct8013D6B8 *);
extern void Effect_SpawnGlow_8006EDD8(Struct8013D6B8 *, s32, s32, s32);

void ZakoAI_Type3A_BreakBurst_8013D6B8(s16 x, s32 y, s16 z) {
    Struct8013D6B8 pos;

    func_800A3820(&pos, 0, 8);
    pos.x = x;
    pos.y = y - 0x60;
    pos.z = z;
    Gimmick_DebrisSpawn_8013D028(&pos, 0x10);
    Effect_Spawn_80069918(0x112, &pos);
    Effect_SpawnGlow_8006EDD8(&pos, 5, 0x80, 0);
}
