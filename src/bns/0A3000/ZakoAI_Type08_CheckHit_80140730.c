#include "ctx.h"
#include "zako.h"

typedef struct Ent80140730 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u8 padA[0x24 - 0xA];
    s16 unk24;
} Ent80140730;

extern Ent80140730 *Collision_GetShape_800721D0(int);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitFX_80052884(Zako *);
extern void Zako_SpawnDeflectSparks_8005746C(Zako *, s16, s16, s16);
extern void Obj_PlaySE_80055424(Zako *, int);

s32 ZakoAI_Type08_CheckHit_80140730(Zako *arg0) {
    Ent80140730 *temp;

    if ((arg0->contact >> 0x1C) == 0xB) {
        temp = Collision_GetShape_800721D0((u16)arg0->contact & 0xFFF);
        if ((arg0->state != 1) || ((temp->unk24 & 0xFF00) == 0x800)) {
            Zako_TakeHit_80052600(arg0);
            Zako_PlayHitFX_80052884(arg0);
            return 1;
        }
        Zako_SpawnDeflectSparks_8005746C(arg0, (s16)(temp->unk0 - arg0->posX), (s16)(arg0->posY - temp->unk4), (s16)(temp->unk8 - arg0->posZ));
        Obj_PlaySE_80055424(arg0, 0x67);
        return 0;
    }
    return 0;
}
