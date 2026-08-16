#include "ctx.h"

typedef struct Struct800F5B80 {
    u8 unk0[0x24];
    u8 unk24;
    u8 pad25[0xFB];
} Struct800F5B80;

extern Struct800F5B80 D_800F5B80[];
extern s16 func_800A0E90(s16, s16, u16, s16);

s16 func_800A26AC(s16 arg0, u16 arg1, s16 arg2, s16 arg3) {
    Struct800F5B80 *p;

    p = D_800F5B80;
    p += arg0;
    if (p->unk24 != 0) {
        return func_800A0E90(arg0, arg3, arg1, arg2);
    }
    return -1;
}
