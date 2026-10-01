#include "ctx.h"
#include "zako.h"

typedef struct {
    u8 pad[8];
    s16 mode, id;
} Entry;

void ZakoAI_Type6B_SetAnim_8013F1F4(Zako *obj, s32 animation) {
    Entry *left, *right;

    obj->anim = animation;
    obj->animFrame = obj->animTable[obj->anim * 2];
    left = (Entry *)obj->attach0;
    right = (Entry *)obj->attach1;
    switch (animation) {
    case 9:
        right->mode = 7;
        left->mode = 7;
        left->id = 0x5D;
        right->id = 0x5E;
        return;
    case 8:
        right->mode = 0x11;
        left->mode = 0x11;
        left->id = 0xE5;
        right->id = -1;
        return;
    case 5:
        right->mode = 0x10;
        left->mode = 0x10;
        left->id = 0xCB;
        right->id = 0xC5;
        return;
    }
}
