#include "ctx.h"
#include "game.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

extern Game D_800EC410_game;
extern Unk8 D_801363E0_clearRect;

extern void Gfx_InitBuffers_8005D00C(void);
extern void ResetGraph(s32);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void DebugText_Reset_8008C470(void);
extern void Load_StartTable_80011104(s32, s32);
extern void DebugText_Log_8008D144(char *, s32);
// called with an argument here; every other caller passes none
extern s32 Load_Poll_800116C0();
extern void DrawSync(s32);
extern void VSync(s32);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void ClearImage(void *, s32, s32, s32);

// Unused (no caller). Starts loading room 0's file list (Load_StartTable(1, 0)) and presents frames until
// Load_Poll < 0, then clears game.room. Probably the unfinished loader behind the "STAGE0 Demo" screen.
s32 Stage0Demo_LoadRoom0_80136038(void) {
    Unk8 rect;
    s32 idx;

    rect = D_801363E0_clearRect;
    Gfx_InitBuffers_8005D00C();
    ResetGraph(1);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    D_800EC410_game.bufIdx = 0;
    Load_StartTable_80011104(1, 0);
    DebugText_Log_8008D144(0, -1);
    while (1) {
        Pad_Update_80013254(0);
        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();
        if (Load_Poll_800116C0(0) < 0) {
            break;
        }
        DrawSync(0);
        VSync(0);
        idx = D_800EC410_game.bufIdx;
        D_800EC410_game.frame = D_800EC410_game.frame + 1;
        PutDispEnv(&D_800EC410_game.db[idx].disp);
        PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx]);
        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
    }
    D_800EC410_game.room = 0;
    return 0;
}
