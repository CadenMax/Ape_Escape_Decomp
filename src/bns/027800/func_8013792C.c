#include "ctx.h"

typedef struct { u8 unk0; u8 unk1; } StructPair;
typedef struct { StructPair pairs[4]; u8 pad; } StructA;
typedef struct { s16 pad[150]; s16 arr[24]; } StructB;

typedef struct {
    u8 unk_00[0x4078];
} Obj4078;

typedef struct {
    s32 unk_00;
    u8 *unk_04;
    s32 unk_08;
    s32 unk_0C;
    u8 unk_10[0x70];
    Obj4078 unk_80[1];
    u8 pad40F8[0x4036];
    u16 unk812E;
    u8 pad8130[0x1A4];
    u8 unk82D4;
    u8 unk82D5;
} Ctrl;

typedef struct {
    s16 x, y;
    u16 clut, tpage;
    void *ot;
} TextState;

typedef struct PadInfo {
    u8 pad[0x158];
    s32 unk158;
    s32 unk15C;
    s32 unk160;
    s32 unk164;
    s32 unk168;
} PadInfo;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
} PolyG4;

extern s32 D_80139BBC;
extern s32 D_80139BA4;
extern s32 D_80139BA8;
extern s32 D_80139BAC;
extern s32 D_80139BB4;
extern s32 D_80139BB8;
extern s32 D_80139BC0;
extern u8 D_80139BC4;
extern s32 D_80139BC8;
extern PadInfo D_800E53E0;
extern u32 D_800E5548;
extern StructB D_80138A00[];
extern StructA D_801398F4[];
extern s8 D_80139958[][4];
extern u8 D_801389E8[];
extern u8 D_801389F8[];
extern u8 D_80139B08[];
extern TextState D_80139CD0;
extern Ctrl D_800EC410;

extern void func_800870A8(s32);
extern void func_800878D0(s32);
extern void func_8008C4A0(s32, s32);
extern void func_8008C7D0();
extern s32 func_800116C0(void);
extern u8 *func_801387D8(u8 *, s32);
extern s32 func_80138808(u8 *);
extern void func_801386DC(u8 *);
extern s32 func_80097798(s32, s32);
extern s32 func_801382B4(s32, s32);

#define addPrimX(ot, prim) ({ void *_o = (ot); u32 _t = getaddr24(_o); setaddr24m(_o, (u32)(prim) << 8); setaddr24(prim, _t); })
#define PAD (D_800E53E0.unk160 & D_800E53E0.unk158)

