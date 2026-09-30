#include "ctx.h"
#include "zako.h"

extern u8 D_80141AF8_explodeChunks[];

extern void Effect_SpawnChunks_80070310(SVECTOR *, u8 *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Effect_Explosion_8006B450(s16, s16, s16);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type3F_SpawnDebris_8013E388(Zako *);
extern void Zako_DropItems_8005218C(Zako *);
extern void Zako_DisableCollision_80051E54(Zako *);

void ZakoAI_Type3F_Explode_8013EADC(Zako *z) {
    SVECTOR pos;

    pos.vx = z->posX;
    pos.vy = z->posY;
    pos.vz = z->posZ;
    Effect_SpawnChunks_80070310(&pos, D_80141AF8_explodeChunks);
    Effect_SpawnChunks_80070310(&pos, &D_80141AF8_explodeChunks[0xC]);
    Obj_PlaySE_80055424(z, 0x4D);
    Effect_Explosion_8006B450(z->posX, z->posY, z->posZ);
    z->state = 0x15;
    z->size = 0;
    z->status = 1;
    Obj_Countdown_800558AC(z, 0x3C);
    ZakoAI_Type3F_SpawnDebris_8013E388(z);
    Zako_DropItems_8005218C(z);
    Zako_DisableCollision_80051E54(z);
}
