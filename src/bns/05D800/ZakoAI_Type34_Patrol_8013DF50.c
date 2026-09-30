#include "ctx.h"
#include "zako.h"

typedef struct Unk88 {
    u8 pad0[0xC];
    u16 unkC;
} Unk88;

extern s16 Zako_MoveToPathPoint_80058420(Zako *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);

void ZakoAI_Type34_Patrol_8013DF50(Zako *arg0) {
    s32 temp_a0;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_v0;

    if (Zako_MoveToPathPoint_80058420(arg0, arg0->pathIdx, 1, 0x32) != 0) {
        if ((arg0->flags.w >> 6) & 1) {
            temp_v0 = arg0->pathIdx;
            if ((temp_v0 & 0xFF) == 0) {
                arg0->pathIdx = temp_v0 + 1;
                arg0->state = 4;
                arg0->anim = 3;
                arg0->flags.w &= ~0x40;
                arg0->animFrame = ((Unk88 *)arg0->animTable)->unkC;
                return;
            }
            var_v0 = temp_v0 - 1;
            goto block_7;
        }
        temp_a0 = arg0->pathLen;
        temp_v1 = arg0->pathIdx;
        if (temp_v1 == temp_a0 - 1) {
            arg0->pathIdx = temp_a0 - 2;
            arg0->state = 4;
            arg0->anim = 3;
            arg0->flags.w |= 0x40;
            arg0->animFrame = ((Unk88 *)arg0->animTable)->unkC;
            return;
        }
        var_v0 = temp_v1 + 1;
block_7:
        arg0->pathIdx = var_v0;
    }
    Obj_ApplyVelocity_80055510(arg0);
}
