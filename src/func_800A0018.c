#include "ctx.h"

typedef struct Unk5B80 {
    /* 0x000 */ u8 unk0;
    /* 0x001 */ u8 unk1;
    /* 0x002 */ u8 unk2;
    /* 0x003 */ u8 unk3;
    /* 0x004 */ u8 pad4[0x8];
    /* 0x00C */ s32 unkC;
    /* 0x010 */ u8 pad10[0x18];
    /* 0x028 */ s32 unk28;
    /* 0x02C */ u8 pad2C[0x5];
    /* 0x031 */ u8 unk31;
    /* 0x032 */ u8 unk32;
    /* 0x033 */ u8 unk33;
    /* 0x034 */ u8 unk34;
    /* 0x035 */ u8 unk35;
    /* 0x036 */ u8 pad36[0xE3];
    /* 0x119 */ u8 unk119;
    /* 0x11A */ u8 unk11A;
    /* 0x11B */ u8 unk11B;
    /* 0x11C */ u8 unk11C;
    /* 0x11D */ u8 pad11D[0x3];
} Unk5B80;

extern Unk5B80 D_800F5B80[];

void func_800A0018(u8 arg0) {
    Unk5B80 *p;
    u8 temp;

    p = D_800F5B80;
    p += arg0;
    switch (p->unk3) {
    case 0x14:
        p->unk11A = 0;
        p->unk11B = 0;
        p->unk35 = p->unk0;
        p->unk28 = p->unkC;
        break;
    case 0x1E:
        temp = p->unk119;
        if (temp == 0x7F) {
            p->unk33 = 1;
        } else if (p->unk31 >= temp) {
            p->unk28 = 0;
            p->unk33 = 0;
            p->unk31 = 0;
        } else {
            p->unk31 = p->unk31 + 1;
            p->unk33 = 1;
        }
        p->unk11A = 0;
        break;
    case 0x10:
        p->unk11A = 1;
        break;
    case 0x7F:
        p->unk11A = 2;
        p->unk11C = 0xFF;
        break;
    case 0 ... 0xF:
        p->unk11A = 2;
        p->unk11C = p->unk3;
        break;
    }
    p->unkC = p->unkC + 3;
}
