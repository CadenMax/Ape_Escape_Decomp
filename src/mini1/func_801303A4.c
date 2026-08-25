#include "ctx.h"

typedef struct Struct8017EBB8 {
    char unk0[0xC];
    s32 unkC;
    char unk10[0x17];
    u8 unk27;
    char unk28[0xF8];
} Struct8017EBB8;

typedef struct Struct8018070C {
    char unk0[2];
    u8 unk2;
    char unk3[7];
    u8 unkA;
    u8 unkB;
} Struct8018070C;

extern Struct8017EBB8 D_8017EBB8[];
extern u8 *D_8017EB94;
extern Struct8018070C *D_8018070C;

void func_801303A4(u8 arg0) {
    Struct8017EBB8 *p;

    p = D_8017EBB8;
    p = &p[arg0];
    if (p->unk27 == 0) {
        D_8018070C->unk2 = D_8017EB94[p->unkC + 1];
        D_8018070C->unkA = 0x40;
        D_8018070C->unkB = 0x40;
    }
    p->unkC = p->unkC + 2;
}
