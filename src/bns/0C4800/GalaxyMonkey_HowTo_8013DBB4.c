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

typedef struct {
    u8 pad[0x28];
    s32 unk28;
} Body;
extern Body D_8013FDB0_ships;
extern void GalaxyMonkey_HowToInitShip_8013D560(void);
extern void GalaxyMonkey_HowToMovePointer_8013D07C(s32);
extern void GalaxyMonkey_HowToPlaceEnemies_8013D8F0(void);
extern void GalaxyMonkey_HowToScriptSticks_8013D5B0(void);
extern void GalaxyMonkey_HowToShowEnemies_8013D948(void);
extern void GalaxyMonkey_DrawHighScores_8013EA18(void);
extern void GalaxyMonkey_HowToDrawSticks_8013CDE8(void);
extern void GalaxyMonkey_HowToDrawLabels_8013D228(void);
extern void GalaxyMonkey_DrawPressToSkip_8013DB28(s32, s32);

void GalaxyMonkey_HowTo_8013DBB4(void) {
    u32 pad;

    GalaxyMonkey_ResetRound_801388A0();
    GalaxyMonkey_ClearPowerUps_8013B8D0();
    GalaxyMonkey_HowToInitShip_8013D560();
    GalaxyMonkey_HowToMovePointer_8013D07C(0);
    GalaxyMonkey_HowToPlaceEnemies_8013D8F0();
    GalaxyMonkey_ClearMessages_801380F4();
    D_800EC410_game.cameraEye.vx = 0;
    D_800EC410_game.cameraEye.vy = 0;
    D_800EC410_game.cameraEye.vz = 0;
    D_800EC410_game.cameraAt.vx = 0;
    D_800EC410_game.cameraAt.vy = 0;
    D_800EC410_game.cameraAt.vz = 0x1000;
    Camera_LookAt_80046690(D_800F4670_cameraEye, D_800F4678_cameraAt, D_800E7980_viewMatrix, D_800EC3F0_cameraRot, 0);
    GalaxyMonkey_ResetWaveScript_8013B4F4();
    D_800EC410_game.frame = 0;
    while (1) {
        GalaxyMonkey_ReadPads_801360F0();
        GalaxyMonkey_PollPadState_801364EC();
        GalaxyMonkey_ReadSticks_80138A24();
        GalaxyMonkey_HowToScriptSticks_8013D5B0();
        D_800EC410_game.frame++;
        pad = (D_8013FC38_players.unk0 & D_8013FC38_players.unk4) | (D_8013FC38_players.unk8 & D_8013FC38_players.unkC);
        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();
        Effects_Update_80069C4C();
        Effects_UpdatePools_8006AA58();
        if (D_800EC410_game.frame < 0x700) {
            if (D_800EC410_game.frame > 0x680) {
                D_8013FDB0_ships.unk28 -= 0x20;
            }
            GalaxyMonkey_UpdateShips_80139C38();
        } else if (D_800EC410_game.frame < 0xA40) {
            GalaxyMonkey_HowToShowEnemies_8013D948();
        } else {
            GalaxyMonkey_DrawHighScores_8013EA18();
        }
        GalaxyMonkey_UpdatePlayerShots_801398C8();
        GalaxyMonkey_HowToDrawSticks_8013CDE8();
        GalaxyMonkey_HowToDrawLabels_8013D228();
        GalaxyMonkey_UpdatePowerUps_8013B96C();
        if (D_800EC410_game.frame & 0x20) {
            GalaxyMonkey_DrawPressToSkip_8013DB28(0xC8, 0x1A);
        }
        if (pad & 0x60) {
            Sound_PlaySE_800878D0(0);
            if (D_800EC410_game.frame < 0x700) {
                D_800EC410_game.frame = 0x700;
                GalaxyMonkey_ClearPowerUps_8013B8D0();
            } else if (D_800EC410_game.frame < 0xA40) {
                D_800EC410_game.frame = 0xA40;
            } else {
                break;
            }
        }
        if (D_800EC410_game.frame > 0xB80) {
            Sound_PlaySE_800878D0(0);
            break;
        }
        GalaxyMonkey_DrawBackground_80137974();
        GalaxyMonkey_UpdateMessage_80138150();
        GalaxyMonkey_DrawScorePopups_80138300();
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
