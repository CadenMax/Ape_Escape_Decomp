#include "ctx.h"
#include "zako.h"

typedef struct Unk80145D40 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    char pad6[10];
} Unk80145D40;

extern ZakoGen D_800E7860_zakoGen;
extern Unk80145D40 D_80145D40_pylonPoints[];

void ZakoAI_Type24_InitPoint_801419DC(Zako *z) {
    Unk80145D40 *p;

    z->unk8F = D_800E7860_zakoGen.live;
    D_800E7860_zakoGen.live++;
    p = &D_80145D40_pylonPoints[z->unk8F];
    p->unk0 = z->posX;
    p->unk2 = z->posY + 0x12C;
    p->unk4 = z->posZ;
}
