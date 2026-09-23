#include "ctx.h"

typedef struct OTag {
    u32 addr : 24;
    u32 len : 8;
} OTag;

typedef struct {
    u32 addr : 24;
    u32 len : 8;
    u32 w[9];
} Prim;

typedef struct {
    u32 ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 unk0;
    Prim *prim;
    u32 unk8;
    s32 bufIdx;
    u8 pad[0x70];
    DrawBuf buf[2];
} GfxCtx;

typedef struct Unk800F5AC0 {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    u8 *unk4;
    u8 *unk8;
    u8 padC[4];
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u8 unk16;
} Unk800F5AC0;

extern Unk800F5AC0 D_800F5AC0;
extern GfxCtx D_800EC410;

#define ADDPRIM(ot, p) \
    ((OTag *)(p))->addr = ((OTag *)(ot))->addr; \
    ((OTag *)(ot))->addr = (u32)(p)

void func_8008E31C(void) {
    Prim *p;
    u32 *ot;
    s32 x;
    s32 j;
    s32 k;
    s32 y;
    s32 u;
    u32 v;

    x = 0x10;
    if ((D_800F5AC0.unk10 >>= 1), D_800F5AC0.unk0 == 1) {
        if (D_800F5AC0.unk10 < 2) {
            if (D_800F5AC0.unk16 != 0) {
                D_800F5AC0.unk0 = 2;
            }
        }
        x -= D_800F5AC0.unk10 * 2;
    }
    if (D_800F5AC0.unk0 == 5) {
        if (D_800F5AC0.unk10 < 2) {
            D_800F5AC0.unk0 = 0;
        }
        x -= 0x80 / (D_800F5AC0.unk10 + 1);
    }
    y = 0x18;
    v = D_800EC410.unk0;
    p = D_800EC410.prim;
    ot = &D_800EC410.buf[D_800EC410.bufIdx].ot[0];
    u = 0x1B - v % 28;
    for (j = 1; j >= 0; j--) {
        if (j == 0) {
            u = 0x1B - u;
        }
        for (k = 0; k < 0xC4; k += 0x1C) {
            p->len = 5;
            p->w[0] = 0xE1000217;
            p->w[1] = 0x65000000;
            p->w[2] = (y << 16) | ((x + k) & 0xFFFF);
            p->w[4] = 0x6001C;
            p->w[3] = (u + 0xC0) | 0x7EDDB000;
            ADDPRIM(ot, p);
            p = (Prim *)((u8 *)p + 0x18);
        }
        y += 0x9C;
    }
    y = 0x38;
    for (j = 7; j > 0; j--) {
        p->len = 5;
        p->w[0] = 0xE1000217;
        p->w[1] = 0x53AAB48C;
        p->w[2] = (y << 16) | ((x + 9) & 0xFFFF);
        p->w[3] = 0x503C28;
        p->w[4] = (y << 16) | ((x + 0xBB) & 0xFFFF);
        ADDPRIM(ot, p);
        p = (Prim *)((u8 *)p + 0x18);
        y += 0x12;
    }
    p->len = 9;
    p->w[0] = 0xE1000217;
    p->w[1] = 0x3AB4AA40;
    p->w[2] = (x & 0xFFFF) | 0x180000;
    p->w[3] = 0x54640C;
    p->w[4] = ((x + 0xC4) & 0xFFFF) | 0x180000;
    p->w[5] = 0x543208;
    p->w[6] = (x & 0xFFFF) | 0xBA0000;
    p->w[7] = 0x420C00;
    p->w[8] = ((x + 0xC4) & 0xFFFF) | 0xBA0000;
    ADDPRIM(ot, p);
    p = (Prim *)((u8 *)p + 0x28);
    D_800EC410.prim = p;
}
