#include "ctx.h"

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    u32 xy;
    u8 u, v;
    u16 clut;
    u32 wh;
} Prim;

typedef struct {
    u32 ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 flags;
    Prim *prim;
    u32 *ot;
    s32 index;
    u8 pad[0x70];
    DrawBuf buf[2];
} Gfx;

typedef struct {
    u8 pad0[0x1C];
    s16 unk1C;
    u8 pad1E[0x5E - 0x1E];
    char unk5E[0xC];
    char unk6A[0x88 - 0x6A];
} Rec;

typedef struct {
    u8 pad0[0x7C];
    u8 unk7C;
} Actor;

extern Gfx D_800EC410;
extern Rec *D_800B4DB0;
extern char D_800B02F4[];
extern char D_800B02FC[];
extern char D_800B0304[];
extern char D_800B030C[];
extern char D_800B0314[];

extern void func_80082310(s32);
extern void func_8008231C(char *, s32, s32, s32);
extern s32 func_800822C4(char *);
extern void func_80060244(s32, s32);
extern void func_80060354(s32, s32, s32, s32);

void func_80060468(Actor *arg0) {
    Rec *r;
    Prim *p;
    u32 *ot;
    char *s;
    s16 n;
    s32 d;
    s32 v;
    s32 h;
    s32 t;

    if (arg0 == 0) {
        return;
    }
    func_80082310(0);
    r = &D_800B4DB0[arg0->unk7C];
    func_8008231C(D_800B02F4, 0x38, 0x18, 2);
    func_8008231C(r->unk5E, 0x20, 0x30, 2);
    n = r->unk1C / 1000;
    d = (s16)(n % 10);
    s = D_800B0314;
    while (*s != 0) {
        s++;
    }
    if (d < 6) {
        s[-1] = d + 0x6A;
    } else {
        s[-1] = d + 0x74;
    }
    func_8008231C(D_800B0314, 0xC4 - func_800822C4(D_800B0314), 0x40, 2);
    func_8008231C(D_800B02FC, 0xE0, 0x20, 2);
    func_8008231C(D_800B0304, 0xE0, 0x30, 2);
    func_8008231C(D_800B030C, 0xE0, 0x40, 2);
    func_8008231C(r->unk6A, (0x180 - func_800822C4(r->unk6A)) / 2, 0xC8, 2);

    p = D_800EC410.prim;
    ot = &D_800EC410.buf[D_800EC410.index].ot[4096];
    p->len = 5;
    p->mode = 0xE100023A;
    p->code = 0x67;
    p->wh = 0x180018;
    p->xy = 0x100020;
    p->u = (D_800EC410.flags & 0x10) ? 0 : 0x18;
    p->v = 0xA8;
    p->clut = 0x75EB;
    addPrim24(ot, p);
    p++;
    D_800EC410.prim = p;

    v = r->unk1C;
    h = v / 100;
    func_80060244(0, h % 10);
    t = v / 10;
    func_80060244(1, t - h * 10);
    func_80060244(2, v - t * 10);
    func_80060354(0x1C, 0x14, func_800822C4(D_800B02F4) + 0x20, 0x18);
    func_80060354(0x1C, 0x2C, 0xB0, 0x28);
    func_80060354(0xDC, 0x1C, 0x80, 0x38);
    func_80060354(0x1C, 0xC4, 0x140, 0x18);
}
