#include "ctx.h"
#include "game.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

typedef struct {
    u8 pad[0x22];
    u8 unk22;
} Unk5390;

extern Game D_800EC410_game;
extern Unk8 D_8013A9EC_clearRect;
extern Unk5390 D_800E5390_padBufs;
extern s32 D_800E55A0_padActionStickMode;
extern s16 D_8013AF92_caller;
extern void *D_8013B230_savedVSyncCallback;
extern u8 D_8013AFA4_loadListBgm[];
extern u8 D_8013AFAC_loadList[];

extern void func_8002B4E0(void);
extern void func_80141BC0(void);
extern void McxStopCom_80141C30(void);
extern void func_8002B960(void *, void *);
extern void func_8002B4C0(void);
extern void func_8002F210(s32);
extern void Pad_Setup_80012CA0(s32);
extern s32 Sound_GetBGMSeq_800864E0(void);
extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void func_8002E540(s32);
extern void MemCard_ThreadReset_80141B20(void);
extern void *func_8002E7E0(void *);
extern void MemCard_VSyncCallback_80136D58(void);
extern void func_80028370(s32);
extern void func_80028870(void *, s32, s32, s32);
extern void func_800286EC(s32);
extern void Sound_StopSEResetVolume_80086248(void);
extern void MemCard_Init_80136D90(void);
extern void MemCard_RunMenu_80136ED8(void);
extern void MemCard_RunSavePrompt_80137104(void);
extern void MemCard_RunFileScreen_8013758C(s16);
extern void MemCard_RunPocketStation_8013C810(void);
extern void Sound_StopAndUnload_800870A8(s32);

// Module entry for game modes 0xE, 0x15, 0x16 and 0x23; runs each mode's frame loop until gameMode becomes 0, 3, 0xD or 0x1C.
s32 MemCard_Main_80136AB8(void) {
    Unk8 sp10;

    sp10 = D_8013A9EC_clearRect;
    func_8002B4E0();
    func_80141BC0();
    func_8002B960(&D_800E5390_padBufs, &D_800E5390_padBufs.unk22);
    func_8002B4C0();
    func_8002F210(0);
    Pad_Setup_80012CA0(0);
    D_800E55A0_padActionStickMode = 0;
    if (Sound_GetBGMSeq_800864E0() < 0) {
        Load_StartList_80011194(D_8013AFA4_loadListBgm);
    } else {
        Load_StartList_80011194(D_8013AFAC_loadList);
    }
    while (Load_Poll_800116C0() >= 0) {
        Cd_Manage_800125B8();
        func_8002E540(2);
    }
    MemCard_ThreadReset_80141B20();
    D_8013B230_savedVSyncCallback = func_8002E7E0(MemCard_VSyncCallback_80136D58);
    func_80028370(1);
    func_80028870(&sp10, 0, 0, 0);
    func_800286EC(0);
    Sound_StopSEResetVolume_80086248();
    MemCard_Init_80136D90();
if (D_800EC410_game.gameMode == 0x15) { D_8013AF92_caller = 0x15; MemCard_RunMenu_80136ED8(); } else if (D_800EC410_game.gameMode == 0x23) { D_8013AF92_caller = 0x23; MemCard_RunSavePrompt_80137104(); }
    while (1) {
        switch (D_800EC410_game.gameMode) {
        case 0:
        case 3:
        case 13:
        case 28:
            goto end;
        case 14:
            MemCard_RunFileScreen_8013758C(D_8013AF92_caller);
            break;
        case 22:
            MemCard_RunPocketStation_8013C810();
            break;
        case 21:
            MemCard_RunMenu_80136ED8();
            break;
        case 35:
            MemCard_RunSavePrompt_80137104();
            break;
        }
    }
end:
    func_8002B4E0();
    McxStopCom_80141C30();
    func_8002B960(&D_800E5390_padBufs, &D_800E5390_padBufs.unk22);
    func_8002B4C0();
    func_8002F210(0);
    Pad_Setup_80012CA0(0);
    D_800E55A0_padActionStickMode = 0;
if (D_800EC410_game.gameMode != 0x1C) { if (D_800EC410_game.gameMode == 0) Sound_StopAndUnload_800870A8(0); else Sound_StopAndUnload_800870A8(1); }
    func_8002E7E0(D_8013B230_savedVSyncCallback);
    func_80028870(&sp10, 0, 0, 0);
    func_800286EC(0);
    return 0;
}
