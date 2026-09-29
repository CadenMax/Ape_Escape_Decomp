#include "ctx.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

typedef struct {
    u8 pad0[0x18];
    u8 isbg;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 pad1C[0x5C - 0x1C];
} DrawEnv;

typedef struct {
    DrawEnv draw;
    u8 disp[0x14];
    u32 ot[0x1001];
    u8 pad[4];
} DrawBuf;

typedef struct {
    u32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    DrawBuf buf[2];
    u8 pad[0x8128 - 0x8100];
    u16 unk8128;
    u8 pad812A[4];
    u16 unk812E;
} GfxCtx;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    void *unk8;
    s32 unkC;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 pad16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 pad1E;
    void *unk20;
    u8 pad24[4];
    s16 unk28;
    s16 pad2A;
    s16 unk2C;
    u8 pad2E[0x48 - 0x2E];
    s32 unk48;
    s32 unk4C;
    u8 pad50[0x58 - 0x50];
    s32 unk58;
} Ctl;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Unk800EC060;

typedef struct {
    s16 unk0;
    u8 pad2[6];
    s16 unk8;
    u8 padA[6];
    s16 unk10;
} Unk801389F4;

extern Unk8 D_801388C0;
extern GfxCtx D_800EC410;
extern Unk800EC060 D_800EC060;
extern Ctl D_80138CE0;
extern Unk801389F4 D_801389F4;
extern s16 D_801389F0;
extern s16 D_80138A04;
extern s32 D_80138D28;
extern u8 D_800F51E0_gadgets[];

extern void func_8005D00C(void);
extern void func_80028370(s32);
extern void func_80028870(void *, s32, s32, s32);
extern void func_8002FB10(s32);
extern void func_80015D78(s32, s32, s32, s32);
extern void func_800286EC(s32);
extern void Load_StartList_80011194(void *);
extern void func_80013254(s32);
extern void func_8005DF78(void);
extern s32 func_80136954(void);
extern void func_8002E540(s32);
extern void func_80137CD0(void);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void Cd_Manage_800125B8(void);
extern void func_8001231C(void);
extern void func_800870A8(s32);
extern void Load_StartTable_80011104(s32, u16);
extern s32 Load_Poll_800116C0(void);

/* The Professor hands over a new gadget (mode 0x10; module bns.02D000). Its
 * text: "I've invented a new gadget," "It's called Water Net / Monkey Radar /
 * SlingShot / Dash Hoop / Propeller / RC Car," "Try it out in the training
 * room." Then goes to mode 0x11 (training room, presumably). Reached from
 * the level select when func_80097798 returns 2. Not yet seen at runtime. */
