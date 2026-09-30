#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

extern Zako D_800E6A20_zako[];

void ZakoAI_Type3B_Update_8013D1BC(Zako *obj) {
    Zako *o = &D_800E6A20_zako[obj->unkCA];

    if (!((obj->flags.w >> 3) & 1)) {
        obj->turnSpeed = 0x44;
        obj->flags.w |= 0x42000;
        obj->unkA0 = 0;
        obj->size = 0;
        obj->anim = 3;
        obj->flags.w &= ~1;
        obj->animFrame = ((Entry *)obj->animTable)[3].unk0;
        obj->flags.w |= 8;
    }
    if (obj->unkCF == 1) {
        if (obj->flags.w & 1) {
            obj->size = 0;
        } else {
            obj->size = 10;
        }
        obj->unkCF = 0;
        obj->flags.w = (obj->flags.w & ~1) | ((obj->flags.w & 1) ^ 1);
    }
    if (o->state == 2) {
        obj->size = 0;
    }
}
