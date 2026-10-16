#include "ctx.h"
#include "zako.h"

typedef struct SubStruct {
    u8 unk0[0x8];
    u16 anim2Start;                     // animTable[2].start
} SubStruct;

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type10_StartAttack_801406A8(Zako *z) {
    z->state = 2;
    z->anim = 2;
    z->animFrame = ((SubStruct *)z->animTable)->anim2Start;
    Obj_PlaySE_80055424(z, 0x62);
    z->flags.w &= ~1;
}
