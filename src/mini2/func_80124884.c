#include "ctx.h"

typedef struct Struct8016F3F8 {
    u8 unk0[0xC];
    s32 unkC;
    u8 unk10[0x17];
    u8 unk27;
    u8 unk28[0xF8];
} Struct8016F3F8;

typedef struct Struct80170F4C {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3[7];
    u8 unkA;
    u8 unkB;
} Struct80170F4C;

extern Struct8016F3F8 D_8016F3F8[];
extern u8 *D_8016F3D4;
extern Struct80170F4C *D_80170F4C;

void func_80124884(u8 arg0) {
    Struct8016F3F8 *p;

    p = D_8016F3F8;
    p = &p[arg0];
    if (p->unk27 == 0) {
        D_80170F4C->unk2 = D_8016F3D4[p->unkC + 1];
        D_80170F4C->unkA = 0x40;
        D_80170F4C->unkB = 0x40;
    }
    p->unkC = p->unkC + 2;
}
