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

void ZakoAI_Type3F_Explode_8013EADC(Zako *arg0) {
    SVECTOR sp10;

    sp10.vx = arg0->posX;
    sp10.vy = arg0->posY;
    sp10.vz = arg0->posZ;
    Effect_SpawnChunks_80070310(&sp10, D_80141AF8_explodeChunks);
    Effect_SpawnChunks_80070310(&sp10, &D_80141AF8_explodeChunks[0xC]);
    Obj_PlaySE_80055424(arg0, 0x4D);
    Effect_Explosion_8006B450(arg0->posX, arg0->posY, arg0->posZ);
    arg0->state = 0x15;
    arg0->size = 0;
    arg0->status = 1;
    Obj_Countdown_800558AC(arg0, 0x3C);
    ZakoAI_Type3F_SpawnDebris_8013E388(arg0);
    Zako_DropItems_8005218C(arg0);
    Zako_DisableCollision_80051E54(arg0);
}
