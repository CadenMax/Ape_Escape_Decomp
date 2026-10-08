#include "ctx.h"
#include "zako.h"

typedef struct SubThing {
    u8 pad0[8];
    s16 bone;                           // attach point bone
    s16 vertex;                         // attach point vertex
} SubThing;

typedef struct Thing {
    SubThing attach0;                   // record the zako's attach0 points at
    SubThing attach1;                   // record the zako's attach1 points at
} Thing;

extern ZakoGen D_800E7860_zakoGen;
extern s32 D_80144650_type6BDropCount;
extern Thing D_80144658_type6BLauncherPorts[];

extern void ZakoAI_Type6B_ClearPuffs_8013EEDC();
extern void Zako_DisableCollision_80051E54(Zako *);

void ZakoAI_Type6B_Init_8013FBDC(Zako *a) {
    SubThing *p;

    a->shadowSize = 0x12C;
    a->turnSpeed = 0x5B;
    a->radius = 0xE6;
    a->height = 0x190;
    a->hitAnim = 4;
    a->weight = 7;
    a->drops = 6;
    a->loopSE = -1;
    a->flags.w &= 0xFCFFFFFF;
    a->flags.w |= 0x1000000;
    a->flags.w |= 0x200000;
    a->size = 0;
    a->unkDD = 1;
    a->flags.w &= ~0x1000;
    a->life = 0x14;
    a->flags.w |= 0x2000;

    p = &D_80144658_type6BLauncherPorts[D_800E7860_zakoGen.live].attach0;
    a->attach0 = (s32)p;
    p->bone = 7;
    ((SubThing *)a->attach0)->vertex = 0x5D;

    p = &D_80144658_type6BLauncherPorts[D_800E7860_zakoGen.live].attach1;
    a->attach1 = (s32)p;
    p->bone = 7;
    ((SubThing *)a->attach1)->vertex = 0x5E;

    ZakoAI_Type6B_ClearPuffs_8013EEDC();

    a->state = 1;
    a->unkDE = 0;
    a->unk8F = 0;
    a->posY -= 0xBB8;
    Zako_DisableCollision_80051E54(a);
    D_80144650_type6BDropCount = 0;
    D_800E7860_zakoGen.live++;
}
