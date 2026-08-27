#include "ctx.h"

typedef struct {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[8];
    s32 unkC;
    u8 pad10[0x109];
    u8 unk119;
    u8 unk11A;
    u8 unk11B;
    u8 pad11C[4];
} Struct8017EBB8;

extern Struct8017EBB8 D_8017EBB8[];

void func_8013166C(u8 arg0) {
    Struct8017EBB8 *p;
    u8 t;

    p = D_8017EBB8;
    p = &p[arg0];
    t = p->unk11A;
    switch (t) {
    case 0:
        p->unk11B = 0;
        p->unk119 = p->unk3;
        break;
    case 1:
        p->unk11B = p->unk3;
        break;
    case 2:
        p->unk11B = p->unk3;
        break;
    }
    p->unkC = p->unkC + 3;
}
