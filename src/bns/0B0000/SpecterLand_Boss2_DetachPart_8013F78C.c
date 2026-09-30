#include "ctx.h"

typedef struct Thing {
    u8 unk00[0x74];
    u8 unk74[0x18];
    s8 unk8C;
    u8 unk8D[3];
    s16 unk90;
    s16 unk92;
    s16 unk94;
    s16 unk96;
} Thing;

extern u16 D_800AE9D0_rand1;
extern u8 D_80144068_dustRing[];

extern void Effect_SpawnGlow_8006EDD8(void *, s32, s32, s32);
extern void Effect_SpawnRings_800702E4(void *, void *, s32, s32, s16 *);
extern void Effect_Spawn_80069918(s32, void *);

void SpecterLand_Boss2_DetachPart_8013F78C(Thing *part, s16 arg1, s16 arg2, s16 arg3) {
    s16 rot[3];
    void *pos;

    pos = part->unk74;
    part->unk90 = arg1;
    part->unk92 = arg2;
    part->unk94 = arg3;
    part->unk8C = 2;
    part->unk96 = 0;
    Effect_SpawnGlow_8006EDD8(pos, 0, 0x300, 0);
    rot[0] = ((D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1) >> 4) & 0xFF0;
    rot[1] = ((D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1) >> 4) & 0xFF0;
    rot[2] = ((D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1) >> 4) & 0xFF0;
    Effect_SpawnRings_800702E4(pos, D_80144068_dustRing, 1, 0, rot);
    Effect_Spawn_80069918(0x109, pos);
}
