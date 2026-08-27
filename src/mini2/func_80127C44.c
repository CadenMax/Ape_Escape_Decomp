#include "ctx.h"

typedef struct Unk80170F00 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Unk80170F00;

extern u16 D_8016E370[][0x33];
extern Unk80170F00 D_80170F00;

s16 func_80127C44(s16 arg0) {
    Unk80170F00 *p;
    u8 count;
    u8 i;
    s16 ret;

    ret = arg0;
    count = 0;
    p = &D_80170F00;
    if (arg0 >= 0x19) {
        goto fail;
    }
    for (i = 0; i < 0x18; i++) {
        if (D_8016E370[i][0xD] != 0) {
            count++;
        }
    }
    if (count > ret) {
        goto fail;
    }
    p->unk3 = ret;
    ret = 0;
    goto end;
fail:
    ret = -1;
end:
    return ret;
}
