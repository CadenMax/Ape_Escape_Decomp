#include "ctx.h"
#include "zako.h"

typedef struct SubB {
    u8 unk0[0x8];
    u16 unk8;
} SubB;

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type04_StartAlert_8013D7D4(Zako *arg0) {
    arg0->state = 2;
    arg0->anim = 2;
    arg0->animFrame = ((SubB *)arg0->animTable)->unk8;
    Obj_PlaySE_80055424(arg0, 0xAE);
}
