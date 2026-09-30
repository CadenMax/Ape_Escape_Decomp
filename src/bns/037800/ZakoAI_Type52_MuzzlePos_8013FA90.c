#include "ctx.h"
#include "zako.h"

typedef struct Unk8013FA90B {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk8013FA90B;

void ZakoAI_Type52_MuzzlePos_8013FA90(Zako *arg0, Unk8013FA90B *arg1) {
    arg1->unk0 = (u16)arg0->posX + ((arg0->dir.vx * 195) >> 9);
    arg1->unk2 = (u16)arg0->posY - 100;
    arg1->unk4 = (u16)arg0->posZ + ((arg0->dir.vz * 195) >> 9);
}
