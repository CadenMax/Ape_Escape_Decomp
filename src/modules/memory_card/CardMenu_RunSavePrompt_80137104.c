#include "ctx.h"
#include "game.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

extern Game D_800EC410_game;
extern Unk8 D_8013A9EC_clearRect;
extern s16 D_8013AF7E_state;
extern s16 D_8013AF8E_fadeState;
extern s16 D_8013AF90_fadeLevel;

extern void Gfx_InitBuffers_8005D00C(void);
extern void ResetGraph(s32);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern s32 CardMenu_UpdateFade_8013A64C(void);
extern void func_8014019C(void);
extern s32 CardMenu_YesNoInput_80139F20(void);
extern void CardMenu_DrawMainWindow_80139A54(s32);
extern void CardMenu_DrawBackground_80139A80(void);
extern void DrawSync(s32);
extern void VSync(s32);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void ClearImage(void *, s32, s32, s32);

s32 CardMenu_RunSavePrompt_80137104(void) {
    Unk8 rect;
    s16 nextMode;
    s32 temp;
    s32 idx;
    s32 i;
    DrawBuffer *p;

    rect = D_8013A9EC_clearRect;
    Gfx_InitBuffers_8005D00C();
    ResetGraph(1);

    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    i = 0;
    p = &D_800EC410_game.db[i];
    p->draw.r0 = 0;
    p->draw.g0 = 0;
    p->draw.b0 = 0;
    i = 1;
    p = &D_800EC410_game.db[i];
    p->draw.r0 = 0;
    p->draw.g0 = 0;
    p->draw.b0 = 0;

    D_8013AF8E_fadeState = 0;
    D_8013AF90_fadeLevel = 0x1E;
    D_800EC410_game.bufIdx = 0;
    D_8013AF7E_state = 0x23;

    while (1) {
        Pad_Update_80013254(2);
        Gfx_SwapBuffers_8005DF78();

        if (CardMenu_UpdateFade_8013A64C() < 0) {
            break;
        }

        func_8014019C();
        temp = CardMenu_YesNoInput_80139F20();
        CardMenu_DrawMainWindow_80139A54(4);
        CardMenu_DrawBackground_80139A80();

        if (temp != 0) {
            if (temp == 2) {
                nextMode = 0;
            } else {
                nextMode = 0xE;
            }

            D_8013AF8E_fadeState = 2;
        }

        DrawSync(0);
        VSync(2);
        idx = D_800EC410_game.bufIdx;
        D_800EC410_game.frame = D_800EC410_game.frame + 1;
        PutDispEnv(&D_800EC410_game.db[idx].disp);
        PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx]);
        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
    }

    D_800EC410_game.gameMode = nextMode;
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    return 0;
}
