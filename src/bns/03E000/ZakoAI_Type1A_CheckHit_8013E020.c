#include "ctx.h"
#include "zako.h"

typedef struct Target {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u8 padA[0x24 - 0xA];
    s16 unk24;
} Target;

typedef struct D_801413F0_s {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
} D_801413F0_s;

typedef struct {
    u8 unk0;
    u8 unk1;
} Lives;

extern D_801413F0_s D_801413F0_type20Stack;
extern Lives D_800E7860_zakoGen;

extern Target *Collision_GetShape_800721D0(s32);
extern void Zako_TakeDamage_800525C0(Zako *, Target *);
extern void Zako_ApplyKnockback_8005242C(Zako *, Target *);
extern void Zako_SpawnHitEffect_800573C0(Zako *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type1A_CheckHit_8013E020(Zako *self) {
    Target *t;

    if (self->state == 1 || self->state == 2) {
        return;
    }
    if (D_801413F0_type20Stack.unk04 != 0) {
        return;
    }
    if (D_801413F0_type20Stack.unk00 == 2) {
        return;
    }
    if ((self->contact >> 28) != 0xB) {
        return;
    }
    t = Collision_GetShape_800721D0((u16)self->contact & 0xFFF);
    if ((t->unk24 & 0xFF00) == 0xD00) {
        return;
    }
    Zako_TakeDamage_800525C0(self, t);
    if (self->life == 0) {
        Zako_ApplyKnockback_8005242C(self, t);
        D_801413F0_type20Stack.unk00 = 2;
        D_801413F0_type20Stack.unk08 = 0;
        D_801413F0_type20Stack.unk0C = 0;
        D_800E7860_zakoGen.unk1--;
    } else {
        D_801413F0_type20Stack.unk00 = 1;
    }
    D_801413F0_type20Stack.unk10 = self->unk8F;
    D_801413F0_type20Stack.unk04 = 0x14;
    D_801413F0_type20Stack.unk14 = 1;
    self->hitFlash = 0x14;
    Zako_SpawnHitEffect_800573C0(self, (s16)(t->unk0 - self->posX), (s16)(t->unk4 - self->posY), (s16)(t->unk8 - self->posZ));
    Obj_PlaySE_80055424(self, 0x15);
    Obj_PlaySE_80055424(self, 0xB1);
}
