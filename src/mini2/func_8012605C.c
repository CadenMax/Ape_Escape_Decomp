#include "ctx.h"

typedef struct Struct8016F3F8 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[6];
    s32 unkC;
    u8 unk10[0x110];
} Struct8016F3F8;

extern Struct8016F3F8 D_8016F3F8[];
extern u8 *D_8016F3D4;

s32 func_8012605C(u8 arg0) {
    Struct8016F3F8 *p;
    u8 c;

    p = D_8016F3F8;
    p = &p[arg0];
    c = D_8016F3D4[p->unkC];
    if (c & 0x80) {
        p->unk1 = c;
        p->unk0 = D_8016F3D4[p->unkC];
    } else {
        p->unkC = p->unkC - 1;
        p->unk0 = p->unk1;
    }
    p->unk2 = D_8016F3D4[p->unkC + 1];
    p->unk3 = D_8016F3D4[p->unkC + 2];
    p->unk5 = D_8016F3D4[p->unkC + 3];
    return 0;
}
