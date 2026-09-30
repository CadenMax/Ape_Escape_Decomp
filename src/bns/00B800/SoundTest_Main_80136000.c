#include "ctx.h"
#include "game.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

extern Game D_800EC410_game;
extern Unk8 D_80136A80_clearRect;
extern s32 D_80136B40_sightStage;
extern s32 D_80136B4C_page;
extern s32 D_80136B50_menuRow;

extern void Gfx_InitBuffers_8005D00C(void);
extern void func_80028370(s32);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void DebugText_Reset_8008C470(void);
extern s32 SoundTest_Update_801361BC(void);
extern void func_800286EC(s32);
extern void func_8002E540(s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void func_80028870(void *, s32, s32, s32);

// Sound Test debug menu (KKIIDDZZ.BNS module 0x00B800); see
// docs/sound-test.md. Clears the screen (ResetGraph / ClearImage / DrawSync),
// runs SoundTest_Update each frame until it returns < 0, then sets the next
// game mode D_800EC410_game+0x8128 to 3.
s32 SoundTest_Main_80136000(void) {
    Unk8 sp10;
    s32 idx;

    sp10 = D_80136A80_clearRect;
    Gfx_InitBuffers_8005D00C();
    func_80028370(1);
    func_80028870(&sp10, 0, 0, 0);
    func_800286EC(0);
    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    D_80136B40_sightStage = 0;
    D_800EC410_game.bufIdx = 0;
    D_80136B4C_page = 0;
    D_80136B50_menuRow = 0;
    D_800EC410_game.debugText |= 2;
    while (1) {
        Pad_Update_80013254(2);
        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();
        if (SoundTest_Update_801361BC() < 0) {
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
    D_800EC410_game.gameMode = 3;
    return 0;
}
