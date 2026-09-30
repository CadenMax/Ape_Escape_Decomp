#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct8013D6B8;

extern void func_800A3820(void *, s32, s32);
extern void Gimmick_DebrisSpawn_8013D028(Struct8013D6B8 *, s32);
extern void Effect_Spawn_80069918(s32, Struct8013D6B8 *);
extern void Effect_SpawnGlow_8006EDD8(Struct8013D6B8 *, s32, s32, s32);

void ZakoAI_Type3A_BreakBurst_8013D6B8(s16 arg0, s32 arg1, s16 arg2) {
    Struct8013D6B8 sp10;

    func_800A3820(&sp10, 0, 8);
    sp10.unk0 = arg0;
    sp10.unk2 = arg1 - 0x60;
    sp10.unk4 = arg2;
    Gimmick_DebrisSpawn_8013D028(&sp10, 0x10);
    Effect_Spawn_80069918(0x112, &sp10);
    Effect_SpawnGlow_8006EDD8(&sp10, 5, 0x80, 0);
}
