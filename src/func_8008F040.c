#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Unk8F040;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10[10];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A[7];
} EntryB;

typedef struct {
    s16 pad0[9];
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 pad18[4];
} EntryC;

typedef struct {
    u8 pad0[0x8214];
    EntryB *unk8214;
} Unk800EC410;

extern Unk800EC410 D_800EC410;
extern EntryC *D_800B4E24;

s32 func_8008F040(Unk8F040 *arg0) {
    EntryB *p;
    s16 t;

    p = &D_800EC410.unk8214[arg0->unk4];
    p->unk24 = p->unk0;
    p->unk26 = p->unk2;
    p->unk28 = p->unk4;
    if (arg0->unk0 == 1) {
        t = arg0->unk8;
        if (t == 0xA || t == 0xC) {
            arg0->unkE = p->unk6 * 2;
            arg0->unk10 = p->unkA + 0x400;
        } else {
            arg0->unkE = p->unk6 + 0x400;
            arg0->unk10 = p->unkA * 2;
        }
        if (arg0->unkC != 0) {
            arg0->unk2 = 0;
            arg0->unk6 = p->unk8;
        } else {
            arg0->unk2 = 3;
            arg0->unk6 = 0;
        }
    } else if (arg0->unkC == 0) {
        arg0->unk2 = 4;
        arg0->unk6 = 0;
    } else {
        arg0->unk2 = 1;
        arg0->unk6 = p->unk8;
        if (p->unkE >= 0) {
            D_800B4E24[p->unkE].unk12 -= p->unk8;
        }
        p->unk2 -= p->unk8;
        if (p->unkE >= 0) {
            D_800B4E24[p->unkE].unk16 = 0;
        }
    }
    return 0;
}
