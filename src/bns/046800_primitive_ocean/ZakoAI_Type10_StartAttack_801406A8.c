#include "ctx.h"
#include "zako.h"

typedef struct SubStruct {
    u8 unk0[0x8];
    u16 unk8;
} SubStruct;

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type10_StartAttack_801406A8(Zako *z) {
    z->state = 2;
    z->anim = 2;
    z->animFrame = ((SubStruct *)z->animTable)->unk8;
    Obj_PlaySE_80055424(z, 0x62);
    z->flags.w &= ~1;
}
