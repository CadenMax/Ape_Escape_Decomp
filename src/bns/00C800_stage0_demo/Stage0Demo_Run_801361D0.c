#include "ctx.h"
#include "game.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

extern Game D_800EC410_game;
extern Unk8 D_801363E0_clearRect;

extern void Gfx_InitBuffers_8005D00C(void);
extern void func_80028370(s32);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void DebugText_Reset_8008C470(void);
extern s32 Stage0Demo_Update_80136350(s32);
extern void func_800286EC(s32);
extern void func_8002E540(s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void func_80028870(void *, s32, s32, s32);

// Clears the screen, then each frame runs Stage0Demo_Update(arg0) until it returns < 0.
s32 Stage0Demo_Run_801361D0(s32 arg0) {
    Unk8 rect;
    s32 idx;

    rect = D_801363E0_clearRect;
    Gfx_InitBuffers_8005D00C();
    func_80028370(1);
    func_80028870(&rect, 0, 0, 0);
    func_800286EC(0);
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
        func_800286EC(0);
        func_8002E540(0);
        idx = D_800EC410_game.bufIdx;
        D_800EC410_game.frame = D_800EC410_game.frame + 1;
        func_80028F1C(&D_800EC410_game.db[idx].disp);
        func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx]);
        func_80028CE0(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
    }
    return 0;
}
