#include "ctx.h"
#include "zako.h"

typedef struct SubB {
    u8 unk0[0x8];
    u16 anim2Start;                     // animTable[2].start
} SubB;

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type04_StartAlert_8013D7D4(Zako *z) {
    z->state = 2;
    z->anim = 2;
    z->animFrame = ((SubB *)z->animTable)->anim2Start;
    Obj_PlaySE_80055424(z, 0xAE);
}
