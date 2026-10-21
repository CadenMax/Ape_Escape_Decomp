#include "ctx.h"
#include "zako.h"

typedef struct Struct80053C34Sub {
    char unk00[0x24];
    s16 attack;                         // hitter's attack word; only (attack & 0xFF00) == 0x800 hurts types 0x05/0x21/0x31
} Struct80053C34Sub;

extern Struct80053C34Sub *Collision_GetShape_800721D0(s32 arg0);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern void Zako_SpawnDeflectSparks_8005746C(Zako *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

// ZakoAI types 0x05/0x21/0x31 hit check: on contact kind 0xB only a hitter with (attack & 0xFF00) == 0x800 hurts (Zako_TakeHit_80052600 + Zako_PlayHitEffect_80052884); other attack hits spark (Zako_SpawnDeflectSparks_8005746C), SE 0x67, push it back (unkA8 = -0x140) and add 1 to unk8F
s32 ZakoAI_Type05_21_31_CheckHit_80053C34(Zako *z) {
    if ((z->contact >> 28) == 0xB) {
        if ((Collision_GetShape_800721D0((u16) z->contact & 0xFFF)->attack & 0xFF00) == 0x800) {
            Zako_TakeHit_80052600(z);
            Zako_PlayHitEffect_80052884(z);
            return 1;
        }

        Zako_SpawnDeflectSparks_8005746C(z, 0, 0x72, 0);
        Obj_PlaySE_80055424(z, 0x67);
        z->unkA8 = -0x140;
        z->unk8F++;
        return 0;
    }

    return 0;
}
