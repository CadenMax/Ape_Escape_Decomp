#include "ctx.h"
#include "scriptctl.h"
#include "roomgrid.h"
#include "game.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

typedef struct {
    s16 unk0;
    u8 pad2[6];
    s16 unk8;
    u8 padA[6];
    s16 unk10;
} Unk801389F4;

extern Unk8 D_801394C0_clearRect;
extern Game D_800EC410_game;
extern ScriptCtl D_80139B70_scriptCtl;
extern s16 D_80139B74_scriptCtlClut;
extern u8 D_801395D4_loadListRace[];
extern u8 D_801395B4_loadListAllCleared[];
extern u8 D_80139594_loadList[];
extern s16 D_80139590_state;
extern s16 D_80139592_allCleared;

extern void Gfx_InitBuffers_8005D00C(void);
extern void ResetGraph(s32);
extern void ClearImage(void *, s32, s32, s32);
extern void SetGeomScreen(s32);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void Mem_Init_8008C0FC(void);
extern void DrawSync(s32);
extern void Load_StartList_80011194(void *);
extern void Results_SelectVoiceAndRank_80138F8C(void);
extern void Results_InitSwirlMesh_80138B60(void);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern s32 Results_Update_801368FC(void);
extern void VSync(s32);
extern void Results_AddDrawStp_80137CA4(void);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void Cd_Manage_800125B8(void);
extern void Cd_StopXA_8001231C(void);
extern void Sound_StopAndUnload_800870A8(s32);
extern s32 Save_RaceFlags_80096590(s32);
extern s32 Save_CutsceneSeen_80096648(s32);

