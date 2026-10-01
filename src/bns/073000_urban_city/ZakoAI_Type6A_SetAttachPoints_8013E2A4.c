#include "ctx.h"
#include "zako.h"

typedef struct {
    u8 pad0[0x8];
    s16 unk8;
    s16 unkA;
} Sub;

void ZakoAI_Type6A_SetAttachPoints_8013E2A4(Zako *z, s32 swing) {
    if (swing != 0) {
        ((Sub *)z->attach0)->unk8 = 0x10;
        ((Sub *)z->attach0)->unkA = 0xCA;
        ((Sub *)z->attach1)->unk8 = 0x11;
        ((Sub *)z->attach1)->unkA = 0;
    } else {
        ((Sub *)z->attach0)->unk8 = 0x11;
        ((Sub *)z->attach0)->unkA = 0xD7;
        ((Sub *)z->attach1)->unk8 = 0x11;
        ((Sub *)z->attach1)->unkA = 0xD9;
    }
}
