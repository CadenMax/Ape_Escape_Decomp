#include "ctx.h"

typedef struct Struct800F5B80 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 pad6[6];
    s32 unkC;
    u8 pad10[0x110];
} Struct800F5B80;

extern Struct800F5B80 D_800F5B80[];
extern u8 *D_800E1914;

s32 func_800A049C(u8 arg0) {
    Struct800F5B80 *p;
    u8 c;

    p = D_800F5B80;
    p = &p[arg0];
    c = D_800E1914[p->unkC];
    if (c & 0x80) {
        p->unk1 = c;
        p->unk0 = D_800E1914[p->unkC];
    } else {
        p->unkC = p->unkC - 1;
        p->unk0 = p->unk1;
    }
    *((u8 *)p + 2) = D_800E1914[p->unkC + 1];
    *((u8 *)p + 3) = D_800E1914[p->unkC + 2];
    *((u8 *)p + 5) = D_800E1914[p->unkC + 3];
    return 0;
}
