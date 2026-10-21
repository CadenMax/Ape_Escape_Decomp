#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern u8 D_80141064_type04SmashChunks[];
extern u8 D_800B1DB0_ringTemplate3[];
extern void Obj_PlaySE_80055424(Zako *, int);
extern void Effect_SpawnChunks_80070310(SVECTOR *, u8 *);
extern void Camera_Shake_80048A20(int);
extern void Effect_Spawn_80069918(int, SVECTOR *);
extern void Effect_SpawnRings_800702E4(SVECTOR *, u8 *, int, int, s16 *);

void ZakoAI_Type04_SmashEffect_8013D040(Zako *e) {
    SVECTOR pos;
    SVECTOR p2;
    s32 i;

    pos.vx = e->posX + (e->dir.vx * 5 >> 5);
    pos.vy = e->posY;
    pos.vz = e->posZ + (e->dir.vz * 5 >> 5);
    Obj_PlaySE_80055424(e, 0x4D);
    Effect_SpawnChunks_80070310(&pos, D_80141064_type04SmashChunks);
    Camera_Shake_80048A20(2);

    for (i = 0; i < 0x20; i++) {
        p2.vx = pos.vx + ((((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)) >> 8) - 0x80) * 4;
        p2.vy = pos.vy + ((((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)) >> 8) - 0x80) * 4;
        p2.vz = pos.vz + ((((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)) >> 8) - 0x80) * 4;
        Effect_Spawn_80069918(6, &p2);
    }

    Effect_Spawn_80069918(0x113, &pos);
    Effect_SpawnRings_800702E4(&pos, D_800B1DB0_ringTemplate3, 2, 0, &e->dir.vx);
}
