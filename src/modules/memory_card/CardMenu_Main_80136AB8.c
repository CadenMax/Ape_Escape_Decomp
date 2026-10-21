#include "ctx.h"
#include "pad.h"
#include "game.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

extern Game D_800EC410_game;
extern Unk8 D_8013A9EC_clearRect;
extern PadRecv D_800E5390_padBufs[2];
extern s32 D_800E55A0_padActionStickMode;
extern s16 D_8013AF92_caller;
extern void *D_8013B230_savedVSyncCallback;
extern u8 D_8013AFA4_loadListBgm[];
extern u8 D_8013AFAC_loadList[];

extern void PadStopCom(void);
extern void func_80141BC0(void);
extern void McxStopCom_80141C30(void);
extern void PadInitDirect(void *, void *);
extern void PadStartCom(void);
extern void ChangeClearPAD(s32);
extern void Pad_Setup_80012CA0(s32);
extern s32 Sound_GetBGMSeq_800864E0(void);
extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void VSync(s32);
extern void CardMenu_ThreadReset_80141B20(void);
extern void *VSyncCallback(void *);
extern void CardMenu_VSyncCallback_80136D58(void);
extern void ResetGraph(s32);
extern void ClearImage(void *, s32, s32, s32);
extern void DrawSync(s32);
extern void Sound_StopSEResetVolume_80086248(void);
extern void CardMenu_Init_80136D90(void);
extern void CardMenu_RunMenu_80136ED8(void);
extern void CardMenu_RunSavePrompt_80137104(void);
extern void CardMenu_RunFileScreen_8013758C(s16);
extern void CardMenu_RunPocketStation_8013C810(void);
extern void Sound_StopAndUnload_800870A8(s32);

// Module entry for game modes 0xE, 0x15, 0x16 and 0x23; runs each mode's frame loop until gameMode becomes 0, 3, 0xD or 0x1C.
s32 CardMenu_Main_80136AB8(void) {
    Unk8 rect;

    rect = D_8013A9EC_clearRect;
    PadStopCom();
    func_80141BC0();
    PadInitDirect(&D_800E5390_padBufs[0], &D_800E5390_padBufs[1]);
    PadStartCom();
    ChangeClearPAD(0);
    Pad_Setup_80012CA0(0);
    D_800E55A0_padActionStickMode = 0;

    if (Sound_GetBGMSeq_800864E0() < 0) {
        Load_StartList_80011194(D_8013AFA4_loadListBgm);
    } else {
        Load_StartList_80011194(D_8013AFAC_loadList);
    }
    while (Load_Poll_800116C0() >= 0) {
        Cd_Manage_800125B8();
        VSync(2);
    }

    CardMenu_ThreadReset_80141B20();
    D_8013B230_savedVSyncCallback = VSyncCallback(CardMenu_VSyncCallback_80136D58);
    ResetGraph(1);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    Sound_StopSEResetVolume_80086248();
    CardMenu_Init_80136D90();
if (D_800EC410_game.gameMode == 0x15) { D_8013AF92_caller = 0x15; CardMenu_RunMenu_80136ED8(); } else if (D_800EC410_game.gameMode == 0x23) { D_8013AF92_caller = 0x23; CardMenu_RunSavePrompt_80137104(); }

    while (1) {
        switch (D_800EC410_game.gameMode) {
        case 0:
        case 3:
        case 13:
        case 28:
            goto end;
        case 14:
            CardMenu_RunFileScreen_8013758C(D_8013AF92_caller);
            break;
        case 22:
            CardMenu_RunPocketStation_8013C810();
            break;
        case 21:
            CardMenu_RunMenu_80136ED8();
            break;
        case 35:
            CardMenu_RunSavePrompt_80137104();
            break;
        }
    }
end:
    PadStopCom();
    McxStopCom_80141C30();
    PadInitDirect(&D_800E5390_padBufs[0], &D_800E5390_padBufs[1]);
    PadStartCom();
    ChangeClearPAD(0);
    Pad_Setup_80012CA0(0);
    D_800E55A0_padActionStickMode = 0;
if (D_800EC410_game.gameMode != 0x1C) { if (D_800EC410_game.gameMode == 0) Sound_StopAndUnload_800870A8(0); else Sound_StopAndUnload_800870A8(1); }
    VSyncCallback(D_8013B230_savedVSyncCallback);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    return 0;
}
