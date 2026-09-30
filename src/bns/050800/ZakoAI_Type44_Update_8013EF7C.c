#include "ctx.h"
#include "zako.h"

typedef struct Anim {
    u16 unk0;
    u16 unk2;
} Anim;

extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void func_80058154(Zako *, s32);
extern void Zako_SetStateAnim_80056E70(Zako *, s32, s32);

void ZakoAI_Type44_Update_8013EF7C(Zako *arg0) {
    int temp_a0;

    if (((arg0->flags.w >> 3) & 1) == 0) {
        arg0->radius = 0x118;
        arg0->collFlags = -0x4000;
        arg0->flags.w &= ~0x1000;
        arg0->flags.w = (arg0->flags.w & ~0x3000000) | 0x1000000;
        arg0->shadowSize = 0;
        arg0->anim = 0;
        arg0->animFrame = ((Anim *)arg0->animTable)[0].unk0;
        if (arg0->pathLen != 0) {
            Zako_FacePathPoint_8005868C(arg0, 1);
        }
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    if (arg0->monkeySignal == 1) {
        Zako_SetStateAnim_80056E70(arg0, 2, 1);
        arg0->countdown = 0x32;
    }
    if (arg0->countdown != 0) {
        arg0->countdown--;
        if (arg0->countdown == 0) {
            Zako_SetStateAnim_80056E70(arg0, 2, 3);
        }
    }
    temp_a0 = arg0->state;
    arg0->monkeySignal = 0;
    if ((temp_a0 == 2) && (arg0->animFrame >= ((Anim *)arg0->animTable)[arg0->anim].unk2)) {
        arg0->state = 1;
        if (arg0->anim == 3) {
            arg0->anim = 0;
            arg0->animFrame = ((Anim *)arg0->animTable)[0].unk0;
        } else {
            arg0->anim = temp_a0;
            arg0->animFrame = ((Anim *)arg0->animTable)[2].unk0;
        }
    }
}
