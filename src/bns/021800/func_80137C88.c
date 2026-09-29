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
            u8 pad[0x8128 - 0x80];
            u16 unk8128;
            u8 pad812A[2];
            u16 unk812C;
            u16 unk812E;
            u8 pad8130[0x82D4 - 0x8130];
            u8 unk82D4;
            u8 unk82D5;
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
    u8 pad0[4];
    s16 unk4;
    u8 pad6[6];
    s16 unkC;
    u8 padE[6];
    s16 unk14;
    u8 pad16[8];
    s8 unk1E;
} Cfg;

typedef struct {
    u8 pad[0x158];
    u32 unk158;
    u8 pad15C[4];
    u32 unk160;
} Pad;

extern Gfx D_800EC410;
extern State D_8013B9D8_textCursor;
extern s32 D_8013AEE0;
extern s16 D_8013B4BC;
extern s16 D_8013B4BE;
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

extern Cfg D_8013AF24;
extern void Load_StartTable_80011104(s32, s32);
extern void func_8013AB40(void);

s32 func_80137C88(void) {
    SVECTOR sv;
    s32 x;
    s32 y;

    switch (D_8013AEE0) {
    case 0:
        if (D_8013B4BC != 0 && Load_Poll_800116C0() < 0) {
            func_80086248();
            D_8013B4BC = 0;
        }
        D_8013B4BE += 2;
        if (D_8013B4BE < 0x79) {
            return 0;
        }
        if (D_8013B4BC != 0) {
            return 0;
        }
        D_8013B4BE = 0;
        func_80138138(2);
        switch (D_800EC410.u.s.unk8128) {
        case 0xB:
            break;
        case 0x12:
            D_8013AF24.unk4 = 3;
            break;
        case 0x17:
            D_8013AF24.unk4 = 4;
            D_8013AF24.unkC = 5;
            D_8013AF24.unk14 = 6;
            D_8013AF24.unk1E = -1;
            switch (D_800EC410.u.s.unk812C) {
            case 7:
                D_800EC410.u.s.unk82D4 = 2;
                D_800EC410.u.s.unk82D5 = 0;
                break;
            case 0xE:
                D_800EC410.u.s.unk82D4 = 5;
                D_800EC410.u.s.unk82D5 = 0;
                break;
            }
            break;
        }
        func_801385B0();
        func_80136000(&D_8013B9D8_textCursor.unk10, &D_8013B9D8_textCursor.unk18);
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
            D_8013B4BC = 2;
            D_8013AEE0 = 3;
            D_8013B9D8_textCursor.unk28 = 0;
            D_8013B9D8_textCursor.unk2A = 10;
        }
        break;
    case 3:
        if (D_8013B4BC == 1 && Load_Poll_800116C0() < 0) {
            D_8013B4BC = 0;
        }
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
            if (--D_8013B9D8_textCursor.unk2A < 0) {
                D_8013B9D8_textCursor.unk28 = 2;
                Load_StartTable_80011104(1, D_800EC410.u.s.unk812E);
                D_8013B4BC = 1;
                if (D_800EC410.u.s.unk812E != 0x13 && D_800EC410.u.s.unk812E != 0x24) {
                    func_800870A8(1);
                }
            }
        }
        if (D_8013B4BC == 0) {
            D_8013B4BC = 1;
            return -1;
        }
        return 0;
    }
    func_801385B0();
    func_80136000(&D_8013B9D8_textCursor.unk10, &D_8013B9D8_textCursor.unk18);
    func_801399DC(D_8013B730);
    func_8013AB40();
    return 0;
}