s32 NewGadget_Main_80136208(void) {
    Unk8 sp10;
    s32 k;
    s32 j;

    sp10 = D_801388C0;
    func_8005D00C();
    func_80028370(1);
    func_80028870(&sp10, 0, 0, 0);
    func_8002FB10(0x148);
    func_80015D78(0, 0, 0, 0);
    D_800EC060.unk24 = 0;
    D_800EC060.unk28 = 0x1000;
    D_800EC060.unk2C = 0x1000;
    func_800286EC(0);
    D_80138D28 = 0;
    switch (D_800EC410.unk812E) {
    case 2:
        D_800EC410.unk812E = 0x62;
        D_80138CE0.unk48 = 8;
        D_80138CE0.unk4C = 0x18;
        break;
    case 6:
        D_800EC410.unk812E = 0x5C;
        D_80138CE0.unk48 = 2;
        D_80138A04 = 0x30;
        D_80138CE0.unk4C = 0x19;
        break;
    case 15:
        D_800EC410.unk812E = 0x5D;
        D_80138CE0.unk48 = 3;
        D_800F51E0_gadgets[0xA1] = 7;
        D_800F51E0_gadgets[0xA2] = 3;
        D_80138A04 = 0x31;
        D_80138CE0.unk4C = 0x1A;
        break;
    case 20:
        D_800EC410.unk812E = 0x5E;
        D_80138CE0.unk48 = 4;
        D_80138A04 = 0x32;
        D_80138CE0.unk4C = 0x1B;
        break;
    case 30:
        D_800EC410.unk812E = 0x60;
        D_80138CE0.unk48 = 6;
        D_80138A04 = 0x33;
        D_80138CE0.unk4C = 0x1C;
        break;
    case 53:
        D_800EC410.unk812E = 0x61;
        D_80138CE0.unk48 = 7;
        D_801389F4.unk8 = 0x24;
        D_801389F4.unk10 = 0x34;
        D_80138CE0.unk4C = 0x1D;
        break;
    default:
        D_800EC410.unk812E = 0x5F;
        D_80138CE0.unk48 = 5;
        D_80138A04 = 0x35;
        D_80138CE0.unk4C = 0x1E;
        break;
    }
    Load_StartList_80011194(&D_801389F4);
    D_800EC410.unkC = 0;
    D_80138CE0.unk4 = 0x3FDF;
    D_80138CE0.unk6 = 0x26;
    D_80138CE0.unkC = 0x20;
    D_80138CE0.unk14 = -0x1000;
    D_801389F0 = 0;
    D_80138CE0.unk10 = 0;
    D_80138CE0.unk12 = 0;
    D_80138CE0.unk18 = 0;
    D_80138CE0.unk1A = 0;
    D_80138CE0.unk1C = 0;
    D_800EC410.buf[1].draw.isbg = 1;
    D_800EC410.buf[0].draw.isbg = 1;
    D_800EC410.buf[1].draw.r0 = 0;
    D_800EC410.buf[0].draw.r0 = 0;
    D_800EC410.buf[1].draw.g0 = 0;
    D_800EC410.buf[0].draw.g0 = 0;
    D_800EC410.buf[1].draw.b0 = 8;
    D_800EC410.buf[0].draw.b0 = 8;
    D_800EC410.unk8128 = 0x11;
    do {
        func_80013254(0);
        D_800EC410.unk0++;
        func_8005DF78();
        D_80138CE0.unk8 = (u8 *)&D_800EC410 + D_800EC410.unkC * sizeof(DrawBuf) + 0x4080;
        if (func_80136954() < 0) {
            break;
        }
        func_800286EC(0);
        func_8002E540(2);
        switch (D_801389F0) {
        case 1:
            k = D_80138CE0.unk28;
            if (k == 0) {
                func_80137CD0();
                func_80028F1C(&D_800EC410.buf[D_800EC410.unkC].disp);
                func_80028D50(&D_800EC410.buf[D_800EC410.unkC].draw);
                D_80138CE0.unk28 = 1;
                D_80138CE0.unk2C = D_800EC410.unkC;
            } else if (k == 1) {
                D_800EC410.buf[1].draw.isbg = 0;
                D_800EC410.buf[0].draw.isbg = 0;
                func_80028F1C(&D_800EC410.buf[D_80138CE0.unk2C].disp);
                func_80028D50(&D_800EC410.buf[(s16)(D_80138CE0.unk2C ^ 1)].draw);
            } else if (k == 2) {
                func_80028F1C(&D_800EC410.buf[D_80138CE0.unk2C].disp);
                func_80028D50(&D_800EC410.buf[(s16)(D_80138CE0.unk2C ^ 1)].draw);
                D_800EC410.buf[1].draw.isbg = 1;
                D_800EC410.buf[0].draw.isbg = 1;
                D_801389F0 = k;
            }
            break;
        case 3:
            j = D_80138CE0.unk28;
            if (j == 0) {
                func_80028F1C(&D_800EC410.buf[D_800EC410.unkC].disp);
                func_80028D50(&D_800EC410.buf[D_800EC410.unkC].draw);
                D_800EC410.buf[1].draw.isbg = 0;
                D_800EC410.buf[0].draw.isbg = 0;
                D_80138CE0.unk28 = 1;
                D_80138CE0.unk2C = D_800EC410.unkC;
            } else if (j == 1) {
                func_80028F1C(&D_800EC410.buf[D_80138CE0.unk2C].disp);
                func_80028D50(&D_800EC410.buf[(s16)(D_80138CE0.unk2C ^ 1)].draw);
            } else if (j == 2) {
                func_80028F1C(&D_800EC410.buf[D_80138CE0.unk2C].disp);
                func_80028D50(&D_800EC410.buf[(s16)(D_80138CE0.unk2C ^ 1)].draw);
                D_801389F0 = 4;
            }
            break;
        default:
            func_80028F1C(&D_800EC410.buf[D_800EC410.unkC].disp);
            func_80028D50(&D_800EC410.buf[D_800EC410.unkC].draw);
            break;
        }
        func_80028CE0(&D_800EC410.buf[D_800EC410.unkC].ot[0xFFF]);
        Cd_Manage_800125B8();
    } while (D_801389F0 != 4);
    func_800286EC(0);
    func_8002E540(0);
    func_8001231C();
    func_800870A8(1);
    Load_StartTable_80011104(1, D_800EC410.unk812E);
    while (!Load_Poll_800116C0()) {
        Cd_Manage_800125B8();
    }
    return 0;
}
