#include "ctx.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    s16 x, y;
    u16 uv;
    u16 clut;
    u32 wh;
} Sprt;

typedef struct {
    u32 ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 flags;
    Sprt *prim;
    u32 *ot;
    s32 index;
    u8 pad[0x70];
    DrawBuf buf[2];
} Gfx;

typedef struct {
    u8 pad0[0x98];
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    u8 unkA0;
    u8 unkA1;
    u8 unkA2;
} State;

extern Gfx D_800EC410;
extern State D_800F51E0_gadgets;
extern u32 D_800B27F4[];
extern s8 D_800EC392_heldGadget;
extern s16 D_800F527C;
extern Sprt *func_80081A7C(s32 x, s32 y, s32 n, Sprt *p);

void func_8008146C(void) {
    Sprt *p;
    u32 *ot;
    s32 x;
    s32 i;
    s32 y;
    s32 n;

    ot = (u32 *)((u8 *)&D_800EC410.buf[D_800EC410.index] + 0x4000);
    p = D_800EC410.prim;
    x = D_800F51E0_gadgets.unk98;
    for (i = 0, y = 0x5A; i < 3; i++, y += 12) {
        p->code = 0x65;
        p->len = 5;
        p->mode = 0xE100021A;
        p->x = x + 0x15;
        p->y = y;
        *(u32 *)&p->uv = D_800B27F4[i];
        p->wh = 0x100010;
        addPrim24(ot, p);
        p++;
        switch (i) {
        case 1:
            n = D_800F51E0_gadgets.unkA1;
            break;
        case 2:
            n = D_800F51E0_gadgets.unkA2;
            break;
        default:
            n = -1;
            break;
        }
        p = func_80081A7C(x + 0x25, y + 3, n, p);
        if (i == D_800F51E0_gadgets.unkA0) {
            p->uv = 0xA040;
            p->len = 5;
            p->mode = 0xE100021A;
            p->code = 0x67;
            p->x = x + 0xE;
            p->y = y;
            p->wh = 0x100030;
            p->clut = 0x786B;
            addPrim24(ot, p);
            p++;
            p->mode = 0xE100025A;
            p->uv = 0xB040;
            p->len = 5;
            p->code = 0x67;
            p->x = x + 0xE;
            p->y = y;
            p->wh = 0x100030;
            p->clut = 0x78AB;
            addPrim24(ot, p);
            p++;
        }
    }
    if (D_800F51E0_gadgets.unk9C > 0) {
        D_800F51E0_gadgets.unk98 = x - 10;
        if (x < 310) {
            D_800F51E0_gadgets.unk98 = 300;
        }
    } else {
        D_800F51E0_gadgets.unk98 += 10;
        D_800F51E0_gadgets.unk98 += x;
        if (x > 400) {
            D_800F51E0_gadgets.unk98 = 400;
            D_800F51E0_gadgets.unk9C = 0;
        }
    }
    if (D_800EC392_heldGadget != 3) {
        D_800F527C = -1;
    }
    if (D_800F51E0_gadgets.unk9A > 0) {
        D_800F51E0_gadgets.unk9A--;
    }
    D_800EC410.prim = p;
}
