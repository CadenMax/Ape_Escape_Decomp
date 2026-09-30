#include "ctx.h"
#include "zako.h"

typedef struct Unk80140234B {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk80140234B;

void ZakoAI_Type30_FollowParent_80140234(Zako *arg0, Zako *arg1) {
    Unk80140234B *temp_v1;

    temp_v1 = (Unk80140234B *)arg1->attach0;
    arg0->posX = temp_v1->unk0;
    arg0->posY = temp_v1->unk2 + 0xBE;
    arg0->posZ = temp_v1->unk4;
}
