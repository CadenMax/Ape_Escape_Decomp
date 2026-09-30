#include "ctx.h"
#include "game.h"

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u8  pad10[0xD];
    u8  unk1D;
    u8  pad1E[0x37];
    u8  unk55;
} PadStruct;

typedef struct {
    u8  pad0[0x1C];
    s32 unk1C;
    s16 unk20;
} GameStruct;

extern Game D_800EC410_game;
extern PadStruct D_8013FC38_players;
extern GameStruct D_8013F420_playState;
extern u8 D_800F4670_cameraEye[];
extern u8 D_800F4678_cameraAt[];
extern u8 D_800E7980_viewMatrix[];
extern u8 D_800EC3F0_cameraRot[];
extern u8 D_8013EE38_strReady[];
extern u8 D_8013EE40_strGo[];

extern void GalaxyMonkey_ResetRound_801388A0(void);
extern void GalaxyMonkey_ClearPowerUps_8013B8D0(void);
extern void GalaxyMonkey_ClearMessages_801380F4(void);
extern void Camera_LookAt_80046690(void *, void *, void *, void *, s32);
extern void GalaxyMonkey_ResetWaveScript_8013B4F4(void);
extern void GalaxyMonkey_ReadPads_801360F0(void);
extern void GalaxyMonkey_PollPadState_801364EC(void);
extern void GalaxyMonkey_ReadSticks_80138A24(void);
extern void GalaxyMonkey_ClearGrid_80138974(void);
extern void GalaxyMonkey_SetEnemyTargets_8013A70C(void);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void DebugText_Reset_8008C470(void);
extern void Effects_Update_80069C4C(void);
extern void Effects_UpdatePools_8006AA58(void);
extern void GalaxyMonkey_UpdateShips_80139C38(void);
extern void GalaxyMonkey_UpdateEnemies_8013A588(void);
extern void GalaxyMonkey_UpdatePlayerShots_801398C8(void);
extern void GalaxyMonkey_UpdateEnemyShots_80139AB4(void);
extern void GalaxyMonkey_UpdatePowerUps_8013B96C(void);
extern void GalaxyMonkey_RunWaveScript_8013B570(void);
extern void GalaxyMonkey_DrawBackground_80137974(void);
extern void GalaxyMonkey_DrawHud_8013B18C(void);
extern void GalaxyMonkey_DrawEdgeWarnings_8013C850(void);
extern void GalaxyMonkey_SetTextPalette_80138390(s32);
extern void GalaxyMonkey_ShowMessage_80138120(s32, s32, void *, s32);
extern void GalaxyMonkey_UpdateMessage_80138150(void);
extern void GalaxyMonkey_DrawScorePopups_80138300(void);
extern void GalaxyMonkey_UpdateClock_8013CC30(void);
extern s32 GalaxyMonkey_GameOver_8013E754(void);
extern void GalaxyMonkey_ResetGameOver_8013E738(void);
extern void Sound_PlaySE_800878D0(s32);
extern s32 GalaxyMonkey_PauseMenu_801390D8(void);
extern void func_800286EC(s32);
extern void func_8002E540(s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void Cd_Manage_800125B8(void);

// Game mode lives at D_8013F420_playState+0x22: 1 how-to demo, 2 NORMAL PLAY, 3 3 MINUTE TIME ATTACK, 4 quit from the pause menu.
void GalaxyMonkey_Play_80138C70(void) {
    GalaxyMonkey_ResetRound_801388A0();
    GalaxyMonkey_ClearPowerUps_8013B8D0();
    GalaxyMonkey_ClearMessages_801380F4();
    D_800EC410_game.cameraEye.vx = 0;
    D_800EC410_game.cameraEye.vy = 0;
    D_800EC410_game.cameraEye.vz = 0;
    D_800EC410_game.cameraAt.vx = 0;
    D_800EC410_game.cameraAt.vy = 0;
    D_800EC410_game.cameraAt.vz = 0x1000;
    Camera_LookAt_80046690(D_800F4670_cameraEye, D_800F4678_cameraAt, D_800E7980_viewMatrix, D_800EC3F0_cameraRot, 0);
    GalaxyMonkey_ResetWaveScript_8013B4F4();

    while (1) {
        GalaxyMonkey_ReadPads_801360F0();
        GalaxyMonkey_PollPadState_801364EC();
        GalaxyMonkey_ReadSticks_80138A24();
        GalaxyMonkey_ClearGrid_80138974();
        GalaxyMonkey_SetEnemyTargets_8013A70C();
        D_800EC410_game.frame++;
        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();
        Effects_Update_80069C4C();
        Effects_UpdatePools_8006AA58();
        GalaxyMonkey_UpdateShips_80139C38();
        GalaxyMonkey_UpdateEnemies_8013A588();
        GalaxyMonkey_UpdatePlayerShots_801398C8();
        GalaxyMonkey_UpdateEnemyShots_80139AB4();
        GalaxyMonkey_UpdatePowerUps_8013B96C();
        if (((D_8013FC38_players.unk0 & D_8013FC38_players.unk4) & 0x800) ||
            ((D_8013FC38_players.unk8 & D_8013FC38_players.unkC) & 0x800)) {
            if ((D_8013FC38_players.unk1D + D_8013FC38_players.unk55) > 0) {
                D_8013F420_playState.unk20 = 1;
            }
        }
        GalaxyMonkey_RunWaveScript_8013B570();
        GalaxyMonkey_DrawBackground_80137974();
        GalaxyMonkey_DrawHud_8013B18C();
        GalaxyMonkey_DrawEdgeWarnings_8013C850();
        GalaxyMonkey_SetTextPalette_80138390(2);
        if (D_8013F420_playState.unk1C == 0xF0) {
            GalaxyMonkey_ShowMessage_80138120(0x9C, 0x70, D_8013EE38_strReady, 0x64);
        }
        if (D_8013F420_playState.unk1C == 0x78) {
            GalaxyMonkey_ShowMessage_80138120(0xA8, 0x70, D_8013EE40_strGo, 0x64);
        }
        GalaxyMonkey_UpdateMessage_80138150();
        GalaxyMonkey_DrawScorePopups_80138300();
        GalaxyMonkey_UpdateClock_8013CC30();
        if ((D_8013FC38_players.unk1D + D_8013FC38_players.unk55) == 0) {
            if (GalaxyMonkey_GameOver_8013E754()) {
                break;
            }
        } else {
            GalaxyMonkey_ResetGameOver_8013E738();
        }
        if (D_8013F420_playState.unk20 != 0) {
            Sound_PlaySE_800878D0(3);
            if (GalaxyMonkey_PauseMenu_801390D8()) {
                break;
            }
        }
        func_800286EC(0);
        func_8002E540(0);
        func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
        func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
        func_80028CE0(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
        Cd_Manage_800125B8();
    }
    func_800286EC(0);
    func_8002E540(0);
    func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
    func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
    func_80028CE0(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
}
