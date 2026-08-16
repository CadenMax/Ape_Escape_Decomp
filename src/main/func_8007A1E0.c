#include "ctx.h"

typedef struct Struct800F51E0 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ s8 unk24[0x24];
    /* 0x48 */ s16 unk48;
    /* 0x4A */ s16 unk4A;
} Struct800F51E0;

extern Struct800F51E0 D_800F51E0;
extern Struct800F51E0 D_800F5290;

extern void func_80088144(s32, s16);

void func_8007A1E0(s32 arg0) {
    switch (arg0) {
    case 6:
        if (D_800F51E0.unk8 != 0) {
            if (D_800F51E0.unk8 & 1) {
                func_80088144(0x1D, D_800F51E0.unk4);
            }
            if (D_800F51E0.unk8 & 2) {
                func_80088144(0x1E, D_800F51E0.unk6);
            }
            D_800F51E0.unk8 = 0;
        }
        break;
    case 0:
        if (D_800F51E0.unk48 != -1) {
            func_80088144(0x3D, D_800F51E0.unk48);
            D_800F51E0.unk48 = -1;
        }
        break;
    case 2:
        if (D_800F51E0.unk14 != -1) {
            func_80088144(0x25, D_800F51E0.unk14);
            D_800F51E0.unk14 = -1;
        }
        if (D_800F51E0.unk16 != -1) {
            func_80088144(0x26, D_800F51E0.unk16);
            D_800F51E0.unk16 = -1;
        }
        break;
    case 4:
        if (D_800F51E0.unk20 != -1) {
            func_80088144(0x2C, D_800F51E0.unk20);
            D_800F51E0.unk20 = -1;
        }
        if (D_800F51E0.unk22 != -1) {
            func_80088144(0x2C, D_800F51E0.unk22);
            D_800F51E0.unk22 = -1;
        }
        break;
    }

    if (D_800F5290.unk18 != -1) {
        func_80088144(D_800F5290.unk1A, D_800F5290.unk18);
        D_800F5290.unk18 = -1;
        D_800F5290.unk1A = -1;
    }
}
