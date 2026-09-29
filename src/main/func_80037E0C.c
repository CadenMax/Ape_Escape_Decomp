#include "ctx.h"

typedef struct Unk800B4DC8 {
    u8 pad[0x20C];
    s32 unk20C;
} Unk800B4DC8;

extern Unk800B4DC8 *D_800B4DC8_curMonkey;

s32 func_80037E0C(void) {
    s32 t;
    s32 min;
    s32 max;

    min = 260;
    max = 3000;
    t = D_800B4DC8_curMonkey->unk20C;
    if (t < min) {
        return 0x2AA;
    }
    if (t > max) {
        return 0;
    }
    return ((((max - t) * 60) / (max - min)) << 12) / 360;
}
