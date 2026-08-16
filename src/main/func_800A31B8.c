#include "ctx.h"

typedef struct SlotEntry {
    u8 unk0[0x10];
} SlotEntry;

typedef struct Struct800F5B80 {
    u8 unk0[0x10];
    SlotEntry *unk10;
    u8 unk14[0x10];
    u8 unk24;
    u8 unk25[0xFB];
} Struct800F5B80;

extern Struct800F5B80 D_800F5B80[];

s16 func_800A31B8(s16 arg0, s16 arg1, s16 arg2) {
    Struct800F5B80 *p;
    s16 ret;

    p = D_800F5B80;
    p = &p[arg0];
    if (arg2 == 0 && p->unk24 != 0 && arg1 >= 0 && arg1 < 0x10) {
        ret = ((u8 *)&p->unk10[arg1])[0x12];
        if (ret == 0xFF) {
            ret = -1;
        }
    } else {
        ret = -1;
    }
    return ret;
}
