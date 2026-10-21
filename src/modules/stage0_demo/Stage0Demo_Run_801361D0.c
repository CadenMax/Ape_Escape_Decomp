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
extern s32 Stage0Demo_Update_80136350(s32);
extern void DrawSync(s32);
extern void VSync(s32);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void ClearImage(void *, s32, s32, s32);

// Clears the screen, then each frame runs Stage0Demo_Update(arg0) until it returns < 0.
s32 Stage0Demo_Run_801361D0(s32 arg0) {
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

    while (1) {
        Pad_Update_80013254(0);
        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();

        if (Stage0Demo_Update_80136350(arg0) < 0) {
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

    return 0;
}
