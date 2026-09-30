#include "ctx.h"
#include "game.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
} Cam;

typedef struct {
    u8 pad0[0x22];
    s16 unk22;
    u8 pad24[4];
    s32 unk28;
    s32 unk2C;
    s32 unk30;
} State;

extern void GalaxyMonkey_VSyncCallback_801365E8(void);
extern void D_8005CF54(void);
extern Cam D_800EC060_roomGrid;
extern Game D_800EC410_game;
extern State D_8013F420_playState;
extern u8 D_8013F024_loadList[];
extern Unk8 D_8013EC18_clearRect;

extern void func_8002E7E0(void *);
extern void Gfx_InitBuffers_8005D00C(void);
extern void Mem_Init_8008C0FC(void);
extern void GalaxyMonkey_InitStars_801378B4(void);
extern void GalaxyMonkey_AllocShots_80139484(void);
extern void GalaxyMonkey_ClearPlayerShots_801394C0(void);
extern void GalaxyMonkey_ClearEnemyShots_801394E4(void);
extern void GalaxyMonkey_ClearEnemies_8013A2DC(void);
extern void Effects_Init_80069560(void);
extern void Effects_ClearPools_8006AA10(void);
extern void GalaxyMonkey_SetupPadActuators_8013628C(s32, s32, s32);
extern void func_8002E540(s32);
extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void func_8002FB10(s32);
extern void GalaxyMonkey_InitAssets_80138634(void);
extern void Sound_StopSEResetVolume_80086248(void);
extern s32 GalaxyMonkey_TitleMenu_80136F70(void);
extern void GalaxyMonkey_HowTo_8013DBB4(void);
extern void GalaxyMonkey_JoinScreen_80136744(void);
extern void GalaxyMonkey_Play_80138C70(void);
extern void func_800286EC(s32);
extern void func_80028870(void *, s32, s32, s32);
extern void Sound_StopAndUnload_800870A8(s32);
extern void Pad_Setup_80012CA0(s32);
extern void Load_NowLoading_80011754(void);

// Galaxy Monkey, the arcade shooter built into KKIIDDZZ (game mode 0x21, module
// bns.0C4800). PCSX-Redux: stepping on the pad under the "GALAXY MONKEY" screen in
// the Time Station arcade (room 0x5B) gives exit reason 30 -> mode 0x21, title menu
// NORMAL PLAY / 3 MINUTE TIME ATTACK / HOW TO / OPTION / EXIT. Returns to 0xD.
// The debug MINI GAME menu also starts it (loads file 0x1AB, then calls this).
void GalaxyMonkey_Main_80137694(void) {
    Unk8 rect;
    s32 choice;

    func_8002E7E0(GalaxyMonkey_VSyncCallback_801365E8);
    Gfx_InitBuffers_8005D00C();
    Mem_Init_8008C0FC();
    GalaxyMonkey_InitStars_801378B4();
    GalaxyMonkey_AllocShots_80139484();
    GalaxyMonkey_ClearPlayerShots_801394C0();
    GalaxyMonkey_ClearEnemyShots_801394E4();
    GalaxyMonkey_ClearEnemies_8013A2DC();
    Effects_Init_80069560();
    Effects_ClearPools_8006AA10();
    GalaxyMonkey_SetupPadActuators_8013628C(0, 0, 0);
    GalaxyMonkey_SetupPadActuators_8013628C(0, 1, 0x10);
    D_800EC060_roomGrid.unk24 = 0;
    D_800EC060_roomGrid.unk28 = 0x1000;
    func_8002E540(0);
    Load_StartList_80011194(D_8013F024_loadList);
    while (Load_Poll_800116C0() >= 0) {
        Cd_Manage_800125B8();
        func_8002E540(2);
    }
    func_8002FB10(0x148);
    GalaxyMonkey_InitAssets_80138634();
    D_800EC410_game.frame = 0;
    Sound_StopSEResetVolume_80086248();
    while ((choice = GalaxyMonkey_TitleMenu_80136F70()) >= 0) {
        if (choice == 1) {
            GalaxyMonkey_HowTo_8013DBB4();
            continue;
        }
        GalaxyMonkey_JoinScreen_80136744();
        GalaxyMonkey_Play_80138C70();
        switch (D_8013F420_playState.unk22) {
        case 2:
            D_8013F420_playState.unk2C = D_8013F420_playState.unk28;
            break;
        case 3:
            D_8013F420_playState.unk30 = D_8013F420_playState.unk28;
            break;
        }
    }
    func_800286EC(0);
    rect = D_8013EC18_clearRect;
    func_8002E540(0);
    func_80028870(&rect, 0, 0, 0);
    func_800286EC(0);
    Sound_StopAndUnload_800870A8(0);
    func_8002E7E0(D_8005CF54);
    Pad_Setup_80012CA0(0);
    D_800EC410_game.gameMode = 0xD;
    Load_NowLoading_80011754();
}
