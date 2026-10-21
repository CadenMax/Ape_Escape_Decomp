#include "ctx.h"
#include "zako.h"

typedef struct StructG StructG;

typedef struct StructB {
    u8 unk0[0x10];
    StructG *unk10;
    u8 unk14[0xC];
    u8 unk20;
    u8 unk21[0xFF];
} StructB;

extern void Zako_DisableCollision_80051E54(Zako *);
extern StructB *Collision_GetShape_800721D0(s32 arg0);
extern void Zako_ApplyKnockback_8005242C(Zako *, StructB *);
extern s32 Zako_TakeDamage_800525C0(Zako *, StructB *);

void Zako_TakeHit_80052600(Zako *z) {
    StructB *shape;

    shape = Collision_GetShape_800721D0((u16)z->contact & 0xFFF);
    Zako_ApplyKnockback_8005242C(z, shape);

    if (Zako_TakeDamage_800525C0(z, shape) != 0) {
        Zako_DisableCollision_80051E54(z);
    }
}
