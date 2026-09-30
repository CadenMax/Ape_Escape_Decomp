#include "ctx.h"
#include "game.h"
#include "gadget.h"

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

extern Unk8 D_801388C0_clearRect;
extern Game D_800EC410_game;
extern Unk800EC060 D_800EC060_roomGrid;
extern Ctl D_80138CE0_textCursor;
extern Unk801389F4 D_801389F4_loadList;
extern s16 D_801389F0_state;
extern s16 D_80138A04_gadgetFile;
extern s32 D_80138D28;
extern Gadgets D_800F51E0_gadgets;

extern void Gfx_InitBuffers_8005D00C(void);
extern void func_80028370(s32);
extern void func_80028870(void *, s32, s32, s32);
extern void func_8002FB10(s32);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void func_800286EC(s32);
extern void Load_StartList_80011194(void *);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern s32 NewGadget_Update_80136954(void);
extern void func_8002E540(s32);
extern void NewGadget_AddDrawStp_80137CD0(void);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void Cd_Manage_800125B8(void);
extern void Cd_StopXA_8001231C(void);
extern void Sound_StopAndUnload_800870A8(s32);
extern void Load_StartTable_80011104(s32, u16);
extern s32 Load_Poll_800116C0(void);

// The Professor hands over a new gadget (mode 0x10; module bns.02D000). Its
// text: "I've invented a new gadget," "It's called Water Net / Monkey Radar /
// SlingShot / Dash Hoop / Propeller / RC Car," "Try it out in the training
// room." Then goes to mode 0x11 (training room, presumably). Reached from
// the level select when LevelSelect_EntryKind_80097798 returns 2. Not yet seen at runtime.
s32 NewGadget_Main_80136208(void) {
    Unk8 rect;
    s32 k;
    s32 j;

    rect = D_801388C0_clearRect;
    Gfx_InitBuffers_8005D00C();
    func_80028370(1);
    func_80028870(&rect, 0, 0, 0);
    func_8002FB10(0x148);
    Light_SetMode_80015D78(0, 0, 0, 0);
    D_800EC060_roomGrid.unk24 = 0;
    D_800EC060_roomGrid.unk28 = 0x1000;
    D_800EC060_roomGrid.unk2C = 0x1000;
    func_800286EC(0);
    D_80138D28 = 0;
    switch (D_800EC410_game.room) {
    case 2:
        D_800EC410_game.room = 0x62;
        D_80138CE0_textCursor.unk48 = 8;
        D_80138CE0_textCursor.unk4C = 0x18;
        break;
    case 6:
        D_800EC410_game.room = 0x5C;
        D_80138CE0_textCursor.unk48 = 2;
        D_80138A04_gadgetFile = 0x30;
        D_80138CE0_textCursor.unk4C = 0x19;
        break;
    case 15:
        D_800EC410_game.room = 0x5D;
        D_80138CE0_textCursor.unk48 = 3;
        D_800F51E0_gadgets.slingAmmoA = 7;
        D_800F51E0_gadgets.slingAmmoB = 3;
        D_80138A04_gadgetFile = 0x31;
        D_80138CE0_textCursor.unk4C = 0x1A;
        break;
    case 20:
        D_800EC410_game.room = 0x5E;
        D_80138CE0_textCursor.unk48 = 4;
        D_80138A04_gadgetFile = 0x32;
        D_80138CE0_textCursor.unk4C = 0x1B;
        break;
    case 30:
        D_800EC410_game.room = 0x60;
        D_80138CE0_textCursor.unk48 = 6;
        D_80138A04_gadgetFile = 0x33;
        D_80138CE0_textCursor.unk4C = 0x1C;
        break;
    case 53:
        D_800EC410_game.room = 0x61;
        D_80138CE0_textCursor.unk48 = 7;
        D_801389F4_loadList.unk8 = 0x24;
        D_801389F4_loadList.unk10 = 0x34;
        D_80138CE0_textCursor.unk4C = 0x1D;
        break;
    default:
        D_800EC410_game.room = 0x5F;
        D_80138CE0_textCursor.unk48 = 5;
        D_80138A04_gadgetFile = 0x35;
        D_80138CE0_textCursor.unk4C = 0x1E;
        break;
    }
    Load_StartList_80011194(&D_801389F4_loadList);
    D_800EC410_game.bufIdx = 0;
    D_80138CE0_textCursor.unk4 = 0x3FDF;
    D_80138CE0_textCursor.unk6 = 0x26;
    D_80138CE0_textCursor.unkC = 0x20;
    D_80138CE0_textCursor.unk14 = -0x1000;
    D_801389F0_state = 0;
    D_80138CE0_textCursor.unk10 = 0;
    D_80138CE0_textCursor.unk12 = 0;
    D_80138CE0_textCursor.unk18 = 0;
    D_80138CE0_textCursor.unk1A = 0;
    D_80138CE0_textCursor.unk1C = 0;
    D_800EC410_game.db[1].draw.isbg = 1; // DRAWENV isbg
    D_800EC410_game.db[0].draw.isbg = 1; // DRAWENV isbg
    D_800EC410_game.db[1].draw.r0 = 0; // DRAWENV r0
    D_800EC410_game.db[0].draw.r0 = 0; // DRAWENV r0
    D_800EC410_game.db[1].draw.g0 = 0; // DRAWENV g0
    D_800EC410_game.db[0].draw.g0 = 0; // DRAWENV g0
    D_800EC410_game.db[1].draw.b0 = 8; // DRAWENV b0
    D_800EC410_game.db[0].draw.b0 = 8; // DRAWENV b0
    D_800EC410_game.gameMode = 0x11;
    do {
        Pad_Update_80013254(0);
        D_800EC410_game.frame++;
        Gfx_SwapBuffers_8005DF78();
        D_80138CE0_textCursor.unk8 = (u8 *)&D_800EC410_game + D_800EC410_game.bufIdx * sizeof(DrawBuffer) + 0x4080;
        if (NewGadget_Update_80136954() < 0) {
            break;
        }
        func_800286EC(0);
        func_8002E540(2);
        switch (D_801389F0_state) {
        case 1:
            k = D_80138CE0_textCursor.unk28;
            if (k == 0) {
                NewGadget_AddDrawStp_80137CD0();
                func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
                func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
                D_80138CE0_textCursor.unk28 = 1;
                D_80138CE0_textCursor.unk2C = D_800EC410_game.bufIdx;
            } else if (k == 1) {
                D_800EC410_game.db[1].draw.isbg = 0; // DRAWENV isbg
                D_800EC410_game.db[0].draw.isbg = 0; // DRAWENV isbg
                func_80028F1C(&D_800EC410_game.db[D_80138CE0_textCursor.unk2C].disp);
                func_80028D50(&D_800EC410_game.db[(s16)(D_80138CE0_textCursor.unk2C ^ 1)].draw);
            } else if (k == 2) {
                func_80028F1C(&D_800EC410_game.db[D_80138CE0_textCursor.unk2C].disp);
                func_80028D50(&D_800EC410_game.db[(s16)(D_80138CE0_textCursor.unk2C ^ 1)].draw);
                D_800EC410_game.db[1].draw.isbg = 1; // DRAWENV isbg
                D_800EC410_game.db[0].draw.isbg = 1; // DRAWENV isbg
                D_801389F0_state = k;
            }
            break;
        case 3:
            j = D_80138CE0_textCursor.unk28;
            if (j == 0) {
                func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
                func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
                D_800EC410_game.db[1].draw.isbg = 0; // DRAWENV isbg
                D_800EC410_game.db[0].draw.isbg = 0; // DRAWENV isbg
                D_80138CE0_textCursor.unk28 = 1;
                D_80138CE0_textCursor.unk2C = D_800EC410_game.bufIdx;
            } else if (j == 1) {
                func_80028F1C(&D_800EC410_game.db[D_80138CE0_textCursor.unk2C].disp);
                func_80028D50(&D_800EC410_game.db[(s16)(D_80138CE0_textCursor.unk2C ^ 1)].draw);
            } else if (j == 2) {
                func_80028F1C(&D_800EC410_game.db[D_80138CE0_textCursor.unk2C].disp);
                func_80028D50(&D_800EC410_game.db[(s16)(D_80138CE0_textCursor.unk2C ^ 1)].draw);
                D_801389F0_state = 4;
            }
            break;
        default:
            func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
            func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
            break;
        }
        func_80028CE0(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
        Cd_Manage_800125B8();
    } while (D_801389F0_state != 4);
    func_800286EC(0);
    func_8002E540(0);
    Cd_StopXA_8001231C();
    Sound_StopAndUnload_800870A8(1);
    Load_StartTable_80011104(1, D_800EC410_game.room);
    while (!Load_Poll_800116C0()) {
        Cd_Manage_800125B8();
    }
    return 0;
}
