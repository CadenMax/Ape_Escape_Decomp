#include "ctx.h"

typedef struct Struct8017EBB8 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad4[8];
    s32 unkC;
    u8 pad10[0x18];
    s32 unk28;
    u8 pad2C[5];
    u8 unk31;
    u8 pad32;
    u8 unk33;
    u8 pad34;
    u8 unk35;
    u8 pad36[0xE3];
    u8 unk119;
    u8 unk11A;
    u8 unk11B;
    u8 unk11C;
    u8 pad11D[3];
} Struct8017EBB8;

extern Struct8017EBB8 D_8017EBB8[];

void func_801316F0(u8 arg0) {
    Struct8017EBB8 *p;

    p = D_8017EBB8;
    p = &p[arg0];
    switch (p->unk3) {
    case 20:
        p->unk11A = 0;
        p->unk11B = 0;
        p->unk35 = p->unk0;
        p->unk28 = p->unkC;
        break;
    case 30:
        if (p->unk119 != 0x7F) {
            if (p->unk31 >= p->unk119) {
                p->unk28 = 0;
                p->unk33 = 0;
                p->unk31 = 0;
            } else {
                p->unk31 = p->unk31 + 1;
                p->unk33 = 1;
            }
        } else {
            p->unk33 = 1;
        }
        p->unk11A = 0;
        break;
    case 16:
        p->unk11A = 1;
        break;
    case 127:
        p->unk11A = 2;
        p->unk11C = 0xFF;
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        p->unk11A = 2;
        p->unk11C = p->unk3;
        break;
    }
    p->unkC = p->unkC + 3;
}
