#include "ctx.h"
#include "zako.h"

typedef struct Anim {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Anim;

extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern void Zako_SetStateAnim_80056E70(Zako *, s32, s32);

void ZakoAI_Type44_Update_8013EF7C(Zako *z) {
    int state;

    if (((z->flags.w >> 3) & 1) == 0) {
        z->radius = 0x118;
        z->collFlags = -0x4000;
        z->flags.w &= ~0x1000;
        z->flags.w = (z->flags.w & ~0x3000000) | 0x1000000;
        z->shadowSize = 0;
        z->anim = 0;
        z->animFrame = ((Anim *)z->animTable)[0].start;

        if (z->pathLen != 0) {
            Zako_FacePathPoint_8005868C(z, 1);
        }

        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (z->monkeySignal == 1) {
        Zako_SetStateAnim_80056E70(z, 2, 1);
        z->countdown = 0x32;
    }

    if (z->countdown != 0) {
        z->countdown--;
        if (z->countdown == 0) {
            Zako_SetStateAnim_80056E70(z, 2, 3);
        }
    }

    state = z->state;
    z->monkeySignal = 0;

    if ((state == 2) && (z->animFrame >= ((Anim *)z->animTable)[z->anim].end)) {
        z->state = 1;

        if (z->anim == 3) {
            z->anim = 0;
            z->animFrame = ((Anim *)z->animTable)[0].start;
        } else {
            z->anim = state;
            z->animFrame = ((Anim *)z->animTable)[2].start;
        }
    }
}
