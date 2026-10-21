#include "ctx.h"
#include "game.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    u8 pad[0xC];
    s32 sceneRow;                       // row 3 text: the selected cutscene scene name
    s32 demoRow;                        // row 4 text: the selected attract demo name
} Unk800B36E0;

extern Game D_800EC410_game;
extern Rect D_800A6544_minigameMenuClearRect;
extern Unk800B36E0 D_800B36E0_debugMinigameRows;
extern s32 D_800B3694_debugSceneNames[];
extern s32 D_800B36C0_debugDemoNames[];
extern s32 D_800B36D8_debugSceneIdx;
extern s32 D_800B36DC_debugDemoIdx;
extern s32 D_800B3690_debugMinigameCursor;

extern void Gfx_InitBuffers_8005D00C(void);
extern void ResetGraph(s32);
extern void ClearImage(Rect *, s32, s32, s32);
extern void DrawSync(s32);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void DebugText_Reset_8008C470(void);
extern s32 DebugMinigameMenu_Update_8008D5EC(void);
extern void VSync(s32);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void Minigame_Run_80011A2C(s32);
extern void Cd_ReadFile_800112E4(s32, s32);
extern void Cd_Sync_8001256C(s32);
extern void func_80136074(s32);
extern void GalaxyMonkey_Main_80137694(void);
extern void Game_ResetActors_80010B50(u16, u16);
extern void Load_StartTable_80011104(s32, u16);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);

// Game mode 6, a debug "MINI GAME" menu (only reachable from the title's dead
// debug exit -4). Rows SKI / BOXING run Minigame_Run; Start confirms, Select leaves (999).
// Result 2 (row "?????") runs GalaxyMonkey_Main from file 0x1AB, result 3 passes
// D_800B36D8_debugSceneIdx to func_80136074 of file 0x180 (the cutscene module) and result 4
// starts attract demo D_800B36DC_debugDemoIdx (room 0x63 + idx, mode 0x24), but those are
// unreachable: the cursor wraps at 2 and only rows below 2 are returned.
s32 DebugMinigameMenu_Main_8008D2D0(void) {
    Rect rect;
    u8 unused[8];
    s32 r;
    s32 v;

    rect = D_800A6544_minigameMenuClearRect;
    Gfx_InitBuffers_8005D00C();
    ResetGraph(1);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    D_800EC410_game.bufIdx = 0;
    D_800B36E0_debugMinigameRows.sceneRow = D_800B3694_debugSceneNames[D_800B36D8_debugSceneIdx];
    D_800B36E0_debugMinigameRows.demoRow = D_800B36C0_debugDemoNames[D_800B36DC_debugDemoIdx];
    D_800B3690_debugMinigameCursor = 0;

    for (;;) {
        Pad_Update_80013254(0);
        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();
        r = DebugMinigameMenu_Update_8008D5EC();
        if (r >= 0) {
            break;
        }

        DrawSync(0);
        VSync(0);
        D_800EC410_game.frame++;
        PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
        PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx]);
        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
    }

    if (r != 999) {
      if (r < 2) {
        Minigame_Run_80011A2C(r);
      } else {
        switch (r) {
        case 3:
            Cd_ReadFile_800112E4(0x180, 0x80136000);
            Cd_Sync_8001256C(0);
            func_80136074(D_800B36D8_debugSceneIdx);
            D_800EC410_game.gameMode = r;
            break;
        case 2:
            Cd_ReadFile_800112E4(0x1AB, 0x80136000);
            Cd_Sync_8001256C(0);
            GalaxyMonkey_Main_80137694();
            D_800EC410_game.gameMode = 3;
            break;
        case 4:
            // v assigned inside the room store and room re-read into a: keeps the demo index's
            // address in this case instead of hoisted above the switch; needed for the byte match
            D_800EC410_game.room = (v = *(u16 *)&D_800B36DC_debugDemoIdx) + 0x63;
            { s32 a = D_800EC410_game.room;
            // do/while(0): keeps the gameMode store after the room store (sched1 barrier); needed for the byte match
            do { D_800EC410_game.gameMode = 0x24; } while (0);
            D_800EC410_game.demoIdx = v;
            Game_ResetActors_80010B50(a, v); }
            Load_StartTable_80011104(1, D_800EC410_game.room);

            for (;;) {
                r = Load_Poll_800116C0();
                if (r != 0) {
                    break;
                }

                Cd_Manage_800125B8();
                VSync(2);
            }
            break;
        }
      }
    } else {
        D_800EC410_game.gameMode = 3;
    }

    return 0;
}