s32 func_8013792C(void) {
    u32 pad;
    s32 i;
    s32 t;
    s32 r;
    u8 *s;
    s32 idx;
    s32 u;
    Obj4078 *ot;
    Ctrl *gc;

    switch (D_80139BBC) {
    case 0:
        if ((PAD & 3) == 3) {
            func_800870A8(0);
            return -1;
        }
        if (PAD & 0x800) {
            func_800878D0(2);
            if (D_80139BA4 < 0xB) {
                D_80139BBC = 3;
                D_80139BA8 = 0;
                D_80139BC8 = 0;
                while (1) {
                    if (D_80138A00[D_80139BA4].arr[D_80139BC8] == -2) {
                        D_80139BC8--;
                        break;
                    }
                    D_80139BC8++;
                }
            }
        } else if (PAD & 0x4000) {
            func_800878D0(0);
            D_80139BC4 = 8;
            D_80139BA4 += 3;
            if (D_80139BA4 >= 0xB) {
                D_80139BA4 %= 3;
            }
        } else if (PAD & 0x1000) {
            func_800878D0(0);
            D_80139BC4 = 8;
            D_80139BA4 -= 3;
            if (D_80139BA4 < 0) {
                D_80139BA4 = (D_80139BA4 + 3) % 3 + 9;
                if (D_80139BA4 >= 0xB) {
                    D_80139BA4 = (D_80139BA4 - 9) + 6;
                }
            }
        } else if (PAD & 0x8004) {
            func_800878D0(0);
            D_80139BC4 = 8;
            D_80139BA4 = (D_80139BA4 / 3) * 3 + (D_80139BA4 + 2) % 3;
            if (D_80139BA4 >= 0xB) {
                D_80139BA4 = 0xA;
            }
        } else if (PAD & 0x2008) {
            func_800878D0(0);
            D_80139BC4 = 8;
            D_80139BA4 = (D_80139BA4 / 3) * 3 + (D_80139BA4 + 4) % 3;
            if (D_80139BA4 >= 0xB) {
                D_80139BA4 = 0xA;
            }
        }
draw:
        func_8008C4A0(0x82, 0xA);
        func_8008C7D0(D_801389E8);
        for (i = 0; i < 0xB; i++) {
            if (i == D_80139BA4) {
                t = 5 - D_80139BC4;
            } else {
                t = 0;
            }
            func_8008C4A0((i % 3) * 80 + (u = t / 2 + 0x82), (i / 3) * 15 + 0x1C);
            func_8008C7D0(D_801389F8, &D_80138A00[i]);
        }
        ((PolyG4 *)D_800EC410.unk_04)->len = 8;
        ((PolyG4 *)D_800EC410.unk_04)->code = 0x38;
        ((PolyG4 *)D_800EC410.unk_04)->code |= 2;
        ((PolyG4 *)D_800EC410.unk_04)->x0 = (D_80139BA4 % 3) * 80 + 0x7C;
        ((PolyG4 *)D_800EC410.unk_04)->y0 = (D_80139BA4 / 3) * 15 + 0x1E;
        ((PolyG4 *)D_800EC410.unk_04)->x1 = (D_80139BA4 % 3) * 80 + 0xBA;
        ((PolyG4 *)D_800EC410.unk_04)->y1 = (D_80139BA4 / 3) * 15 + 0x1E;
        ((PolyG4 *)D_800EC410.unk_04)->x2 = (D_80139BA4 % 3) * 80 + 0x7C;
        ((PolyG4 *)D_800EC410.unk_04)->y2 = (D_80139BA4 / 3) * 15 + 0x25;
        ((PolyG4 *)D_800EC410.unk_04)->x3 = (D_80139BA4 % 3) * 80 + 0xBA;
        ((PolyG4 *)D_800EC410.unk_04)->y3 = (D_80139BA4 / 3) * 15 + 0x25;
        ((PolyG4 *)D_800EC410.unk_04)->r0 = 0xF5;
        ((PolyG4 *)D_800EC410.unk_04)->g0 = 0xDC;
        ((PolyG4 *)D_800EC410.unk_04)->b0 = 0xC8;
        ((PolyG4 *)D_800EC410.unk_04)->r1 = 0xE6;
        ((PolyG4 *)D_800EC410.unk_04)->g1 = 0x46;
        ((PolyG4 *)D_800EC410.unk_04)->b1 = 0x28;
        ((PolyG4 *)D_800EC410.unk_04)->r2 = 0xC4;
        ((PolyG4 *)D_800EC410.unk_04)->g2 = 0x46;
        ((PolyG4 *)D_800EC410.unk_04)->b2 = 0x3C;
        ((PolyG4 *)D_800EC410.unk_04)->r3 = 0x5F;
        ((PolyG4 *)D_800EC410.unk_04)->g3 = 0xA;
        ((PolyG4 *)D_800EC410.unk_04)->b3 = 8;
        addPrimX(&D_800EC410.unk_80[D_800EC410.unk_0C], D_800EC410.unk_04);
        D_800EC410.unk_04 += 0x24;
        D_80139BC4 >>= 1;
        break;
    case 1:
        if (func_800116C0() < 0) {
            return -2;
        }
        break;
    case 3:
        if (D_80139BA4 < 0xA) {
            s = func_801387D8(D_80139B08, D_80139BA4);
            D_80139CD0.x = 0xC0 - func_80138808(s) / 2;
            D_80139CD0.y = 0x2B;
            D_80139CD0.clut = 0x3FA3;
            D_80139CD0.ot = &D_800EC410.unk_80[D_800EC410.unk_0C];
            func_801386DC(s);
        }
        if (D_80139BB8 != 0) {
            break;
        }
        switch (D_800E5548) {
        case 0x80:
        case 0x10:
            func_800870A8(1);
            func_800878D0(1);
            return -7;
        case 0x20:
        case 0x40:
        case 0x800:
            if (D_80139958[D_80139BA4][D_80139BAC] == -1) {
                break;
            }
            idx = D_801398F4[D_80139BA4].pairs[D_80139BAC].unk1;
            D_800EC410.unk812E = D_80138A00[D_80139BA4].arr[idx];
            D_80139BA8 = idx;
            r = func_80097798(D_80138A00[D_80139BA4].arr[idx], D_800E53E0.unk168);
            if (D_800E53E0.unk168 == 0x800) {
                if (r != 3) {
                    break;
                }
                if (D_800EC410.unk812E == 0x57) {
                    break;
                }
            }
            func_800870A8(1);
            func_800878D0(3);
            D_800EC410.unk82D4 = D_80139BA4;
            D_800EC410.unk82D5 = D_80139BAC;
            if (r == 0) {
                return -3;
            }
            if (r == 2) {
                return -6;
            }
            if (r == 3) {
                return -8;
            }
            return -4;
        case 0x2000:
            if (D_801398F4[D_80139BA4].pairs[0].unk0 > D_80139BAC + 1 && func_801382B4(D_80139BA4, D_80139BAC + 1) != 0) {
                D_80139BC0 = 0;
                D_80139BAC++;
                func_800878D0(0);
                break;
            }
            if (D_80139BA4 < 9 && func_801382B4(D_80139BA4 + 1, 0) != 0) {
                D_80139BB8 = -1;
                D_80139BB4 = 0;
                D_80139BC0 = 0;
                func_800878D0(0xB);
            }
            break;
        case 0x8000:
            if (D_80139BAC > 0) {
                D_80139BAC--;
                D_80139BC0 = 0;
                func_800878D0(0);
            } else if (D_80139BA4 != 0) {
                D_80139BB4 = 0;
                D_80139BB8 = 1;
                D_80139BC0 = 0;
                func_800878D0(0xB);
            }
            break;
        case 4:
            if (D_80139BA4 != 0) {
                D_80139BB4 = 0;
                D_80139BB8 = 1;
                D_80139BC0 = 0;
                func_800878D0(0xB);
            }
            break;
        case 8:
            if (D_80139BA4 < 9 && func_801382B4(D_80139BA4 + 1, 0) != 0) {
                D_80139BB8 = -1;
                D_80139BB4 = 0;
                D_80139BC0 = 0;
                func_800878D0(0xB);
            }
            break;
        case 0x100:
        case 0x1000:
        case 0x4000:
            break;
        }
        break;
    }
    return 0;
}
