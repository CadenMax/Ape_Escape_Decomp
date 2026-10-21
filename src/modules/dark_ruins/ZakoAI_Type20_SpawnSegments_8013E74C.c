#include "ctx.h"
#include "zako.h"

extern Zako *Zako_SpawnType_80056BE4(s32, s32 *, s8);
extern ZakoGen D_800E7860_zakoGen;

void ZakoAI_Type20_SpawnSegments_8013E74C(Zako *self) {
    s32 pos[3];
    s32 i;

    pos[0] = self->posX;
    pos[1] = self->posY - 0xAA;
    pos[2] = self->posZ;
    Zako_SpawnType_80056BE4(0x1A, pos, self->slot)->unk8F = 0;

    for (i = 0; i < D_800E7860_zakoGen.live - 1; i++) {
        pos[1] -= 0x118;
        Zako_SpawnType_80056BE4(0x1A, pos, self->slot)->unk8F = i + 1;
    }
}
