#include "ctx.h"
#include "game.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect16;

extern Game D_800EC410_game;

extern void ClearImage2(Rect16 *, s32, s32, s32);
extern void DrawSync(s32);
extern void VSync(s32);
extern void Cd_ReadFile_800112E4(s32, void *);
extern void Cd_Sync_8001256C(s32);
extern void Tim_LoadList_80068D70(void *);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void Cd_Manage_800125B8(void);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);

// Shows image file 0x22 (a TIM list) for 0xF0 frames. Boot_Main calls it unless pad 0
// reads OK as analog (type 7). In game it says the Analog Controller (DUAL SHOCK) is not
// plugged into Controller Port 1 and that the game can only be played with it.
s32 Boot_ShowPadNotice_801366FC(void) {
    Rect16 rect;
    s32 i;
    Game *ctx;
    u32 dispBase;
    u32 drawBase;
    u32 otBase;

    rect.x = 0;
    rect.y = 0;
    rect.w = 0x280;
    rect.h = 0x100;
    ClearImage2(&rect, 0, 0, 0);
    DrawSync(0);

    rect.x = 0;
    rect.y = 0x100;
    rect.w = 0x280;
    rect.h = 0x100;
    ClearImage2(&rect, 0, 0, 0);
    DrawSync(0);

    VSync(0);
    Cd_ReadFile_800112E4(0x22, (void *)0x80154000);
    Cd_Sync_8001256C(0);
    Tim_LoadList_80068D70((void *)0x80154000);
    DrawSync(0);
    VSync(2);

    i = 0;
    ctx = &D_800EC410_game;
    dispBase = (u32)&ctx->db[0].disp;
    drawBase = (u32)&ctx->db[0].draw;
    otBase = (u32)ctx->db[0].ot;

    while (1) {
        Pad_Update_80013254(0);
        Gfx_SwapBuffers_8005DF78();

        if (i >= 0) {
            i++;
            if (i >= 0xF1) {
                return 0;
            }
        }

        Cd_Manage_800125B8();
        DrawSync(0);
        VSync(0);
        PutDispEnv((void *)(ctx->bufIdx * 0x4078 + dispBase));
        PutDrawEnv((void *)(ctx->bufIdx * 0x4078 + drawBase));
        DrawOTag((void *)(ctx->bufIdx * 0x4078 + otBase + 0x3FFC));
    }
}
