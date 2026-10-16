#include "ctx.h"
#include "zako.h"

typedef struct {
    u8 pad0[0x8];
    s16 bone;                           // 0x08 bone index (D_800E78C0_zakoAttachPoints record)
    s16 vertex;                         // 0x0A vertex index (-1 = the bone origin); 0xCA/0 when swing, else 0xD7/0xD9
} Sub;

void ZakoAI_Type6A_SetAttachPoints_8013E2A4(Zako *z, s32 swing) {
    if (swing != 0) {
        ((Sub *)z->attach0)->bone = 0x10;
        ((Sub *)z->attach0)->vertex = 0xCA;
        ((Sub *)z->attach1)->bone = 0x11;
        ((Sub *)z->attach1)->vertex = 0;
    } else {
        ((Sub *)z->attach0)->bone = 0x11;
        ((Sub *)z->attach0)->vertex = 0xD7;
        ((Sub *)z->attach1)->bone = 0x11;
        ((Sub *)z->attach1)->vertex = 0xD9;
    }
}
