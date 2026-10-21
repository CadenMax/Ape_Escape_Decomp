#include "ctx.h"
#include "zako.h"

typedef struct Unk88 {
    u8 pad0[0xC];
    u16 anim3Start;                     // animTable[3].start
} Unk88;

extern s16 Zako_MoveToPathPoint_80058420(Zako *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);

void ZakoAI_Type34_Patrol_8013DF50(Zako *z) {
    s32 len;
    s32 idx;
    s32 cur;

    if (Zako_MoveToPathPoint_80058420(z, z->pathIdx, 1, 0x32) != 0) {
        if ((z->flags.w >> 6) & 1) {
            idx = z->pathIdx;
            if ((idx & 0xFF) == 0) {
                z->pathIdx = idx + 1;
                z->state = 4;
                z->anim = 3;
                z->flags.w &= ~0x40;
                z->animFrame = ((Unk88 *)z->animTable)->anim3Start;
                return;
            }

            z->pathIdx = idx - 1;
        } else {
            len = z->pathLen;
            cur = z->pathIdx;
            if (cur == len - 1) {
                z->pathIdx = len - 2;
                z->state = 4;
                z->anim = 3;
                z->flags.w |= 0x40;
                z->animFrame = ((Unk88 *)z->animTable)->anim3Start;
                return;
            }

            z->pathIdx = cur + 1;
        }
    }

    Obj_ApplyVelocity_80055510(z);
}
