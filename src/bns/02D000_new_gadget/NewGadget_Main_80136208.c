#include "ctx.h"
#include "textcursor.h"
#include "roomgrid.h"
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
    s16 unk0;
    u8 pad2[6];
    s16 file1;                          // file id of load-list entry 1
    u8 padA[6];
    s16 file2;                          // file id of load-list entry 2 (the same word as D_80138A04_gadgetFile)
} Unk801389F4;

extern Unk8 D_801388C0_clearRect;
extern Game D_800EC410_game;
extern TextCursor D_80138CE0_textCursor;
extern Unk801389F4 D_801389F4_loadList;
extern s16 D_801389F0_state;
extern s16 D_80138A04_gadgetFile;
extern s32 D_80138D28;
extern Gadgets D_800F51E0_gadgets;

extern void Gfx_InitBuffers_8005D00C(void);
extern void ResetGraph(s32);
extern void ClearImage(void *, s32, s32, s32);
extern void SetGeomScreen(s32);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void DrawSync(s32);
extern void Load_StartList_80011194(void *);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern s32 NewGadget_Update_80136954(void);
extern void VSync(s32);
extern void NewGadget_AddDrawStp_80137CD0(void);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void Cd_Manage_800125B8(void);
extern void Cd_StopXA_8001231C(void);
extern void Sound_StopAndUnload_800870A8(s32);
extern void Load_StartTable_80011104(s32, u16);
extern s32 Load_Poll_800116C0(void);

