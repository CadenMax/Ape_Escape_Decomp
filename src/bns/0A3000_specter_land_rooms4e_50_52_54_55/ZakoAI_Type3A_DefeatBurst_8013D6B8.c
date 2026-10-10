#include "ctx.h"

typedef struct {
    s16 x;                              // burst position x
    s16 y;                              // burst position y
    s16 z;                              // burst position z
    s16 unk6;
} Struct8013D6B8;

extern void memset(void *, s32, s32);
extern void SpecterLand_AddDebris_8013D028(Struct8013D6B8 *, s32);
extern void Effect_Spawn_80069918(s32, Struct8013D6B8 *);
extern void Effect_SpawnGlow_8006EDD8(Struct8013D6B8 *, s32, s32, s32);

// Main's handler for types 0x3A and 0x43 (ZakoAI_Type3A_43) calls 0x8013D6B8 in rooms 0x51 and 0x52 and 0x80141418 in other rooms; this module's copy runs in room 0x52. bns.0B9000 (room 0x51) has the same function at the same address, and bns.0AB000 has it at 0x80141418.
void ZakoAI_Type3A_DefeatBurst_8013D6B8(s16 x, s32 y, s16 z) {
    Struct8013D6B8 pos;

    memset(&pos, 0, 8);
    pos.x = x;
    pos.y = y - 0x60;
    pos.z = z;
    SpecterLand_AddDebris_8013D028(&pos, 0x10);
    Effect_Spawn_80069918(0x112, &pos);
    Effect_SpawnGlow_8006EDD8(&pos, 5, 0x80, 0);
}
