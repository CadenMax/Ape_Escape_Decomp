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

void ZakoAI_Type50_Init_8013F608(Zako *arg0) {
    Pair *p;
    s32 ang;

    arg0->shadowSize = 0x64;
    arg0->attack = 1;
    arg0->collFlags = -0x3DFD;
    arg0->radius = 0xE6;
    arg0->viewRadius = 0x258;
    arg0->drops = 7;
    arg0->size = 0;
    arg0->countdown = 0;
    arg0->flags.w = arg0->flags.w & ~0x1000;
    arg0->unk8F = D_800E7860_zakoGen.unk1;
    D_800E7860_zakoGen.unk1 = D_800E7860_zakoGen.unk1 + 1;
    arg0->anim = 0;
    arg0->animFrame = *arg0->animTable;
    if (arg0->pathLen != 0) {
        p = (Pair *)arg0->path;
        ang = Math_AngleXZ_80046360(p->x1 - p->x0, p->y1 - p->y0);
        arg0->heading = (ang + 0x1400) % 0x1000;
        arg0->dir.vx = func_8002FC40(arg0->heading);
        arg0->dir.vz = func_8002FB70(arg0->heading);
        arg0->dir.vy = 0;
    }
    Zako_DisableCollision_80051E54(arg0);
}
