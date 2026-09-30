#include "ctx.h"
#include "zako.h"

typedef struct UnkSub8013F12C {
    char unk0[0x8];
    u16 unk8;
} UnkSub8013F12C;

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type10_StartWindup_8013F12C(Zako *arg0) {
    arg0->state = 2;
    arg0->anim = 2;
    arg0->animFrame = ((UnkSub8013F12C *)arg0->animTable)->unk8;
    Obj_PlaySE_80055424(arg0, 0x62);
    arg0->flags.w &= ~1;
}
