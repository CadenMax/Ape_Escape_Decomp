#include "ctx.h"
#include "zako.h"

typedef struct EntityB {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ u16 unk04;
    /* 0x06 */ u16 unk06;
    /* 0x08 */ u16 unk08;
    /* 0x0A */ u8 pad0A[0x24 - 0x0A];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ u16 unk26;
} EntityB;

typedef struct AnimEntry {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 unk02;
} AnimEntry;

extern EntityB *Collision_GetShape_800721D0(int);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitFX_80052884(Zako *);
extern void Obj_PlaySE_80055424(Zako *, int);
extern void Zako_SpawnDeflectSparks_8005746C(Zako *, s16, s16, s16);

void ZakoAI_Type48_CheckHit_80140DAC(Zako *z) {
    EntityB *shape;

    if ((z->contact >> 28) == 0xB) {
        shape = Collision_GetShape_800721D0(((u16) z->contact) & 0xFFF);
        if ((shape->unk24 & 0xFF00) == 0x800) {
            z->prevAnim = z->anim;
            z->anim = z->hitAnim;
            z->animFrame = ((AnimEntry *)z->animTable)[z->anim].unk00;
            Zako_TakeHit_80052600(z);
            Zako_PlayHitFX_80052884(z);
            return;
        }
        Obj_PlaySE_80055424(z, 0x67);
        Zako_SpawnDeflectSparks_8005746C(z, (s16) (shape->unk00 - z->posX), (s16) (z->posY - shape->unk04), (s16) (shape->unk08 - z->posZ));
    }
}
