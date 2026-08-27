#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Struct801806C0;

extern u16 D_8017DB30[][0x33];
extern Struct801806C0 D_801806C0;

s16 func_80133764(s16 arg0) {
    Struct801806C0 *p;
    u8 count;
    u8 i;

    p = &D_801806C0;
    count = 0;
    if (arg0 < 0x19) {
        for (i = 0; i < 0x18; i++) {
            if (D_8017DB30[i][0xD] != 0) {
                count++;
            }
        }
        if ((s32)count > arg0) {
            arg0 = -1;
        } else {
            p->unk3 = arg0;
            arg0 = 0;
        }
    } else {
        arg0 = -1;
    }
    return arg0;
}
