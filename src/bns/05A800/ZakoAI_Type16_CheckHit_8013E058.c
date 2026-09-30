#include "ctx.h"
#include "zako.h"

extern s32 Collision_GetShape_800721D0(s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern s32 Zako_TakeDamage_800525C0(Zako *, s32);
extern void Zako_ApplyKnockback_8005242C(Zako *, s32);
extern void Zako_PlayHitFX_80052884(Zako *);
extern void ZakoAI_Type16_StartHurt_8013DF60(Zako *);

s32 ZakoAI_Type16_CheckHit_8013E058(Zako *arg0) {
    s32 t;

    if (arg0->life == 0 || arg0->state == 1 || arg0->state == 0xB) {
        return 0;
    }
    if ((arg0->contact >> 28) == 0xB) {
        t = Collision_GetShape_800721D0((u16)arg0->contact & 0xFFF);
        Zako_DisableCollision_80051E54(arg0);
        if (Zako_TakeDamage_800525C0(arg0, t) != 0) {
            Zako_ApplyKnockback_8005242C(arg0, t);
            Zako_PlayHitFX_80052884(arg0);
            arg0->anim = 2;
            arg0->animFrame = arg0->animTable[4];
            arg0->contact = 0;
            return 1;
        }
        ZakoAI_Type16_StartHurt_8013DF60(arg0);
        arg0->contact = 0;
        return 0;
    }
}
