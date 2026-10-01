#include "ctx.h"
#include "zako.h"

typedef struct Unk80140234B {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk80140234B;

void ZakoAI_Type30_FollowParent_80140234(Zako *z, Zako *parent) {
    Unk80140234B *attach;

    attach = (Unk80140234B *)parent->attach0;
    z->posX = attach->unk0;
    z->posY = attach->unk2 + 0xBE;
    z->posZ = attach->unk4;
}
