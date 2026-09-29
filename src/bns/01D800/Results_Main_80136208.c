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
    u8 pad812A[2];
    u16 unk812C;
    u16 unk812E;
    u8 pad8130[0x8162 - 0x8130];
    u16 unk8162;
    u8 pad8164[0x82D4 - 0x8164];
    u8 unk82D4;
    u8 unk82D5;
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

extern Unk8 D_801394C0;
extern GfxCtx D_800EC410;
extern Unk800EC060 D_800EC060;
extern Ctl D_80139B70_textCursor;
extern s16 D_80139B74;
extern u8 D_801395D4[];
extern u8 D_801395B4[];
extern u8 D_80139594[];
extern s16 D_80139590;
extern s16 D_80139592;

extern void func_8005D00C(void);
extern void func_80028370(s32);
extern void func_80028870(void *, s32, s32, s32);
extern void func_8002FB10(s32);
extern void func_80015D78(s32, s32, s32, s32);
extern void func_8008C0FC(void);
extern void func_800286EC(s32);
extern void Load_StartList_80011194(void *);
extern void func_80138F8C(void);
extern void func_80138B60(void);
extern void func_80013254(s32);
extern void func_8005DF78(void);
extern s32 func_801368FC(void);
extern void func_8002E540(s32);
extern void func_80137CA4(void);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void Cd_Manage_800125B8(void);
extern void func_8001231C(void);
extern void func_800870A8(s32);
extern s32 Save_RaceFlags_80096590(s32);
extern s32 func_80096648(s32);

