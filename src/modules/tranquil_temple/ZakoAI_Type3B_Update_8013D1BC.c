#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 unk2;
} Entry;

extern Zako D_800E6A20_zako[];

void ZakoAI_Type3B_Update_8013D1BC(Zako *obj) {
    Zako *o = &D_800E6A20_zako[obj->parent];

    if (!((obj->flags.w >> 3) & 1)) {
        obj->turnSpeed = 0x44;
        obj->flags.w |= 0x42000;
        obj->shadowSize = 0;
        obj->size = 0;
        obj->anim = 3;
        obj->flags.w &= ~1;
        obj->animFrame = ((Entry *)obj->animTable)[3].start;
        obj->flags.w |= 8;
    }

    if (obj->monkeySignal == 1) {
        if (obj->flags.w & 1) {
            obj->size = 0;
        } else {
            obj->size = 10;
        }

        obj->monkeySignal = 0;
        obj->flags.w = (obj->flags.w & ~1) | ((obj->flags.w & 1) ^ 1);
    }

    if (o->state == 2) {
        obj->size = 0;
    }
}
