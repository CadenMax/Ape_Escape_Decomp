#include "ctx.h"
#include "zako.h"

typedef struct Unk80140234B {
    s16 x;                              // attach point x
    s16 y;                              // attach point y
    s16 z;                              // attach point z
} Unk80140234B;

void ZakoAI_Type30_FollowParent_80140234(Zako *z, Zako *parent) {
    Unk80140234B *attach;

    attach = (Unk80140234B *)parent->attach0;
    z->posX = attach->x;
    z->posY = attach->y + 0xBE;
    z->posZ = attach->z;
}
