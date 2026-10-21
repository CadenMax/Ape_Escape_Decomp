#include "ctx.h"
#include "zako.h"

typedef struct EntityB {
    u16 x;                              // CollisionShape.x (low half)
    u16 unk02; // 0x02
    u16 y;                              // CollisionShape.y (low half)
    u16 unk06; // 0x06
    u16 z;                              // CollisionShape.z (low half)
    u8 pad0A[0x24 - 0x0A]; // 0x0A
    s16 unk24; // 0x24
    u16 unk26; // 0x26
} EntityB;

typedef struct AnimEntry {
    u16 start;                          // first frame of the animation
    u16 unk02; // 0x02
} AnimEntry;

extern EntityB *Collision_GetShape_800721D0(int);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern void Obj_PlaySE_80055424(Zako *, int);
extern void Zako_SpawnDeflectSparks_8005746C(Zako *, s16, s16, s16);

void ZakoAI_Type48_CheckHit_80140DAC(Zako *z) {
    EntityB *shape;

    if ((z->contact >> 28) == 0xB) {
        shape = Collision_GetShape_800721D0(((u16) z->contact) & 0xFFF);
        if ((shape->unk24 & 0xFF00) == 0x800) {
            z->prevAnim = z->anim;
            z->anim = z->hitAnim;
            z->animFrame = ((AnimEntry *)z->animTable)[z->anim].start;
            Zako_TakeHit_80052600(z);
            Zako_PlayHitEffect_80052884(z);
            return;
        }

        Obj_PlaySE_80055424(z, 0x67);
        Zako_SpawnDeflectSparks_8005746C(z, (s16) (shape->x - z->posX), (s16) (z->posY - shape->y), (s16) (shape->z - z->posZ));
    }
}
