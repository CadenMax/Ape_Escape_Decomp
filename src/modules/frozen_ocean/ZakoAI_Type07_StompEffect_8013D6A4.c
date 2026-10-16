#include "ctx.h"
#include "zako.h"

extern u8 D_801409C0_type07StompRings[];
extern u8 D_80140A68_type07StompChunks[];

extern void Effect_SpawnRings_800702E4(s16 *pos, void *arg1, s32 arg2, s32 arg3, s32 arg4);
extern void Effect_SpawnChunks_80070310(s16 *pos, void *arg1);
extern void Zako_ShakeCamera_800553EC(Zako *e, s32 arg1);
extern void Obj_PlaySE_80055424(Zako *e, s32 arg1);

void ZakoAI_Type07_StompEffect_8013D6A4(Zako *e) {
    s16 pos[3];

    pos[0] = e->posX + ((e->dir.vx * 0x19) >> 8);
    pos[1] = e->posY - 0x40;
    pos[2] = e->posZ + ((e->dir.vz * 0x19) >> 8);
    Effect_SpawnRings_800702E4(pos, D_801409C0_type07StompRings, 1, 0, 0);
    Effect_SpawnRings_800702E4(pos, D_801409C0_type07StompRings + 0x54, 1, 0, 0);
    Effect_SpawnChunks_80070310(pos, D_80140A68_type07StompChunks);
    Zako_ShakeCamera_800553EC(e, 2);
    Obj_PlaySE_80055424(e, 0x79);
}
