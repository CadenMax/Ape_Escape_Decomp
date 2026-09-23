#include "ctx.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    u32 addr:24;
    u32 len:8;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
} PolyG4;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 unk0;
    PolyG4 *prim;
    u32 unk8;
    s32 bufIdx;
    u8 pad[0x70];
    DrawBuf buf[2];
} GfxCtx;

typedef struct {
    u8 pad[0x158];
    u32 unk158;
    u32 pad15C;
    u32 unk160;
    u32 pad164;
    u32 unk168;
} Pad;

typedef struct {
    u8 name[0x10];
    u8 name2[8];
    u16 val;
} Rec;

extern GfxCtx D_800EC410;
extern Pad D_800E53E0;
extern u8 D_80136AA0[];
extern u8 D_80136AB8[];
extern s32 D_80136FC4[];
extern s32 D_80136B40;
extern s32 D_80136B44;
extern s32 D_80136B48;
extern s32 D_80136B4C;
extern s32 D_80136B50;
extern Rec D_80136B54[];
extern u16 D_80136FB4;
extern void func_8008CD40(s32, s32);
extern void func_8008CCDC(u8 *, ...);
extern void func_800878D0(s32);
extern void func_80011194(u16 *);
extern s32 func_800116C0(void);
extern void func_800125B8(void);

s32 func_80136244(void) {
    s32 i;
    s32 btn;
    s32 b0;
    Pad *pad;

    func_8008CD40(0x64, 0x28);
    func_8008CCDC(D_80136AA0);
    for (i = 0; i < 3; i++) {
        func_8008CD40(0xA0, 0x64 + i * 20);
        func_8008CCDC(D_80136AB8, D_80136FC4[i]);
    }
    func_8008CD40(0xBE, 0x96);
    func_8008CCDC(D_80136AB8, D_80136B54[D_80136B40].name);
    func_8008CD40(0x104, 0x96);
    func_8008CCDC(D_80136AB8, D_80136B54[D_80136B40].name2);
    D_800EC410.prim->len = 8;
    D_800EC410.prim->code = 0x38;
    D_800EC410.prim->code |= 2;
    D_800EC410.prim->x0 = 0x90;
    D_800EC410.prim->y0 = D_80136B50 * 20 + 0x66;
    D_800EC410.prim->x1 = 0x108;
    D_800EC410.prim->y1 = D_80136B50 * 20 + 0x66;
    D_800EC410.prim->x2 = 0x90;
    D_800EC410.prim->y2 = D_80136B50 * 20 + 0x6D;
    D_800EC410.prim->x3 = 0x108;
    D_800EC410.prim->y3 = D_80136B50 * 20 + 0x6D;
    D_800EC410.prim->r0 = 0xF5;
    D_800EC410.prim->g0 = 0xDC;
    D_800EC410.prim->b0 = 0xC8;
    D_800EC410.prim->r1 = 0xE6;
    D_800EC410.prim->g1 = 0x46;
    D_800EC410.prim->b1 = 0x28;
    D_800EC410.prim->r2 = 0xC4;
    D_800EC410.prim->g2 = 0x46;
    D_800EC410.prim->b2 = 0x3C;
    D_800EC410.prim->r3 = 0x5F;
    D_800EC410.prim->g3 = 0xA;
    D_800EC410.prim->b3 = 8;
    D_800EC410.prim->addr = D_800EC410.buf[D_800EC410.bufIdx].ot->addr;
    D_800EC410.buf[D_800EC410.bufIdx].ot->addr = (u32)D_800EC410.prim;
    D_800EC410.prim = (PolyG4 *)((u8 *)D_800EC410.prim + 0x24);
    pad = &D_800E53E0;
    b0 = pad->unk158 & pad->unk160;
    if (b0 & 0x800) {
        func_800878D0(2);
        if (D_80136B50 == 0) {
            return -1;
        }
        if (D_80136B50 == 1) {
            D_80136B4C = D_80136B50;
            D_80136B44 = 0;
        } else {
            D_80136B4C = 2;
            D_80136B44 = 0xAC;
            D_80136FB4 = D_80136B54[D_80136B40].val;
            D_80136B48 = 0;
            func_80011194(&D_80136FB4);
            while (func_800116C0() >= 0) {
                func_800125B8();
            }
            return 0;
        }
    } else {
        btn = pad->unk168;
        if (btn & 0x1000) {
            func_800878D0(0);
            if (--D_80136B50 < 0) {
                D_80136B50 = 2;
            }
        } else if (btn & 0x4000) {
            func_800878D0(0);
            if (++D_80136B50 >= 3) {
                D_80136B50 = 0;
            }
        } else if (btn & 0x8000) {
            func_800878D0(0);
            if (--D_80136B40 < 0) {
                D_80136B40 = 0x2A;
            }
        } else if (btn & 0x2000) {
            func_800878D0(0);
            if (++D_80136B40 >= 0x2B) {
                D_80136B40 = 0;
            }
        }
    }
    return 0;
}
