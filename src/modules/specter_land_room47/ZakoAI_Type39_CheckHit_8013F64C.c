#include "ctx.h"
#include "zako.h"

extern int D_80140D40_hittable;
extern int Player_WithinXZ_80057114(int, int, int);
extern int Collision_GetShape_800721D0(int);
extern void Zako_TakeDamage_800525C0(Zako *, int);
extern void ZakoAI_Type39_StartTurn_8013F5F8(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern void SpecterLand_BurstFlashRings_8013D180(Zako *, int, int, int);

void ZakoAI_Type39_CheckHit_8013F64C(Zako *actor)
{
    if (D_80140D40_hittable && (actor->contact >> 28) == 11 &&
        Player_WithinXZ_80057114(actor->homeX, actor->homeZ, actor->areaRadius)) {
        Zako_TakeDamage_800525C0(actor, Collision_GetShape_800721D0((unsigned short)actor->contact & 0xFFF));
        ZakoAI_Type39_StartTurn_8013F5F8(actor);
        D_80140D40_hittable = 0;
        actor->turnLeft = 0;
        actor->hitFlash = 20;
        Zako_PlayHitEffect_80052884(actor);
        SpecterLand_BurstFlashRings_8013D180(actor, 0, 0, 0);
    }
}
