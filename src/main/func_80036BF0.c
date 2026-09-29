#include "ctx.h"
typedef struct { u8 pad[0x60]; s16 unk60; s16 unk62; s16 unk64; } Obj;
extern Obj *D_800B4DC8_curMonkey;
void func_80036BF0(s16 arg0) {
    Obj *p = D_800B4DC8_curMonkey;
    p->unk60 = 0;
    p->unk62 = 0;
    p->unk64 = 0;
    switch (arg0) {
    case 0:
    default:
        p->unk64 = -0x1000;
        break;
    case 1:
        p->unk60 = -0xB50;
        p->unk64 = -0xB50;
        break;
    case 2:
        p->unk60 = -0x1000;
        break;
    case 3:
        p->unk60 = -0xB50;
        p->unk64 = 0xB50;
        break;
    case 4:
        p->unk64 = 0x1000;
        break;
    case 5:
        p->unk60 = 0xB50;
        p->unk64 = 0xB50;
        break;
    case 6:
        p->unk60 = 0x1000;
        break;
    case 7:
        p->unk60 = 0xB50;
        p->unk64 = -0xB50;
        break;
    }
}
