#include "ctx.h"
#include "roomgrid.h"
#include "tag24.h"
#include "game.h"

typedef struct {
    s16 x, y, w, h;
} Rect16;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 tpage;
    u8 r, g, b, code;
    u32 xy;
    u16 uv;
    u16 clut;
    u32 wh;
} SprtT;

extern Game D_800EC410_game;
extern u8 D_80137848_titleLoadList[];
extern s32 D_80137830_subState;
extern s16 D_80137838_fadeState;
extern s16 D_8013783A_fadeLevel;
extern s16 D_8013783C_idleTimer;
extern s32 D_800A8B38_demoPlaying;

extern void Gfx_InitBuffers_8005D00C(void);
extern void Game_ResetNewGame_8005CE24(void);
extern void SetGeomScreen(s32);
extern void ClearImage(void *, s32, s32, s32);
extern void DrawSync(s32);
extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void VSync(s32);
extern void Title_LoadModels_80136AC0(s32);
extern void Effects_Init_80069560(void);
extern void Room_ApplyFog_80032418(void);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void DebugText_Reset_8008C470(void);
extern s32 Title_Fade_801374FC(void);
extern s32 Title_Update_80136C5C(void);
extern void Sound_FadeOutBGM_800876E4(void);
extern void Title_DrawScene_8013674C(void);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void Sound_StopAndUnload_800870A8(s32);
extern void Game_ResetActors_80010B50(u16);
extern void Load_StartTable_80011104(s32, u16);

// Title screen (game mode 3, module bns.009800): LOAD GAME / NEW GAME.
// Exits, checked in PCSX-Redux 2026-09-29 where marked (*):
//   -6  LOAD GAME   -> mode 0xE  (memory card screen, bns.00E000) (*)
//   -3  NEW GAME    -> mode 0x1A (opening cutscene, bns.000000), fades to white (*)
//   -9  idle for 0x709 loop passes (each is 2 VSyncs) -> mode 0x24 with the next
//       of 5 rooms 0x63..0x67 (the attract demo: a level plays itself under a
//       'DEMO' label, seen in PCSX-Redux, in-game tests round 14)
//   -4/-5/-8/-10 -> modes 6 / 5 (Sound Test) / 0x1B / 0x22, reachable only from
//       sub-states nothing in this module sets (debug leftovers).
//   -1/-2 -> modes 0xD / 0xB are never returned: Title_Update returns -1 only
//       when Title_Menu is negative (it always returns 0) and never returns -2.
s32 Title_Main_80136000(void) {
    Rect16 r;
    s32 ret;
    s32 idx;
    s32 v;
    s32 k;
    SprtT *p;
    u32 *ot;

    r.w = 0x180;
    r.x = 0;
    r.y = 0;
    r.h = 0x200;
    Gfx_InitBuffers_8005D00C();
    Game_ResetNewGame_8005CE24();
    SetGeomScreen(0x148);
    ClearImage(&r, 0xFF, 0xFF, 0xFF);
    DrawSync(0);
    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    D_800EC410_game.bufIdx = 0;
    Load_StartList_80011194(D_80137848_titleLoadList);

    while (Load_Poll_800116C0() >= 0) {
        Cd_Manage_800125B8();
        VSync(2);
    }

    Title_LoadModels_80136AC0(0x80154000);
    Effects_Init_80069560();
    D_800EC060_roomGrid.fogScale = 0xF000;
    D_800EC060_roomGrid.fogStart = 0x600;
    D_800EC060_roomGrid.modelFarZ = 0x4000;
    *(s32 *)&D_800EC060_roomGrid.fogColour = 0;
    Room_ApplyFog_80032418();
    Light_SetMode_80015D78(0, 0, 0, 0);
    D_80137830_subState = 0;
    D_8013783A_fadeLevel = 0x1E;
    D_8013783C_idleTimer = 0;
    D_80137838_fadeState = 0;
    D_800A8B38_demoPlaying = 0;

    while (1) {
        Pad_Update_80013254(2);
        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();

        if (Title_Fade_801374FC() < 0) {
            break;
        }

        v = Title_Update_80136C5C();
        if (v < 0 && D_80137838_fadeState == 1) {
            ret = v;
            if (ret == -3) {
                D_80137838_fadeState = 3;
            } else {
                D_80137838_fadeState = 2;
            }
        }

        D_8013783C_idleTimer++;
        if (D_80137838_fadeState == 1 && D_8013783C_idleTimer >= 0x709) {
            ret = -9;
            D_80137838_fadeState = 2;
            Sound_FadeOutBGM_800876E4();
        }

        p = D_800EC410_game.prim;
        ot = D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        p->len = 5;
        p->tpage = 0xE1000229;
        p->code = 0x65;
        p->xy = 0xD40040;
        p->wh = 0x100100;
        p->uv = 0x8000;
        p->clut = 0x3CB7;
        addPrim24m(ot, p);
        p++;
        p->len = 5;
        p->tpage = 0xE10002A9;
        p->code = 0x65;
        p->xy = 0x180040;
        p->wh = 0x800100;
        p->uv = 0;
        p->clut = 0x3F98;
        addPrim24m(ot, p);
        p++;
        D_800EC410_game.prim = p;
        Title_DrawScene_8013674C();
        DrawSync(0);
        VSync(2);
        idx = D_800EC410_game.bufIdx;
        D_800EC410_game.frame = D_800EC410_game.frame + 1;
        PutDispEnv(&D_800EC410_game.db[idx].disp);
        PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
    }

    DrawSync(0);
    VSync(0);
    Sound_StopAndUnload_800870A8(1);

    if (ret == -3) {
        ClearImage(&r, 0xFF, 0xFF, 0xFF);
    } else {
        ClearImage(&r, 0, 0, 0);
    }

    DrawSync(0);

    switch (ret) {
    case -1:
        D_800EC410_game.gameMode = 0xD;
        break;
    case -2:
        D_800EC410_game.gameMode = 0xB;
        break;
    case -3:
        D_800EC410_game.gameMode = 0x1A;
        D_800EC410_game.cutscene = 0;
        break;
    case -4:
        D_800EC410_game.gameMode = 6;
        break;
    case -5:
        D_800EC410_game.gameMode = 5;
        break;
    case -6:
        D_800EC410_game.gameMode = 0xE;
        break;
    case -8:
        D_800EC410_game.gameMode = 0x1B;
        break;
    case -9:
        k = D_800EC410_game.demoIdx + 1;
        k %= 5;
        D_800EC410_game.room = k + 0x63;
        D_800EC410_game.gameMode = 0x24;
        D_800EC410_game.demoIdx = k;
        Game_ResetActors_80010B50(D_800EC410_game.room);
        Load_StartTable_80011104(1, D_800EC410_game.room);

        while (Load_Poll_800116C0() == 0) {
            Cd_Manage_800125B8();
            VSync(2);
        }
        break;
    case -10:
        D_800EC410_game.gameMode = 0x22;
        break;
    }

    return 0;
}
