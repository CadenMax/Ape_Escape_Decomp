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

s32 ZakoAI_Type36_CheckSpikeHit_8013FA50(Zako *arg0) {
    Unk800721D0 *temp_v0;

    if ((arg0->contact >> 0x1C) != 0xB) {
        return 0;
    }
    temp_v0 = Collision_GetShape_800721D0((u16)arg0->contact & 0xFFF);
    Zako_TakeDamage_800525C0(arg0, temp_v0);
    Zako_SpawnHitEffect_800573C0(arg0, (s16) (temp_v0->unk0 - arg0->posX), (s16) (arg0->posY - temp_v0->unk4), (s16) (temp_v0->unk8 - arg0->posZ));
    Obj_PlaySE_80055424(arg0, 0x60);
    if (arg0->life != 0) {
        arg0->hitFlash = 0x14;
        arg0->state = 5;
        arg0->anim = 2;
        arg0->animFrame = arg0->animTable[4];
    } else {
        ZakoAI_Type36_Wreck_8013F984(arg0);
        ZakoAI_Type36_WreckFx_8013F9D4(arg0);
    }
    return 1;
}
