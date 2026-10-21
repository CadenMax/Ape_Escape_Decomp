#include "ctx.h"
#include "zako.h"

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
} Entry;

extern Entry *Collision_GetShape_800721D0(s32);
extern void Zako_TakeDamage_800525C0(Zako *, Entry *);
extern void ZakoAI_Type6C_StopLoopSE_8013E26C(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Obj_Countdown_800558AC(Zako *, s32);

void ZakoAI_Type6C_CheckHit_8013EB3C(Zako *z) {
    Entry *entry;

    if (z->unk8F != 0) {
        z->unk8F--;
        return;
    }

    if (z->state == 9) {
        return;
    }

    if (z->contact >> 28 == 0xB) {
        entry = Collision_GetShape_800721D0((u16)z->contact & 0xFFF);
        if ((entry->unk24 & 0xFF00) != 0xD00) {
            Zako_TakeDamage_800525C0(z, entry);
            z->hitFlash = 0x14;
            ZakoAI_Type6C_StopLoopSE_8013E26C(z);
            Zako_PlayHitEffect_80052884(z);

            if (z->life != 0) {
                z->state = 9;
                z->anim = 0xB;
                z->animFrame = z->animTable[0x16];
            } else {
                z->state = 0xA;
                z->anim = 1;
                z->animFrame = z->animTable[2];
                Zako_DisableCollision_80051E54(z);
                Obj_Countdown_800558AC(z, 0x3C);
            }
        }
    }
}
