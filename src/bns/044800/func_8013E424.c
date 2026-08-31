#include "ctx.h"

typedef struct Thing {
    /* 0x00 */ char pad0[8];
    /* 0x08 */ u16 unk8;
    /* 0x0A */ char padA[4];
    /* 0x0E */ s16 unkE;
    /* 0x10 */ char pad10[8];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ char pad1A[12];
    /* 0x26 */ u16 unk26;
    /* 0x28 */ char pad28[16];
} Thing;

typedef struct Obj {
    /* 0x00 */ u32 *unk0;
    /* 0x04 */ char pad4[0x14];
    /* 0x18 */ s16 unk18;
    /* 0x1A */ char pad1A[6];
} Obj;

typedef struct Arg {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ char padC[8];
    /* 0x14 */ s16 unk14;
} Arg;

typedef struct Bank {
    /* 0x0000 */ char pad0[0x8214];
    /* 0x8214 */ Thing *unk8214;
} Bank;

extern Bank D_800EC410;
extern Obj *D_800B4E24;

s32 func_8013E424(Arg *arg0) {
    Thing *p1;
    Thing *p2;
    s16 idx;

    p1 = &D_800EC410.unk8214[arg0->unk4];
    p1->unk26 = p1->unk8;
    p2 = &D_800EC410.unk8214[arg0->unkA];
    p2->unk26 = p2->unk8;
    idx = p1->unkE;
    if (idx >= 0) {
        *D_800B4E24[idx].unk0 |= 0x2000;
    }
    if (arg0->unk14 == 0) {
        arg0->unk2 = 0;
        arg0->unk6 = 0;
    } else {
        arg0->unk2 = 4;
        arg0->unk6 = 0;
        idx = p1->unkE;
        if (idx >= 0) {
            D_800B4E24[idx].unk18 = 0x2000;
        }
        p1->unk8 = 0;
        p1->unk18 |= 0x8000;
        p2->unk8 = 0;
        p2->unk18 |= 0x8000;
    }
    return 0;
}
