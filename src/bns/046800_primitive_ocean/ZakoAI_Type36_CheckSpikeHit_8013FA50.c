#include "ctx.h"
#include "zako.h"

typedef struct Unk800721D0 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
} Unk800721D0;

extern Unk800721D0 *Collision_GetShape_800721D0(s32);
extern void Zako_TakeDamage_800525C0(Zako *, Unk800721D0 *);
extern void Zako_SpawnHitEffect_800573C0(Zako *, s16, s16, s16);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type36_Wreck_8013F984(Zako *);
extern void ZakoAI_Type36_WreckFx_8013F9D4(Zako *);

s32 ZakoAI_Type36_CheckSpikeHit_8013FA50(Zako *z) {
    Unk800721D0 *shape;

    if ((z->contact >> 0x1C) != 0xB) {
        return 0;
    }
    shape = Collision_GetShape_800721D0((u16)z->contact & 0xFFF);
    Zako_TakeDamage_800525C0(z, shape);
    Zako_SpawnHitEffect_800573C0(z, (s16) (shape->unk0 - z->posX), (s16) (z->posY - shape->unk4), (s16) (shape->unk8 - z->posZ));
    Obj_PlaySE_80055424(z, 0x60);
    if (z->life != 0) {
        z->hitFlash = 0x14;
        z->state = 5;
        z->anim = 2;
        z->animFrame = z->animTable[4];
    } else {
        ZakoAI_Type36_Wreck_8013F984(z);
        ZakoAI_Type36_WreckFx_8013F9D4(z);
    }
    return 1;
}
