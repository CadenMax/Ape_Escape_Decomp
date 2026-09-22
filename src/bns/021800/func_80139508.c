#include "ctx.h"

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    u32 xy;
    u16 uv;
    u16 clut;
    u32 wh;
} TpSprt;

typedef struct {
    u32 flags;
    TpSprt *prim;
    u32 *ot;
    s32 index;
    u8 pad[0x8118];
    u16 unk8128;
    u16 pad812A[2];
    u16 unk812E;
} Gfx;

extern Gfx D_800EC410;
extern TpSprt *D_800EC414;
void func_80139508(void) {
    TpSprt *p = D_800EC410.prim;
    u32 *ot = D_800EC410.ot;

    p->xy = 0x1E001E;
    switch (D_800EC410.unk812E) {
    case 0x13:
        p->xy = 0x1E003E;
        p->len = 5;
        p->code = 0x67;
        p->mode = 0xE100022A;
        p->uv = 0;
        p->clut = 0x3C2B;
        p->wh = 0x3000C0;
        break;
    case 0x24:
        p->xy = 0x1E003E;
        p->len = 5;
        p->code = 0x67;
        p->uv = 0x4000;
        p->mode = 0xE100022A;
        p->clut = 0x3C6B;
        p->wh = 0x3000C0;
        break;
    default:
        p->len = 5;
        p->mode = 0xE100022B;
        p->code = 0x65;
        p->wh = 0x200100;
        p->xy = 0x1E001E;
        switch (D_800EC410.unk8128) {
        case 0xA:
            p->uv = 0;
            p->clut = 0x3C37;
            break;
        case 0x12:
            p->uv = 0x2000;
            p->clut = 0x3637;
            break;
        }
        break;
    }
    addPrim24(ot, p);
    p++;
    D_800EC414 = p;
}
