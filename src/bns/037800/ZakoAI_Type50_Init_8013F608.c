#include "ctx.h"
#include "zako.h"

typedef struct Pair {
    s16 x0;
    s16 pad0;
    s16 y0;
    s16 pad1;
    s16 x1;
    s16 pad2;
    s16 y1;
    s16 pad3;
} Pair;

typedef struct Counter {
    u8 unk0;
    u8 unk1;
} Counter;

extern Counter D_800E7860_zakoGen;

extern s32 Math_AngleXZ_80046360(s32 x, s32 y);
extern s16 func_8002FC40(s16 a);
extern s16 func_8002FB70(s16 a);
extern void Zako_DisableCollision_80051E54(Zako *a);

void ZakoAI_Type50_Init_8013F608(Zako *z) {
    Pair *p;
    s32 ang;

    z->shadowSize = 0x64;
    z->attack = 1;
    z->collFlags = -0x3DFD;
    z->radius = 0xE6;
    z->viewRadius = 0x258;
    z->drops = 7;
    z->size = 0;
    z->countdown = 0;
    z->flags.w = z->flags.w & ~0x1000;
    z->unk8F = D_800E7860_zakoGen.unk1;
    D_800E7860_zakoGen.unk1 = D_800E7860_zakoGen.unk1 + 1;
    z->anim = 0;
    z->animFrame = *z->animTable;
    if (z->pathLen != 0) {
        p = (Pair *)z->path;
        ang = Math_AngleXZ_80046360(p->x1 - p->x0, p->y1 - p->y0);
        z->heading = (ang + 0x1400) % 0x1000;
        z->dir.vx = func_8002FC40(z->heading);
        z->dir.vz = func_8002FB70(z->heading);
        z->dir.vy = 0;
    }
    Zako_DisableCollision_80051E54(z);
}
