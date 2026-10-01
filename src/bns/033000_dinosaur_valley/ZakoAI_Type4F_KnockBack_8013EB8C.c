#include "ctx.h"
#include "zako.h"

extern int Collision_GetShape_800721D0(int);
extern void Zako_ApplyKnockback_8005242C(Zako *, int);
extern void Sound_PlaySE_800878D0(int);

void ZakoAI_Type4F_KnockBack_8013EB8C(Zako *z) {
    if ((z->contact >> 0x1C) == 0xB) {
        Zako_ApplyKnockback_8005242C(z, Collision_GetShape_800721D0(*(u16 *)&z->contact & 0xFFF));
        Sound_PlaySE_800878D0(0x5F);
        Sound_PlaySE_800878D0(0x15);
    }
}
