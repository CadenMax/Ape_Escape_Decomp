#include "ctx.h"
#include "zako.h"

typedef struct Struct80053C34Sub {
    char unk00[0x24];
    s16 unk24;
} Struct80053C34Sub;

extern Struct80053C34Sub *Collision_GetShape_800721D0(s32 arg0);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitFX_80052884(Zako *);
extern void Zako_SpawnDeflectSparks_8005746C(Zako *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

// ZakoAI type 0x05 hit check: only a hit record with kind 0x800 hurts (func_80052600+80052884); other Spike hits spark (Zako_SpawnDeflectSparks_8005746C), SE 0x67, bounce back
s32 ZakoAI_Type05_CheckHit_80053C34(Zako *arg0) {
    if ((arg0->contact >> 28) == 0xB) {
        if ((Collision_GetShape_800721D0((u16) arg0->contact & 0xFFF)->unk24 & 0xFF00) == 0x800) {
            Zako_TakeHit_80052600(arg0);
            Zako_PlayHitFX_80052884(arg0);
            return 1;
        }
        Zako_SpawnDeflectSparks_8005746C(arg0, 0, 0x72, 0);
        Obj_PlaySE_80055424(arg0, 0x67);
        arg0->unkA8 = -0x140;
        arg0->unk8F++;
        return 0;
    }
    return 0;
}
