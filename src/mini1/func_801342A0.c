#include "ctx.h"

typedef struct Struct8017EBB0 {
    char unk0[0x10];
    s32 unk10;
} Struct8017EBB0;

typedef struct Struct8017E4C0 {
    s32 unk0;
    Struct8017EBB0 *unk4;
    s32 unk8;
} Struct8017E4C0;

typedef struct Struct8017EBB8 {
    char unk0[0x18];
    s32 unk18;
    char unk1C[0x4];
    u8 unk20;
    char unk21[0x3];
    u8 unk24;
    u8 unk25;
    char unk26[0xBE];
    u8 unkE4;
    char unkE5[0x3B];
} Struct8017EBB8;

extern Struct8017EBB8 D_8017EBB8[];
extern Struct8017E4C0 D_8017E4C0[];
extern Struct8017EBB0 *D_8017EBB0;

void func_801342A0(s16 arg0) {
    Struct8017EBB8 *p;
    Struct8017EBB0 *q;
    u8 t;
    s32 v;

    p = D_8017EBB8;
    p += arg0;
    q = D_8017E4C0[p->unk20].unk4;
    D_8017EBB0 = q;
    t = p->unk24;
    if (t == 1 && q->unk10 != -1) {
        v = D_8017E4C0[p->unk20].unk0;
        if (v == t) {
            p->unk25 = v;
            p->unkE4 = 0;
        }
    }
    p->unk18 = 0;
}