// Stage results (modes 0xC, 0x14, 0x19; module bns.01D800). Identified from
// its text ("Monkeys Captured", "Clear Time", "Best Time", "Your time ranked",
// "New Record.", "Spike wins." / "Buzz wins."). Seen in PCSX-Redux: leaving
// Raining Lake gave mode 0xC and "ALL CLEAR!" (docs/game-modes.md), with
// bns.030000 also loaded in the second slot (0x8013D000).
// Afterwards: when allCleared is set it sets room 0xFF and keeps the mode,
// so the results run again with the all-cleared load list; otherwise
// time-attack results (0x14) go to the level select (9) and the rest to the
// Time Station (0xD). After level 6 or 13, while bit 0 of race room 0x13 /
// 0x24's Save_RaceFlags is clear, it goes instead to the Buzz Attack race
// briefing (0x17); after levels 24-29 / 17 it starts cutscene 4 / 1 (mode
// 0x1A) unless Save_CutsceneSeen says that scene was seen.
s32 Results_Main_80136208(void) {
    Unk8 rect;
    s32 k;
    s32 j;

    rect = D_801394C0_clearRect;
    Gfx_InitBuffers_8005D00C();
    ResetGraph(1);
    ClearImage(&rect, 0, 0, 0);
    SetGeomScreen(0x148);
    Light_SetMode_80015D78(0, 0, 0, 0);
    D_800EC060_roomGrid.fogScale = 0;
    D_800EC060_roomGrid.fogStart = 0x1000;
    D_800EC060_roomGrid.modelFarZ = 0x1000;
    Mem_Init_8008C0FC();
    DrawSync(0);
    D_80139B74_scriptCtlClut = 0x3FDF;

    switch (D_800EC410_game.room) {
    case 0x13:
    case 0x24:
        Load_StartList_80011194(D_801395D4_loadListRace);
        D_80139B74_scriptCtlClut = 0x1B;
        break;
    case 0xFF:
        Load_StartList_80011194(D_801395B4_loadListAllCleared);
        break;
    default:
        Load_StartList_80011194(D_80139594_loadList);
        break;
    }

    D_800EC410_game.bufIdx = 0;
    Results_SelectVoiceAndRank_80138F8C();
    D_80139590_state = 0;
    D_80139B70_scriptCtl.tpage = 0x26;
    D_80139B70_scriptCtl.scale = 0x20;
    D_80139B70_scriptCtl.eye.vz = -0x1000;
    D_80139B70_scriptCtl.eye.vx = 0;
    D_80139B70_scriptCtl.eye.vy = 0;
    D_80139B70_scriptCtl.target.vx = 0;
    D_80139B70_scriptCtl.target.vy = 0;
    D_80139B70_scriptCtl.target.vz = 0;
    D_80139B70_scriptCtl.counterFlags = 0;
    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    D_800EC410_game.db[1].draw.r0 = 0;
    D_800EC410_game.db[0].draw.r0 = 0;
    D_800EC410_game.db[1].draw.g0 = 0;
    D_800EC410_game.db[0].draw.g0 = 0;
    D_800EC410_game.db[1].draw.b0 = 0;
    D_800EC410_game.db[0].draw.b0 = 0;
    Results_InitSwirlMesh_80138B60();

    do {
        Pad_Update_80013254(0);
        D_800EC410_game.frame++;
        Gfx_SwapBuffers_8005DF78();
        D_80139B70_scriptCtl.ot = (u32 *)((u8 *)&D_800EC410_game + D_800EC410_game.bufIdx * sizeof(DrawBuffer) + 0x4080);

        if (Results_Update_801368FC() < 0) {
            break;
        }

        DrawSync(0);
        VSync(2);

        switch (D_80139590_state) {
        case 1:
            k = D_80139B70_scriptCtl.wipePhase;
            if (k == 0) {
                Results_AddDrawStp_80137CA4();
                PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
                PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
                D_80139B70_scriptCtl.wipePhase = 1;
                D_80139B70_scriptCtl.wipeBuf = D_800EC410_game.bufIdx;
            } else if (k == 1) {
                D_800EC410_game.db[1].draw.isbg = 0;
                D_800EC410_game.db[0].draw.isbg = 0;
                PutDispEnv(&D_800EC410_game.db[D_80139B70_scriptCtl.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_80139B70_scriptCtl.wipeBuf ^ 1)].draw);
            } else if (k == 2) {
                PutDispEnv(&D_800EC410_game.db[D_80139B70_scriptCtl.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_80139B70_scriptCtl.wipeBuf ^ 1)].draw);
                D_800EC410_game.db[1].draw.isbg = 1;
                D_800EC410_game.db[0].draw.isbg = 1;
                D_80139590_state = k;
            }
            break;
        case 3:
            j = D_80139B70_scriptCtl.wipePhase;
            if (j == 0) {
                PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
                PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
                D_800EC410_game.db[1].draw.isbg = 0;
                D_800EC410_game.db[0].draw.isbg = 0;
                D_80139B70_scriptCtl.wipePhase = 1;
                D_80139B70_scriptCtl.wipeBuf = D_800EC410_game.bufIdx;
            } else if (j == 1) {
                PutDispEnv(&D_800EC410_game.db[D_80139B70_scriptCtl.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_80139B70_scriptCtl.wipeBuf ^ 1)].draw);
            } else if (j == 2) {
                PutDispEnv(&D_800EC410_game.db[D_80139B70_scriptCtl.wipeBuf].disp);
                PutDrawEnv(&D_800EC410_game.db[(s16)(D_80139B70_scriptCtl.wipeBuf ^ 1)].draw);
                D_80139590_state = 4;
            }
            break;
        default:
            PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
            PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
            break;
        }

        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
        Cd_Manage_800125B8();
    } while (D_80139590_state != 4);

    DrawSync(0);
    VSync(0);
    Cd_StopXA_8001231C();
    Sound_StopAndUnload_800870A8(1);

    if (D_80139592_allCleared != 0) {
        D_800EC410_game.room = 0xFF;
    } else if (D_800EC410_game.gameMode == 0x14) {
        D_800EC410_game.gameMode = 9;
    } else {
        D_800EC410_game.gameMode = 0xD;

        if (D_800EC410_game.room == 0xFF) {
            return 0;
        }

        switch (D_800EC410_game.stage) {
        case 6:
            if (Save_RaceFlags_80096590(0x13) & 1) {
                return 0;
            }

            D_800EC410_game.room = 0x13;
            D_800EC410_game.gameMode = 0x17;
            D_800EC410_game.selEra = 2;
            D_800EC410_game.selStage = 0;
            break;
        case 13:
            if (Save_RaceFlags_80096590(0x24) & 1) {
                return 0;
            }

            D_800EC410_game.room = 0x24;
            D_800EC410_game.gameMode = 0x17;
            D_800EC410_game.selEra = 5;
            D_800EC410_game.selStage = 0;
            break;
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
            if (Save_CutsceneSeen_80096648(4)) {
                return 0;
            }

            D_800EC410_game.gameMode = 0x1A;
            D_800EC410_game.cutscene = 4;
            break;
        case 17:
            if (Save_CutsceneSeen_80096648(1)) {
                return 0;
            }

            D_800EC410_game.gameMode = 0x1A;
            D_800EC410_game.cutscene = 1;
            break;
        }
    }

    return 0;
}
