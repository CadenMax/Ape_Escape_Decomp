#include "ctx.h"
#include "pad.h"
#include "game.h"

typedef struct {
    s16 x, y, w, h;
} GRECT;

extern Game D_800EC410_game;
extern GRECT D_80136B40_clearRect;
extern u8 D_80136B50_bootLoadList[];
extern PadRecv D_800E5390_padBufs[2];

extern s32 VSync(s32);
extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void SetDispMask(s32);
extern void ResetGraph(s32);
extern void SetGraphDebug(s32);
extern void ClearImage(GRECT *, s32, s32, s32);
extern void DrawSync(s32);
extern void Boot_CheckLibCrypt_80136920(void);
extern s32 Boot_InitDisplay_80136428(void);
extern void Sound_StopSEResetVolume_80086248(void);
extern s32 Boot_ShowScreen1_801362A8(void);
extern s32 Boot_ShowScreen2_80136538(void);
extern s32 Boot_ShowPadNotice_801366FC(void);
extern void Sound_StopAndUnload_800870A8(s32);
extern void ClearImage2(GRECT *, s32, s32, s32);
extern void Gfx_InitBuffers_8005D00C(void);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void Load_StartTable_80011104(s32, s32);

// Boot sequence, game mode 0 (module bns.007000). Loads D_80136B50_bootLoadList, waits until 240 VSyncs
// have passed since entry, clears VRAM, runs the Boot_CheckLibCrypt_80136920 check and Boot_InitDisplay_80136428, then
// Boot_ShowScreen1_801362A8 and Boot_ShowScreen2_80136538 (each starts load-table entry 0 / 6 with
// Load_StartTable_80011104 and waits on it; both lists start with a TIM list, HED files 0x11 / 0x12), then
// Boot_ShowPadNotice_801366FC unless pad 0 reads OK with type nibble 7 (analog), loads load-table entry 0xC,
// and sets mode 0x1A with cutscene 2 (TITLE in docs/cutscenes.md) and demoIdx 4.
s32 Boot_Main_80136000(void) {
    GRECT r;
    s32 t;

    r = D_80136B40_clearRect; // dead: all four fields are overwritten before the first ClearImage
    VSync(0);
    t = VSync(-1);
    Load_StartList_80011194(D_80136B50_bootLoadList);

    while (Load_Poll_800116C0() == 0) {
        Cd_Manage_800125B8();
        VSync(2);
    }
    while (VSync(-1) - t < 0xF0) {
        VSync(0);
    }

    VSync(0);
    SetDispMask(0);
    ResetGraph(0);
    SetGraphDebug(0);
    r.x = 0;
    r.y = 0;
    r.w = 0x280;
    r.h = 0x100;
    ClearImage(&r, 0, 0, 0);
    r.x = 0;
    r.y = 0x100;
    r.w = 0x280;
    r.h = 0x100;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    VSync(0);
    D_800EC410_game.libCryptFailed = 0;
    Boot_CheckLibCrypt_80136920();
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

    if (D_800E5390_padBufs[0].status != 0 || (D_800E5390_padBufs[0].id >> 4) != 7) {
        if (Boot_ShowPadNotice_801366FC() < 0) {
            return 0;
        }
    }

    Sound_StopAndUnload_800870A8(1);
    ClearImage2(&r, 0, 0, 0);
    DrawSync(0);
    Gfx_InitBuffers_8005D00C();
    PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
    PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
    Load_StartTable_80011104(0, 0xC);

    while (Load_Poll_800116C0() == 0) {
        Cd_Manage_800125B8();
        VSync(2);
    }

    D_800EC410_game.gameMode = 0x1A;
    D_800EC410_game.cutscene = 2;
    D_800EC410_game.demoIdx = 4;
    return 0;
}
