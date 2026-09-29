#include "ctx.h"

typedef struct Pair {
    u16 unk0;
    s16 unk2;
} Pair;

typedef struct Item {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0xC];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x2C];
    u16 unk5C;
    u16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0xA];
    s16 unk70;
    u16 unk72;
    Pair *unk74;
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    s16 unk82;
    s16 unk84;
    s16 unk86;
} Item;

typedef struct BigElem {
    u8 pad[0x4078];
} BigElem;

typedef struct GlobalBlk {
    u8 pad00[0xC];
    s32 unkC;
    u8 pad10[0x70];
    BigElem elems[1];
} GlobalBlk;

extern GlobalBlk D_800EC410;
extern s32 D_800E7DC0;

typedef struct Flags {
    u8 pad0[0x48];
    s32 unk48;
} Flags;

extern Flags D_80139B70_textCursor;

extern void func_80030200(s16 *, void *);
extern void func_80014824(void *, s32);
extern void Model_PoseBones_800157A0(Item *, s32);
extern void Model_ProjectVerts_80016A80(Item *);
extern void Model_Draw_80017CF4(void *, s32 *, Item *);

void func_80137F48(Item *arr) {
    u8 m[8];
    s32 i;
    s32 dx, dy, dz;
    s32 n;
    s32 m1;
    Pair *tbl;
    Item *p;
    s32 bit;

    for (i = 0; i < 5; i++) {
        p = &arr[i];
        if (!(p->unk72 & 1)) {
            continue;
        }
        bit = 1 << i;
        if (D_80139B70_textCursor.unk48 & bit) {
            continue;
        }
        if ((m1 = p->unk7E) > 0) {
            dx = (p->unk78 - p->unk60) / m1;
            dy = (p->unk7A - p->unk62) / m1;
            dz = (p->unk7C - p->unk64) / m1;
            p->unk7E = --m1;
            p->unk60 += dx;
            p->unk62 += dy;
            p->unk64 += dz;
        }
        if ((n = p->unk86) > 0) {
            p->unk24 += (p->unk80 - p->unk24) / n;
            p->unk28 += (p->unk82 - p->unk28) / n;
            p->unk2C += (p->unk84 - p->unk2C) / n;
            p->unk86 = --n;
        }
        func_80030200(&p->unk60, m);
        func_80014824(m, p->unk14);
        p->unk5C++;
        tbl = p->unk74;
        if (tbl[p->unk5E].unk2 < p->unk5C) {
            p->unk5C = tbl[p->unk70].unk0;
            p->unk5E = p->unk70;
        }
        Model_PoseBones_800157A0(p, 1);
        Model_ProjectVerts_80016A80(p);
        Model_Draw_80017CF4(&D_800EC410.elems[D_800EC410.unkC], &D_800E7DC0, p);
    }
}
