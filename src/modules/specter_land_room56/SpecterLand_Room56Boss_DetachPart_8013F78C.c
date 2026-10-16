#include "ctx.h"
#include "room56boss.h"

extern u16 D_800AE9D0_rand1;
extern u8 D_80144068_impactRing[];

extern void Effect_SpawnGlow_8006EDD8(void *, s32, s32, s32);
extern void Effect_SpawnRings_800702E4(void *, void *, s32, s32, s16 *);
extern void Effect_Spawn_80069918(s32, void *);

void SpecterLand_Room56Boss_DetachPart_8013F78C(Room56BossPart *part, s16 velX, s16 velY, s16 velZ) {
    s16 rot[3];
    void *pos;

    pos = &part->base;
    part->velX = velX;
    part->velY = velY;
    part->velZ = velZ;
    part->attach = 2;
    part->fallFrames = 0;
    Effect_SpawnGlow_8006EDD8(pos, 0, 0x300, 0);
    rot[0] = ((D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1) >> 4) & 0xFF0;
    rot[1] = ((D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1) >> 4) & 0xFF0;
    rot[2] = ((D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1) >> 4) & 0xFF0;
    Effect_SpawnRings_800702E4(pos, D_80144068_impactRing, 1, 0, rot);
    Effect_Spawn_80069918(0x109, pos);
}
