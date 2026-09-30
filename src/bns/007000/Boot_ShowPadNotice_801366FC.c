#include "ctx.h"
#include "game.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect16;

extern Game D_800EC410_game;

extern void func_80028900(Rect16 *, s32, s32, s32);
extern void func_800286EC(s32);
extern void func_8002E540(s32);
extern void Cd_ReadFile_800112E4(s32, void *);
extern void Cd_Sync_8001256C(s32);
extern void Tim_LoadList_80068D70(void *);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void Cd_Manage_800125B8(void);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);

// Shows image file 0x22 for 0xF0 frames. Boot_Main only calls it when the
// controller is not analog, so it is probably the DualShock notice.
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
    func_80028900(&rect, 0, 0, 0);
    func_800286EC(0);

    rect.x = 0;
    rect.y = 0x100;
    rect.w = 0x280;
    rect.h = 0x100;
    func_80028900(&rect, 0, 0, 0);
    func_800286EC(0);

    func_8002E540(0);
    Cd_ReadFile_800112E4(0x22, (void *)0x80154000);
    Cd_Sync_8001256C(0);
    Tim_LoadList_80068D70((void *)0x80154000);
    func_800286EC(0);
    func_8002E540(2);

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
        func_800286EC(0);
        func_8002E540(0);
        func_80028F1C((void *)(ctx->bufIdx * 0x4078 + dispBase));
        func_80028D50((void *)(ctx->bufIdx * 0x4078 + drawBase));
        func_80028CE0((void *)(ctx->bufIdx * 0x4078 + otBase + 0x3FFC));
    }
}
