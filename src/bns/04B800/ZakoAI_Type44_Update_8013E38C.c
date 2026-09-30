#include "ctx.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern s32 func_80058154(Zako *, s32);
extern void Zako_SetStateAnim_80056E70(Zako *, s32, s32);

void ZakoAI_Type44_Update_8013E38C(Zako *e) {
    s32 temp;

    if (((e->flags.w >> 3) & 1) == 0) {
        e->unk44 = 0x118;
        e->unk4A = -0x4000;
        e->unkA0 = 0;
        e->anim = 0;
        e->flags.w &= ~0x1000;
        e->flags.w &= 0xFCFFFFFF;
        e->flags.w |= 0x01000000;
        e->animFrame = ((AnimEntry *)e->animTable)[0].unk0;
        if (e->pathLen != 0) {
            Zako_FacePathPoint_8005868C(e, 1);
        }
        e->flags.w |= 8;
    }
    func_80058154(e, e->unk44);
    if (e->unkCF == 1) {
        Zako_SetStateAnim_80056E70(e, 2, 1);
        e->countdown = 0x32;
    }
    if (e->countdown != 0) {
        e->countdown--;
        if (e->countdown == 0) {
            Zako_SetStateAnim_80056E70(e, 2, 3);
        }
    }
    temp = e->state;
    e->unkCF = 0;
    if (temp == 2) {
        if ((u32)e->animFrame >= (u32)((AnimEntry *)e->animTable)[e->anim].unk2) {
            e->state = 1;
            if (e->anim == 3) {
                e->anim = 0;
                e->animFrame = ((AnimEntry *)e->animTable)[0].unk0;
            } else {
                e->anim = temp;
                e->animFrame = ((AnimEntry *)e->animTable)[2].unk0;
            }
        }
    }
}
