#include "ctx.h"
#include "zako.h"

typedef struct Unk800E7860 {
    char unk00[0x8];
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
} Unk800E7860;

extern Unk800E7860 D_800E7860_zakoGen;

void ZakoAI_Type0B_SetRidePoint_8013D3B8(Zako *arg0) {
    D_800E7860_zakoGen.unk0A = arg0->rootTrans[1] - 0xB4;
    D_800E7860_zakoGen.unk08 = arg0->posX + (-(arg0->dir.vx * 150) >> 12);
    D_800E7860_zakoGen.unk0C = arg0->posZ + (-(arg0->dir.vz * 150) >> 12);
}
