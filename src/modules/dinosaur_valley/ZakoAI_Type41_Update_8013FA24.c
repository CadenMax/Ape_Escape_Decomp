#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} Entry;

extern u16 D_800AE9D2_rand2;
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern void Zako_SetStateAnim_80056E70(Zako *, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type41_Update_8013FA24(Zako *obj) {
    u16 t;

    if (!((obj->flags.w >> 3) & 1)) {
        obj->collFlags = -0x3EFF;
        obj->height = 0xDC;
        obj->radius = 0x78;
        obj->shadowSize = 0x96;
        obj->attack = 0;
        obj->anim = 0;
        obj->flags.w &= ~1;
        obj->size = 0x10;
        obj->flags.w &= ~0x1000;
        obj->animFrame = ((Entry *)obj->animTable)[0].start;
        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    if ((obj->contact >> 28) == 0xB && obj->anim != 4) {
        obj->flags.w &= ~1;
        Zako_SetStateAnim_80056E70(obj, 2, 4);
        Obj_PlaySE_80055424(obj, 0x15);
    }

    if (obj->state == 1) {
        switch (obj->monkeySignal) {
        case 1:
            if (!(obj->flags.w & 1)) {
                obj->flags.w |= 1;
                Zako_SetStateAnim_80056E70(obj, 2, 6);
            } else {
                obj->flags.w &= ~1;
                Zako_SetStateAnim_80056E70(obj, 2, 4);
            }
            break;
        case 3:
            t = D_800AE9D2_rand2 * 5 + 1;
            D_800AE9D2_rand2 = t;
            Zako_SetStateAnim_80056E70(obj, 2, (s32)(((t >> 8) * 5U) >> 7) < 5 ? 1 : 3);
            break;
        }
    }

    obj->monkeySignal = 0;

    if (obj->state == 2) {
        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 1;

            if (obj->anim == 4) {
                obj->anim = 5;
                obj->animFrame = ((Entry *)obj->animTable)[5].start;
            } else {
                obj->anim = 0;
                obj->animFrame = ((Entry *)obj->animTable)[0].start;
            }
        }
    }
}
