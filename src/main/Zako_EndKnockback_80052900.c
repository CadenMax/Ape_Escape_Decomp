#include "ctx.h"
#include "zako.h"

typedef struct Struct80052900Entry {
    u16 unk0;
    u16 unk2;
} Struct80052900Entry;

extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_Defeat_80051F3C(Zako *);
extern s8 D_800E78A8;

void Zako_EndKnockback_80052900(Zako *arg0) {
    u8 temp_v1;

    arg0->kbMode = 0;
    arg0->velZ = 0;
    arg0->velY = 0;
    arg0->velX = 0;
    if (arg0->life == 0) {
        if ((arg0->flags.w >> 21) & 1) {
            Zako_EnableCollision_80051DEC(arg0);
        } else {
            Obj_PlaySE_80055424(arg0, 0x15);
            if (D_800E78A8 != 0) {
                Zako_Defeat_80051F3C(arg0);
            }
        }
    } else {
        temp_v1 = arg0->prevAnim;
        if (temp_v1 != arg0->anim) {
            arg0->anim = temp_v1;
            arg0->animFrame = ((Struct80052900Entry *)arg0->animTable)[arg0->anim].unk0;
        }
    }
}
