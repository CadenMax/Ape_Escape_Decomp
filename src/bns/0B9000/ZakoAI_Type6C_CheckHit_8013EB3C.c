#include "ctx.h"
#include "zako.h"

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
} Entry;

extern Entry *Collision_GetShape_800721D0(s32);
extern void Zako_TakeDamage_800525C0(Zako *, Entry *);
extern void ZakoAI_Type6C_StopLoopSE_8013E26C(Zako *);
extern void Zako_PlayHitFX_80052884(Zako *);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Obj_Countdown_800558AC(Zako *, s32);

void ZakoAI_Type6C_CheckHit_8013EB3C(Zako *arg0) {
    Entry *entry;

    if (arg0->unk8F != 0) {
        arg0->unk8F--;
        return;
    }
    if (arg0->state == 9) {
        return;
    }
    if (arg0->contact >> 28 == 0xB) {
        entry = Collision_GetShape_800721D0((u16)arg0->contact & 0xFFF);
        if ((entry->unk24 & 0xFF00) != 0xD00) {
            Zako_TakeDamage_800525C0(arg0, entry);
            arg0->hitFlash = 0x14;
            ZakoAI_Type6C_StopLoopSE_8013E26C(arg0);
            Zako_PlayHitFX_80052884(arg0);
            if (arg0->life != 0) {
                arg0->state = 9;
                arg0->anim = 0xB;
                arg0->animFrame = arg0->animTable[0x16];
            } else {
                arg0->state = 0xA;
                arg0->anim = 1;
                arg0->animFrame = arg0->animTable[2];
                Zako_DisableCollision_80051E54(arg0);
                Obj_Countdown_800558AC(arg0, 0x3C);
            }
        }
    }
}
