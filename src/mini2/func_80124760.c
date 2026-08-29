#include "ctx.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 pad2[0xA];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 pad10[0x15];
    /* 0x25 */ u8 unk25;
    /* 0x26 */ u8 unk26;
    /* 0x27 */ u8 unk27;
    /* 0x28 */ u8 pad28[0xBB];
    /* 0xE3 */ u8 unkE3;
    /* 0xE4 */ u8 unkE4;
    /* 0xE5 */ u8 unkE5;
    /* 0xE6 */ u8 unkE6;
    /* 0xE7 */ u8 padE7[0x19];
    /* 0x100 */ u8 unk100;
    /* 0x101 */ u8 unk101;
    /* 0x102 */ u8 pad102[0x12];
    /* 0x114 */ s32 unk114;
    /* 0x118 */ u8 pad118[0x8];
} Struct8016F3F8;

extern Struct8016F3F8 D_8016F3F8[];
extern u16 D_8016E370[24][51];

void func_80124760(u8 arg0) {
    Struct8016F3F8 *p;
    s16 i;

    p = D_8016F3F8;
    p = &p[arg0];
    if (p->unk27 != 0) {
        p->unkE3 = 1;
        p->unk114 = 0;
        p->unk27 = 0;
        p->unk100 = 0;
        p->unk101 = 0;
        p->unkE5 = 0;
        p->unkE6 = 0;
    } else {
        p->unkC = 0x110;
        p->unk25 = 0;
    }
    for (i = 0; i < 0x18; i++) {
        if (D_8016E370[i][3] == arg0) {
            if (D_8016E370[i][0xD] == 0) {
                D_8016E370[i][0xA] = 0;
                D_8016E370[i][0x1C] = 0x40;
            }
        }
    }
    p->unk1 = p->unk0;
}
