#include "ctx.h"
#include "zako.h"

typedef struct Unk800E7860 {
    char unk00[0x8];
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
} Unk800E7860;

extern Unk800E7860 D_800E7860_zakoGen;

void ZakoAI_Type0B_SetRidePoint_8013D3B8(Zako *z) {
    D_800E7860_zakoGen.unk0A = z->rootTrans[1] - 0xB4;
    D_800E7860_zakoGen.unk08 = z->posX + (-(z->dir.vx * 150) >> 12);
    D_800E7860_zakoGen.unk0C = z->posZ + (-(z->dir.vz * 150) >> 12);
}
