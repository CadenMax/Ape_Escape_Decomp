#include "ctx.h"
#include "zako.h"

typedef struct {
    u8 pad0[0x8];
    s16 unk8;
    s16 unkA;
} Sub;

void ZakoAI_Type6A_SetAttachPoints_8013E2A4(Zako *arg0, s32 arg1) {
    if (arg1 != 0) {
        ((Sub *)arg0->attach0)->unk8 = 0x10;
        ((Sub *)arg0->attach0)->unkA = 0xCA;
        ((Sub *)arg0->attach1)->unk8 = 0x11;
        ((Sub *)arg0->attach1)->unkA = 0;
    } else {
        ((Sub *)arg0->attach0)->unk8 = 0x11;
        ((Sub *)arg0->attach0)->unkA = 0xD7;
        ((Sub *)arg0->attach1)->unk8 = 0x11;
        ((Sub *)arg0->attach1)->unkA = 0xD9;
    }
}
