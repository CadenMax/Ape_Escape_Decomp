#include "ctx.h"
#include "zako.h"

typedef struct Unk800E7860 {
    u8 unk0;
    u8 unk1;
} Unk800E7860;

typedef struct Unk80145D40 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    char pad6[10];
} Unk80145D40;

extern Unk800E7860 D_800E7860_zakoGen;
extern Unk80145D40 D_80145D40_pylonPoints[];

void ZakoAI_Type24_InitPoint_801419DC(Zako *arg0) {
    Unk80145D40 *p;

    arg0->unk8F = D_800E7860_zakoGen.unk1;
    D_800E7860_zakoGen.unk1++;
    p = &D_80145D40_pylonPoints[arg0->unk8F];
    p->unk0 = arg0->posX;
    p->unk2 = arg0->posY + 0x12C;
    p->unk4 = arg0->posZ;
}
