#include "ctx.h"
#include "zako.h"

typedef struct Ent80140730 {
    u16 x;                              // 0x00 CollisionShape.x (low half)
    u16 unk2;
    u16 y;                              // 0x04 CollisionShape.y (low half)
    u16 unk6;
    u16 z;                              // 0x08 CollisionShape.z (low half)
    u8 padA[0x24 - 0xA];
    s16 unk24;
} Ent80140730;

extern Ent80140730 *Collision_GetShape_800721D0(int);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern void Zako_SpawnDeflectSparks_8005746C(Zako *, s16, s16, s16);
extern void Obj_PlaySE_80055424(Zako *, int);

s32 ZakoAI_Type08_CheckHit_80140730(Zako *z) {
    Ent80140730 *shape;

    if ((z->contact >> 0x1C) == 0xB) {
        shape = Collision_GetShape_800721D0((u16)z->contact & 0xFFF);
        if ((z->state != 1) || ((shape->unk24 & 0xFF00) == 0x800)) {
            Zako_TakeHit_80052600(z);
            Zako_PlayHitEffect_80052884(z);
            return 1;
        }

        Zako_SpawnDeflectSparks_8005746C(z, (s16)(shape->x - z->posX), (s16)(z->posY - shape->y), (s16)(shape->z - z->posZ));
        Obj_PlaySE_80055424(z, 0x67);
        return 0;
    }

    return 0;
}
