#include "ctx.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u32 rgbc;
    u32 xy;
    u32 wh;
} TileW;

typedef struct {
    u32 ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 flags;
    TileW *prim;
    u32 *ot;
    s32 index;
    u8 pad10[0x70];
    union {
        DrawBuf buf[2];
        struct {
            u8 pad[0x812E - 0x80];
            u16 unk812E;
        } s;
    } u;
} Gfx;

typedef struct {
    u8 pad0[0x10];
    SVECTOR unk10;
    SVECTOR unk18;
    s16 *unk20;
    u8 pad24[4];
    s16 unk28;
    s16 unk2A;
    u8 pad2C[0x48 - 0x2C];
    s32 unk48;
} State;

typedef struct {
    u8 pad[0x158];
    u32 unk158;
    u8 pad15C[4];
    u32 unk160;
} Pad;

extern Gfx D_800EC410;
extern State D_8013B9D8_textCursor;
extern s32 D_8013AEE0;
extern s16 D_8013B4B4;
extern s16 D_8013B4B6;
extern u8 D_8013B730[];
extern Pad D_800E53E0;

extern s32 Load_Poll_800116C0(void);
extern void func_80086248(void);
extern s32 Room_Kind_80010CA4(s32);
extern void func_80138138(s32);
extern void func_801380DC(void);
extern void func_80138118(void);
extern void func_801385B0(void);
extern void func_80136000(SVECTOR *, SVECTOR *);
extern void func_80016F54(void);
extern void func_801399DC(void *);
extern void Sound_PlaySE_800878D0(s32);
extern void func_80139FF0(s32, s32);
extern void func_8013A144(s32, s32);
extern void func_800870A8(s32);
extern void func_80136EAC(void);
extern void func_8013A3F4(void);

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24m(p, t); }

s32 func_80137198(void) {
    s32 n;
    s32 x;
    s32 y;
    TileW *t;

    switch (D_8013AEE0) {
    case 0:
        if (D_8013B4B4 != 0 && Load_Poll_800116C0() < 0) {
            func_80086248();
            D_8013B4B4 = 0;
        }
        D_8013B4B6 += 2;
        if (D_8013B4B6 < 0x79) {
            return 0;
        }
        if (D_8013B4B4 != 0) {
            return 0;
        }
        D_8013B4B6 = 0;
        if (Room_Kind_80010CA4(D_800EC410.u.s.unk812E) == 10) {
            n = 2;
        } else {
            n = 1;
        }
        func_80138138(n);
        if (D_8013B9D8_textCursor.unk48 != 0) {
            func_801380DC();
        }
        func_80138118();
        func_801385B0();
        func_80136000(&D_8013B9D8_textCursor.unk10, &D_8013B9D8_textCursor.unk18);
        func_80016F54();
        func_801399DC(D_8013B730);
        D_8013AEE0 = 1;
        D_8013B9D8_textCursor.unk28 = 0;
        D_8013B9D8_textCursor.unk2A = 0;
        Sound_PlaySE_800878D0(0xAC);
        return 0;
    case 1:
        y = D_8013B9D8_textCursor.unk2A;
        if (y < 6) {
            x = y * 192 / 5;
            if (x > 0xC0) {
                x = 0xC0;
            }
            y = 2;
        } else {
            x = 0xC0;
            y = (y - 5) * 30;
            if (y > 0x80) {
                y = 0x80;
            }
        }
        func_80139FF0(x, y);
        if (++D_8013B9D8_textCursor.unk2A >= 11) {
            D_8013B9D8_textCursor.unk28 = 2;
        }
        return 0;
    case 2:
        if ((D_800E53E0.unk158 & D_800E53E0.unk160 & 0x860) || *D_8013B9D8_textCursor.unk20 == 0x3FC0) {
            Sound_PlaySE_800878D0(0xAD);
            D_8013B4B4 = 1;
            D_8013AEE0 = 3;
            D_8013B9D8_textCursor.unk28 = 0;
            D_8013B9D8_textCursor.unk2A = 10;
        }
        break;
    case 3:
        if (D_8013B9D8_textCursor.unk28 < 2) {
            y = D_8013B9D8_textCursor.unk2A;
            if (y < 6) {
                x = y * 192 / 5;
                if (x > 0xC0) {
                    x = 0xC0;
                }
                y = 2;
            } else {
                x = 0xC0;
                y = (y - 5) * 30;
                if (y > 0x80) {
                    y = 0x80;
                }
            }
            func_8013A144(x, y);
        }
        if (--D_8013B9D8_textCursor.unk2A < 0) {
            func_800870A8(1);
            return -1;
        }
        return 0;
    }
    func_801385B0();
    func_80136000(&D_8013B9D8_textCursor.unk10, &D_8013B9D8_textCursor.unk18);
    func_80016F54();
    func_801399DC(D_8013B730);
    if (Room_Kind_80010CA4(D_800EC410.u.s.unk812E) == 10) {
        func_80136EAC();
    }
    t = D_800EC410.prim;
    t->len = 3;
    t->rgbc = 0;
    ((u8 *)t)[7] = 0x60;
    t->xy = 0;
    t->wh = 0x1000180;
    { DrawBuf *b = &D_800EC410.u.buf[D_800EC410.index]; addp(&b->ot[0xFFF], t); }
    t++;
    D_800EC410.prim = t;
    func_8013A3F4();
    return 0;
}
