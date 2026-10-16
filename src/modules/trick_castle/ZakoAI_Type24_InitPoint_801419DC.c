#include "ctx.h"
#include "zako.h"

typedef struct Unk80145D40 {
    u16 x;                              // point x (the zako's posX)
    u16 y;                              // point y (posY + 0x12C)
    u16 z;                              // point z
    char pad6[10];
} Unk80145D40;

extern ZakoGen D_800E7860_zakoGen;
extern Unk80145D40 D_80145D40_emitterPoints[];

void ZakoAI_Type24_InitPoint_801419DC(Zako *z) {
    Unk80145D40 *p;

    z->unk8F = D_800E7860_zakoGen.live;
    D_800E7860_zakoGen.live++;
    p = &D_80145D40_emitterPoints[z->unk8F];
    p->x = z->posX;
    p->y = z->posY + 0x12C;
    p->z = z->posZ;
}
