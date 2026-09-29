#include "ctx.h"

typedef struct Entry30 {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u8 pad[0x2C];
} Entry30;

typedef struct Struct800E6990 {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u8 pad2[0x4A];
    /* 0x4C */ Entry30 *unk4C;
} Struct800E6990;

extern Struct800E6990 D_800E6990_cameraCtl;

void func_8004BD2C(void) {
    s32 i;
    Entry30 *p;

    p = D_800E6990_cameraCtl.unk4C;
    i = 0;
    if (D_800E6990_cameraCtl.unk0 != 0) {
        do {
            i += 1;
            p->unk2 |= 0x6000;
            p++;
        } while (i < (s32) D_800E6990_cameraCtl.unk0);
    }
}
