#include "ctx.h"
#include "zako.h"

typedef struct UnkSub8013F12C {
    char unk0[0x8];
    u16 unk8;
} UnkSub8013F12C;

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type10_StartWindup_8013F12C(Zako *self) {
    self->state = 2;
    self->anim = 2;
    self->animFrame = ((UnkSub8013F12C *)self->animTable)->unk8;
    Obj_PlaySE_80055424(self, 0x62);
    self->flags.w &= ~1;
}
