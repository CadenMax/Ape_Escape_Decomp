#include "ctx.h"
#include "zako.h"

typedef struct AnimFrame {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} AnimFrame;

typedef struct Unk90 {
    s16 point0X;                        // path point 0 x
    s16 point0Y;                        // path point 0 y
    s16 point0Z;                        // path point 0 z
    s16 unk6; // 0x06
    u16 point1X;                        // path point 1 x
    u16 unkA; // 0x0A
    u16 point1Z;                        // path point 1 z
} Unk90;

extern s32 Zako_MoveToPoint_80055738(Zako *, s32, s32, s32, s32);
extern void Obj_TurnToward_8005687C(Zako *, s32, s32, s32, s32);
extern void ZakoAI_Type1F_Move_8013D738(Zako *);

void ZakoAI_Type1F_ReturnToStart_8013D764(Zako *self) {
    Unk90 *pt;
    u16 frame;
    AnimFrame *anim;

    pt = (Unk90 *)self->path;
    if (Zako_MoveToPoint_80055738(self, pt->point0X, pt->point0Y, pt->point0Z, 0xC) != 0) {
        pt = (Unk90 *)self->path;
        Obj_TurnToward_8005687C(self, (s16)(pt->point1X - self->posX), (s16)(pt->point1Z - self->posZ), 0, self->turnSpeed);
        self->state = 5;
    }

    ZakoAI_Type1F_Move_8013D738(self);
    frame = self->animFrame + 1;
    anim = (AnimFrame *)(self->anim * 4 + (u32)self->animTable);
    self->animFrame = frame;

    if (anim->end < frame) {
        self->animFrame = anim->start;
    }
}
