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

void ZakoAI_Type1F_ReturnToStart_8013D764(Zako *arg0) {
    Unk90 *temp;
    u16 frame;
    AnimFrame *anim;

    temp = (Unk90 *)arg0->path;
    if (Zako_MoveToPoint_80055738(arg0, temp->unk0, temp->unk2, temp->unk4, 0xC) != 0) {
        temp = (Unk90 *)arg0->path;
        Obj_TurnToward_8005687C(arg0, (s16)(temp->unk8 - arg0->posX), (s16)(temp->unkC - arg0->posZ), 0, arg0->turnSpeed);
        arg0->state = 5;
    }
    ZakoAI_Type1F_Move_8013D738(arg0);
    frame = arg0->animFrame + 1;
    anim = (AnimFrame *)(arg0->anim * 4 + (u32)arg0->animTable);
    arg0->animFrame = frame;
    if (anim->unk2 < frame) {
        arg0->animFrame = anim->unk0;
    }
}
