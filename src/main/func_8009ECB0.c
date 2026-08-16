#include "ctx.h"

typedef struct Struct800B4EA0 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3[7];
    u8 unkA;
    u8 unkB;
} Struct800B4EA0;

typedef struct Struct800F5B80 {
    u8 unk0[0xC];
    u8 *unkC;
    u8 unk10[0x17];
    u8 unk27;
    u8 unk28[0xF8];
} Struct800F5B80;

extern Struct800F5B80 D_800F5B80[];
extern s32 D_800E1914;
extern Struct800B4EA0 *D_800B4EA0;

void func_8009ECB0(u8 arg0) {
    Struct800F5B80 *p;

    p = D_800F5B80;
    p = &p[arg0];
    if (p->unk27 == 0) {
        D_800B4EA0->unk2 = (p->unkC + D_800E1914)[1];
        D_800B4EA0->unkA = 0x40;
        D_800B4EA0->unkB = 0x40;
    }
    p->unkC = p->unkC + 2;
}
