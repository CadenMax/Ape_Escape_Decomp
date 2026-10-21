#include "ctx.h"
#include "zako.h"

typedef struct {
    u8 pad[8];
    s16 mode, id;
} Entry;

void ZakoAI_Type6B_SetAnim_8013F1F4(Zako *obj, s32 animation) {
    Entry *att0, *att1;

    obj->anim = animation;
    obj->animFrame = obj->animTable[obj->anim * 2];
    att0 = (Entry *)obj->attach0;
    att1 = (Entry *)obj->attach1;

    switch (animation) {
    case 9:
        att1->mode = 7;
        att0->mode = 7;
        att0->id = 0x5D;
        att1->id = 0x5E;
        return;
    case 8:
        att1->mode = 0x11;
        att0->mode = 0x11;
        att0->id = 0xE5;
        att1->id = -1;
        return;
    case 5:
        att1->mode = 0x10;
        att0->mode = 0x10;
        att0->id = 0xCB;
        att1->id = 0xC5;
        return;
    }
}
