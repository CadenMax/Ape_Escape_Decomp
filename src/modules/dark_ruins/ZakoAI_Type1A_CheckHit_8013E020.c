#include "ctx.h"
#include "zako.h"

typedef struct Target {
    u16 x;                              // low half of CollisionShape.x
    u16 unk2;
    u16 y;                              // low half of CollisionShape.y
    u16 unk6;
    u16 z;                              // low half of CollisionShape.z
    u8 padA[0x24 - 0xA];
    s16 unk24;
} Target;

typedef struct Type20Stack {
    s32 hitState;                       // +0x00 of D_801413F0_type20Stack: 0 none, 1 a segment was hit, 2 a segment was knocked out
    s32 hitCooldown;                    // +0x04 of D_801413F0_type20Stack: frames during which segment hits are ignored
    s32 dropVel;                        // +0x08 of D_801413F0_type20Stack: fall speed of the segments above a knocked-out one (+4 per frame; reversed to -dropVel/4 each time dropOffset reaches 0x118)
    s32 dropOffset;                     // +0x0C of D_801413F0_type20Stack: y offset of the segments above the knocked-out one, up to 0x118 (one segment)
    s32 hitSegment;                     // +0x10 of D_801413F0_type20Stack: segment number (Zako.unk8F) of the segment hit last
    s32 newHit;                         // +0x14 of D_801413F0_type20Stack: 1 when a segment hit has not been handled yet
} Type20Stack;

extern Type20Stack D_801413F0_type20Stack;
extern ZakoGen D_800E7860_zakoGen;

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

    if (D_801413F0_type20Stack.hitCooldown != 0) {
        return;
    }

    if (D_801413F0_type20Stack.hitState == 2) {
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
        D_801413F0_type20Stack.hitState = 2;
        D_801413F0_type20Stack.dropVel = 0;
        D_801413F0_type20Stack.dropOffset = 0;
        D_800E7860_zakoGen.live--;
    } else {
        D_801413F0_type20Stack.hitState = 1;
    }

    D_801413F0_type20Stack.hitSegment = self->unk8F;
    D_801413F0_type20Stack.hitCooldown = 0x14;
    D_801413F0_type20Stack.newHit = 1;
    self->hitFlash = 0x14;
    Zako_SpawnHitEffect_800573C0(self, (s16)(t->x - self->posX), (s16)(t->y - self->posY), (s16)(t->z - self->posZ));
    Obj_PlaySE_80055424(self, 0x15);
    Obj_PlaySE_80055424(self, 0xB1);
}