// The new-gadget scene (mode 0x10; module bns.02D000). Its text: "I've
// invented a new gadget," "It's called Water Net / Monkey Radar / SlingShot /
// Dash Hoop / Propeller / RC Car," "Try it out in the training room." It sets
// mode 0x11 and, from the room it was entered with (2, 6, 15, 20, 30, 53, any
// other), loads room 0x62 / 0x5C / 0x5D / 0x5E / 0x60 / 0x61 / 0x5F. Reached
// from the level select when LevelSelect_EntryKind_80097798 returns 2. Seen in
// the running game: a level-select pick went mode 9 -> 0x10 -> 0x11 in room
// 0x5F, the training room (ledger Training_Pending_8009789C).
s32 NewGadget_Main_80136208(void) {
    Unk8 rect;
    s32 k;
    s32 j;

    rect = D_801388C0_clearRect;
    Gfx_InitBuffers_8005D00C();
    ResetGraph(1);
    ClearImage(&rect, 0, 0, 0);
    SetGeomScreen(0x148);
    Light_SetMode_80015D78(0, 0, 0, 0);
    D_800EC060_roomGrid.fogScale = 0;
    D_800EC060_roomGrid.fogStart = 0x1000;
    D_800EC060_roomGrid.unk2C = 0x1000;
    DrawSync(0);
    D_80138D28 = 0;
    switch (D_800EC410_game.room) {
    case 2:
        D_800EC410_game.room = 0x62;
        D_80138CE0_textCursor.unk48 = 8;
        D_80138CE0_textCursor.xaTrack = 0x18;
        break;
    case 6:
        D_800EC410_game.room = 0x5C;
        D_80138CE0_textCursor.unk48 = 2;
        D_80138A04_gadgetFile = 0x30;
        D_80138CE0_textCursor.xaTrack = 0x19;
        break;
    case 15:
        D_800EC410_game.room = 0x5D;
        D_80138CE0_textCursor.unk48 = 3;
        D_800F51E0_gadgets.slingAmmoFlash = 7;
        D_800F51E0_gadgets.slingAmmoGuided = 3;
        D_80138A04_gadgetFile = 0x31;
        D_80138CE0_textCursor.xaTrack = 0x1A;
        break;
    case 20:
        D_800EC410_game.room = 0x5E;
        D_80138CE0_textCursor.unk48 = 4;
        D_80138A04_gadgetFile = 0x32;
        D_80138CE0_textCursor.xaTrack = 0x1B;
        break;
    case 30:
        D_800EC410_game.room = 0x60;
        D_80138CE0_textCursor.unk48 = 6;
        D_80138A04_gadgetFile = 0x33;
        D_80138CE0_textCursor.xaTrack = 0x1C;
        break;
    case 53:
        D_800EC410_game.room = 0x61;
        D_80138CE0_textCursor.unk48 = 7;
        D_801389F4_loadList.file1 = 0x24;
        D_801389F4_loadList.file2 = 0x34;
        D_80138CE0_textCursor.xaTrack = 0x1D;
        break;
    default:
        D_800EC410_game.room = 0x5F;
        D_80138CE0_textCursor.unk48 = 5;
        D_80138A04_gadgetFile = 0x35;
        D_80138CE0_textCursor.xaTrack = 0x1E;
        break;
    }
    Load_StartList_80011194(&D_801389F4_loadList);
    D_800EC410_game.bufIdx = 0;
    D_80138CE0_textCursor.clut = 0x3FDF;
    D_80138CE0_textCursor.tpage = 0x26;
    D_80138CE0_textCursor.scale = 0x20;
    D_80138CE0_textCursor.eye.vz = -0x1000;
    D_801389F0_state = 0;
    D_80138CE0_textCursor.eye.vx = 0;
    D_80138CE0_textCursor.eye.vy = 0;
    D_80138CE0_textCursor.target.vx = 0;
    D_80138CE0_textCursor.target.vy = 0;
    D_80138CE0_textCursor.target.vz = 0;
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
        D_80138CE0_textCursor.ot = (u32 *)((u8 *)&D_800EC410_game + D_800EC410_game.bufIdx * sizeof(DrawBuffer) + 0x4080);
        if (NewGadget_Update_80136954() < 0) {
            break;
        }
        DrawSync(0);
        VSync(2);
        switch (D_801389F0_state) {
        case 1:
            k = D_80138CE0_textCursor.wipePhase;
            if (k == 0) {
                NewGadget_AddDrawStp_80137CD0();
                PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
                PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
                D_80138CE0_textCursor.wipePhase = 1;
                D_80138CE0_textCursor.wipeBuf = D_800EC410_game.bufIdx;
            } else if (k == 1) {
                D_800EC410_game.db[1].draw.isbg = 0; // DRAWENV isbg
                D_800EC410_game.db[0].draw.isbg = 0; // DRAWENV isbg
                PutDispEnv(&D_800EC410_game.db[D_80138CE0_textCursor.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_80138CE0_textCursor.wipeBuf ^ 1)].draw);
            } else if (k == 2) {
                PutDispEnv(&D_800EC410_game.db[D_80138CE0_textCursor.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_80138CE0_textCursor.wipeBuf ^ 1)].draw);
                D_800EC410_game.db[1].draw.isbg = 1; // DRAWENV isbg
                D_800EC410_game.db[0].draw.isbg = 1; // DRAWENV isbg
                D_801389F0_state = k;
            }
            break;
        case 3:
            j = D_80138CE0_textCursor.wipePhase;
            if (j == 0) {
                PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
                PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
                D_800EC410_game.db[1].draw.isbg = 0; // DRAWENV isbg
                D_800EC410_game.db[0].draw.isbg = 0; // DRAWENV isbg
                D_80138CE0_textCursor.wipePhase = 1;
                D_80138CE0_textCursor.wipeBuf = D_800EC410_game.bufIdx;
            } else if (j == 1) {
                PutDispEnv(&D_800EC410_game.db[D_80138CE0_textCursor.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_80138CE0_textCursor.wipeBuf ^ 1)].draw);
            } else if (j == 2) {
                PutDispEnv(&D_800EC410_game.db[D_80138CE0_textCursor.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_80138CE0_textCursor.wipeBuf ^ 1)].draw);
                D_801389F0_state = 4;
            }
            break;
        default:
            PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
            PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
            break;
        }
        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
        Cd_Manage_800125B8();
    } while (D_801389F0_state != 4);
    DrawSync(0);
    VSync(0);
    Cd_StopXA_8001231C();
    Sound_StopAndUnload_800870A8(1);
    Load_StartTable_80011104(1, D_800EC410_game.room);
    while (!Load_Poll_800116C0()) {
        Cd_Manage_800125B8();
    }
    return 0;
}
