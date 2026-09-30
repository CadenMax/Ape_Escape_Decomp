#include "ctx.h"
#include "zako.h"

typedef struct AnimFrame {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
} AnimFrame;

typedef struct Unk90 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u16 unk8;
    /* 0x0A */ u16 unkA;
    /* 0x0C */ u16 unkC;
} Unk90;

extern s32 Zako_MoveToPoint_80055738(Zako *, s32, s32, s32, s32);
extern void Obj_TurnToward_8005687C(Zako *, s32, s32, s32, s32);
extern void ZakoAI_Type1F_Move_8013D738(Zako *);

void ZakoAI_Type1F_ReturnToStart_8013D764(Zako *self) {
    Unk90 *pt;
    u16 frame;
    AnimFrame *anim;

    pt = (Unk90 *)self->path;
    if (Zako_MoveToPoint_80055738(self, pt->unk0, pt->unk2, pt->unk4, 0xC) != 0) {
        pt = (Unk90 *)self->path;
        Obj_TurnToward_8005687C(self, (s16)(pt->unk8 - self->posX), (s16)(pt->unkC - self->posZ), 0, self->turnSpeed);
        self->state = 5;
    }
    ZakoAI_Type1F_Move_8013D738(self);
    frame = self->animFrame + 1;
    anim = (AnimFrame *)(self->anim * 4 + (u32)self->animTable);
    self->animFrame = frame;
    if (anim->unk2 < frame) {
        self->animFrame = anim->unk0;
    }
}
