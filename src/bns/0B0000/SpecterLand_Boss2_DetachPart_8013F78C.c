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

void SpecterLand_Boss2_DetachPart_8013F78C(Thing *arg0, s16 arg1, s16 arg2, s16 arg3) {
    s16 sp18[3];
    void *temp_s0;

    temp_s0 = arg0->unk74;
    arg0->unk90 = arg1;
    arg0->unk92 = arg2;
    arg0->unk94 = arg3;
    arg0->unk8C = 2;
    arg0->unk96 = 0;
    Effect_SpawnGlow_8006EDD8(temp_s0, 0, 0x300, 0);
    sp18[0] = ((D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1) >> 4) & 0xFF0;
    sp18[1] = ((D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1) >> 4) & 0xFF0;
    sp18[2] = ((D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1) >> 4) & 0xFF0;
    Effect_SpawnRings_800702E4(temp_s0, D_80144068_dustRing, 1, 0, sp18);
    Effect_Spawn_80069918(0x109, temp_s0);
}
