#include "ctx.h"
#include "zako.h"

extern Zako *Zako_SpawnType_80056BE4(s32, s32 *, s8);
extern u8 D_800E7860_zakoGen[];

void ZakoAI_Type20_SpawnSegments_8013E74C(Zako *arg0) {
    s32 sp[3];
    s32 i;

    sp[0] = arg0->posX;
    sp[1] = arg0->posY - 0xAA;
    sp[2] = arg0->posZ;
    Zako_SpawnType_80056BE4(0x1A, sp, arg0->slot)->unk8F = 0;
    for (i = 0; i < D_800E7860_zakoGen[1] - 1; i++) {
        sp[1] -= 0x118;
        Zako_SpawnType_80056BE4(0x1A, sp, arg0->slot)->unk8F = i + 1;
    }
}
