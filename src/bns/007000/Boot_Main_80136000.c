#include "ctx.h"
#include "game.h"

typedef struct {
    s16 x, y, w, h;
} GRECT;

typedef struct {
    u8 b0;
    u8 b1;
} Pad;

extern Game D_800EC410_game;
extern GRECT D_80136B40_clearRect;
extern u8 D_80136B50_bootLoadList[];
extern Pad D_800E5390_padBufs;

extern s32 func_8002E540(s32);
extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void func_80028654(s32);
extern void func_80028370(s32);
extern void func_800284E4(s32);
extern void func_80028870(GRECT *, s32, s32, s32);
extern void func_800286EC(s32);
extern void func_80136920(void);
extern s32 Boot_InitDisplay_80136428(void);
extern void Sound_StopSEResetVolume_80086248(void);
extern s32 Boot_ShowScreen1_801362A8(void);
extern s32 Boot_ShowScreen2_80136538(void);
extern s32 Boot_ShowPadNotice_801366FC(void);
extern void Sound_StopAndUnload_800870A8(s32);
extern void func_80028900(GRECT *, s32, s32, s32);
extern void Gfx_InitBuffers_8005D00C(void);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void Load_StartTable_80011104(s32, s32);

// Boot sequence, game mode 0 (module bns.007000). Waits 240 VSyncs, then runs
// Boot_ShowScreen1_801362A8 and Boot_ShowScreen2_80136538 (each starts stream 0 / 6 with
// Load_StartTable_80011104 and waits on it; both are still images, TIM lists from HED files 0x11 / 0x12), then
// Boot_ShowPadNotice_801366FC only when the pad's type nibble is not 7 (7 = analog), then
// sets mode 0x1A (opening cutscene).
s32 Boot_Main_80136000(void) {
    GRECT r;
    s32 t;

    r = D_80136B40_clearRect;
    func_8002E540(0);
    t = func_8002E540(-1);
    Load_StartList_80011194(D_80136B50_bootLoadList);
    while (Load_Poll_800116C0() == 0) {
        Cd_Manage_800125B8();
        func_8002E540(2);
    }
    while (func_8002E540(-1) - t < 0xF0) {
        func_8002E540(0);
    }
    func_8002E540(0);
    func_80028654(0);
    func_80028370(0);
    func_800284E4(0);
    r.x = 0;
    r.y = 0;
    r.w = 0x280;
    r.h = 0x100;
    func_80028870(&r, 0, 0, 0);
    r.x = 0;
    r.y = 0x100;
    r.w = 0x280;
    r.h = 0x100;
    func_80028870(&r, 0, 0, 0);
    func_800286EC(0);
    func_8002E540(0);
    D_800EC410_game.libCryptFailed = 0;
    func_80136920();
    r.x = 0;
    r.y = 0;
    r.w = 0x280;
    r.h = 0x200;
    Boot_InitDisplay_80136428();
    Sound_StopSEResetVolume_80086248();
    if (Boot_ShowScreen1_801362A8() < 0) {
        return 0;
    }
    if (Boot_ShowScreen2_80136538() < 0) {
        return 0;
    }
    if (D_800E5390_padBufs.b0 != 0 || (D_800E5390_padBufs.b1 >> 4) != 7) {
        if (Boot_ShowPadNotice_801366FC() < 0) {
            return 0;
        }
    }
    Sound_StopAndUnload_800870A8(1);
    func_80028900(&r, 0, 0, 0);
    func_800286EC(0);
    Gfx_InitBuffers_8005D00C();
    func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
    func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
    Load_StartTable_80011104(0, 0xC);
    while (Load_Poll_800116C0() == 0) {
        Cd_Manage_800125B8();
        func_8002E540(2);
    }
    D_800EC410_game.gameMode = 0x1A;
    D_800EC410_game.cutscene = 2;
    D_800EC410_game.demoIdx = 4;
    return 0;
}
