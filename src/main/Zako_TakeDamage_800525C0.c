#include "ctx.h"
#include "zako.h"

typedef struct {
    u8 pad0[0x24];
    u16 unk24;
} Hit;

extern s8 D_800E78A8;

s32 Zako_TakeDamage_800525C0(Zako *arg0, Hit *arg1) {
    s32 value;

    if (D_800E78A8 != 0) {
        value = arg0->life - (arg1->unk24 & 0xF);
        if (value <= 0) {
            arg0->life = 0;
            return 1;
        }
        arg0->life = value;
    }
    return 0;
}
