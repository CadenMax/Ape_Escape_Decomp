#include "ctx.h"
#include "zako.h"

extern s32 Collision_GetShape_800721D0(s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern s32 Zako_TakeDamage_800525C0(Zako *, s32);
extern void Zako_ApplyKnockback_8005242C(Zako *, s32);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern void ZakoAI_Type16_StartHurt_8013DF60(Zako *);

s32 ZakoAI_Type16_CheckHit_8013E058(Zako *z) {
    s32 shape;

    if (z->life == 0 || z->state == 1 || z->state == 0xB) {
        return 0;
    }

    if ((z->contact >> 28) == 0xB) {
        shape = Collision_GetShape_800721D0((u16)z->contact & 0xFFF);
        Zako_DisableCollision_80051E54(z);

        if (Zako_TakeDamage_800525C0(z, shape) != 0) {
            Zako_ApplyKnockback_8005242C(z, shape);
            Zako_PlayHitEffect_80052884(z);
            z->anim = 2;
            z->animFrame = z->animTable[4];
            z->contact = 0;
            return 1;
        }

        ZakoAI_Type16_StartHurt_8013DF60(z);
        z->contact = 0;
        return 0;
    }
}
