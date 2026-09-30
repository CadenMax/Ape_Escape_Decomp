#include "ctx.h"
#include "zako.h"

typedef struct SubStruct {
    u8 unk0[0x8];
    u16 unk8;
} SubStruct;

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type10_StartAttack_801406A8(Zako *arg0) {
    arg0->state = 2;
    arg0->anim = 2;
    arg0->animFrame = ((SubStruct *)arg0->animTable)->unk8;
    Obj_PlaySE_80055424(arg0, 0x62);
    arg0->flags.w &= ~1;
}
