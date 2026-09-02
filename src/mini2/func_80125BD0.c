#include "ctx.h"

typedef struct Struct8016F3F8 {
    /* 0x000 */ u8 unk0;
    /* 0x001 */ u8 pad1[2];
    /* 0x003 */ u8 unk3;
    /* 0x004 */ u8 pad4[8];
    /* 0x00C */ s32 unkC;
    /* 0x010 */ u8 pad10[0x18];
    /* 0x028 */ s32 unk28;
    /* 0x02C */ u8 pad2C[5];
    /* 0x031 */ u8 unk31;
    /* 0x032 */ u8 pad32[1];
    /* 0x033 */ u8 unk33;
    /* 0x034 */ u8 pad34[1];
    /* 0x035 */ u8 unk35;
    /* 0x036 */ u8 pad36[0xE3];
    /* 0x119 */ u8 unk119;
    /* 0x11A */ u8 unk11A;
    /* 0x11B */ u8 unk11B;
    /* 0x11C */ u8 unk11C;
    /* 0x11D */ u8 pad11D[3];
} Struct8016F3F8;

extern Struct8016F3F8 D_8016F3F8[];

void func_80125BD0(u8 arg0) {
    Struct8016F3F8 *p;
    u32 temp;
    u32 cnt;

    p = D_8016F3F8;
    p = &p[arg0];
    switch (p->unk3) {
    case 0x14:
        p->unk11A = 0;
        p->unk11B = 0;
        p->unk35 = p->unk0;
        p->unk28 = p->unkC;
        break;
    case 0x1E:
        temp = p->unk119;
        if (temp != 0x7F) {
            cnt = p->unk31;
            if (cnt >= temp) {
                p->unk28 = 0;
                p->unk33 = 0;
                p->unk31 = 0;
            } else {
                p->unk31 = cnt + 1;
                p->unk33 = 1;
            }
        } else {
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
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
        p->unk11A = 2;
        p->unk11C = p->unk3;
        break;
    }
    p->unkC += 3;
}