// Stage results (modes 0xC, 0x14, 0x19; module bns.01D800). Identified from
// its text ("Monkeys Captured", "Clear Time", "Best Time", "Your time ranked",
// "New Record.", "Spike wins." / "Buzz wins."). Seen in PCSX-Redux: leaving
// Raining Lake gave mode 0xC and "ALL CLEAR! Monkeys Captured" at the lab
// desk, with bns.030000 also loaded in the second slot (0x8013D000).
// Afterwards: time-attack results (0x14) go back to the level select (9),
// others to the Time Station (0xD). The first clear of level 6 or 13 goes
// instead to the Buzz Attack race briefing (0x17, rooms 0x13 / 0x24), and
// some levels start a cutscene (0x1A with scene 4 or 1).
s32 Results_Main_80136208(void) {
    Unk8 sp10;
    s32 k;
    s32 j;

    sp10 = D_801394C0;
    func_8005D00C();
    func_80028370(1);
    func_80028870(&sp10, 0, 0, 0);
    func_8002FB10(0x148);
    func_80015D78(0, 0, 0, 0);
    D_800EC060.unk24 = 0;
    D_800EC060.unk28 = 0x1000;
    D_800EC060.unk2C = 0x1000;
    func_8008C0FC();
    func_800286EC(0);
    D_80139B74 = 0x3FDF;
    switch (D_800EC410.unk812E) {
    case 0x13:
    case 0x24:
        Load_StartList_80011194(D_801395D4);
        D_80139B74 = 0x1B;
        break;
    case 0xFF:
        Load_StartList_80011194(D_801395B4);
        break;
    default:
        Load_StartList_80011194(D_80139594);
        break;
    }
    D_800EC410.unkC = 0;
    func_80138F8C();
    D_80139590 = 0;
    D_80139B70_textCursor.unk6 = 0x26;
    D_80139B70_textCursor.unkC = 0x20;
    D_80139B70_textCursor.unk14 = -0x1000;
    D_80139B70_textCursor.unk10 = 0;
    D_80139B70_textCursor.unk12 = 0;
    D_80139B70_textCursor.unk18 = 0;
    D_80139B70_textCursor.unk1A = 0;
    D_80139B70_textCursor.unk1C = 0;
    D_80139B70_textCursor.unk58 = 0;
    D_800EC410.buf[1].draw.isbg = 1;
    D_800EC410.buf[0].draw.isbg = 1;
    D_800EC410.buf[1].draw.r0 = 0;
    D_800EC410.buf[0].draw.r0 = 0;
    D_800EC410.buf[1].draw.g0 = 0;
    D_800EC410.buf[0].draw.g0 = 0;
    D_800EC410.buf[1].draw.b0 = 0;
    D_800EC410.buf[0].draw.b0 = 0;
    func_80138B60();
    do {
        func_80013254(0);
        D_800EC410.unk0++;
        func_8005DF78();
        D_80139B70_textCursor.unk8 = (u8 *)&D_800EC410 + D_800EC410.unkC * sizeof(DrawBuf) + 0x4080;
        if (func_801368FC() < 0) {
            break;
        }
        func_800286EC(0);
        func_8002E540(2);
        switch (D_80139590) {
        case 1:
            k = D_80139B70_textCursor.unk28;
            if (k == 0) {
                func_80137CA4();
                func_80028F1C(&D_800EC410.buf[D_800EC410.unkC].disp);
                func_80028D50(&D_800EC410.buf[D_800EC410.unkC].draw);
                D_80139B70_textCursor.unk28 = 1;
                D_80139B70_textCursor.unk2C = D_800EC410.unkC;
            } else if (k == 1) {
                D_800EC410.buf[1].draw.isbg = 0;
                D_800EC410.buf[0].draw.isbg = 0;
                func_80028F1C(&D_800EC410.buf[D_80139B70_textCursor.unk2C].disp);
                func_80028D50(&D_800EC410.buf[(s16)(D_80139B70_textCursor.unk2C ^ 1)].draw);
            } else if (k == 2) {
                func_80028F1C(&D_800EC410.buf[D_80139B70_textCursor.unk2C].disp);
                func_80028D50(&D_800EC410.buf[(s16)(D_80139B70_textCursor.unk2C ^ 1)].draw);
                D_800EC410.buf[1].draw.isbg = 1;
                D_800EC410.buf[0].draw.isbg = 1;
                D_80139590 = k;
            }
            break;
        case 3:
            j = D_80139B70_textCursor.unk28;
            if (j == 0) {
                func_80028F1C(&D_800EC410.buf[D_800EC410.unkC].disp);
                func_80028D50(&D_800EC410.buf[D_800EC410.unkC].draw);
                D_800EC410.buf[1].draw.isbg = 0;
                D_800EC410.buf[0].draw.isbg = 0;
                D_80139B70_textCursor.unk28 = 1;
                D_80139B70_textCursor.unk2C = D_800EC410.unkC;
            } else if (j == 1) {
                func_80028F1C(&D_800EC410.buf[D_80139B70_textCursor.unk2C].disp);
                func_80028D50(&D_800EC410.buf[(s16)(D_80139B70_textCursor.unk2C ^ 1)].draw);
            } else if (j == 2) {
                func_80028F1C(&D_800EC410.buf[D_80139B70_textCursor.unk2C].disp);
                func_80028D50(&D_800EC410.buf[(s16)(D_80139B70_textCursor.unk2C ^ 1)].draw);
                D_80139590 = 4;
            }
            break;
        default:
            func_80028F1C(&D_800EC410.buf[D_800EC410.unkC].disp);
            func_80028D50(&D_800EC410.buf[D_800EC410.unkC].draw);
            break;
        }
        func_80028CE0(&D_800EC410.buf[D_800EC410.unkC].ot[0xFFF]);
        Cd_Manage_800125B8();
    } while (D_80139590 != 4);
    func_800286EC(0);
    func_8002E540(0);
    func_8001231C();
    func_800870A8(1);
    if (D_80139592 != 0) {
        D_800EC410.unk812E = 0xFF;
    } else if (D_800EC410.unk8128 == 0x14) {
        D_800EC410.unk8128 = 9;
    } else {
        D_800EC410.unk8128 = 0xD;
        if (D_800EC410.unk812E == 0xFF) {
            return 0;
        }
        switch (D_800EC410.unk812C) {
        case 6:
            if (Save_RaceFlags_80096590(0x13) & 1) {
                return 0;
            }
            D_800EC410.unk812E = 0x13;
            D_800EC410.unk8128 = 0x17;
            D_800EC410.unk82D4 = 2;
            D_800EC410.unk82D5 = 0;
            break;
        case 13:
            if (Save_RaceFlags_80096590(0x24) & 1) {
                return 0;
            }
            D_800EC410.unk812E = 0x24;
            D_800EC410.unk8128 = 0x17;
            D_800EC410.unk82D4 = 5;
            D_800EC410.unk82D5 = 0;
            break;
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
            if (func_80096648(4)) {
                return 0;
            }
            D_800EC410.unk8128 = 0x1A;
            D_800EC410.unk8162 = 4;
            break;
        case 17:
            if (func_80096648(1)) {
                return 0;
            }
            D_800EC410.unk8128 = 0x1A;
            D_800EC410.unk8162 = 1;
            break;
        }
    }
    return 0;
}
