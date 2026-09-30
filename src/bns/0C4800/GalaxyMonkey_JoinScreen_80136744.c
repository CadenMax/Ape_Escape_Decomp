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
    s16 unk22;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
} GameStruct;

extern Game D_800EC410_game;
extern PadStruct D_8013FC38_players;
extern GameStruct D_8013F420_playState;
extern u8 D_800F4670_cameraEye[];
extern u8 D_800F4678_cameraAt[];
extern u8 D_800EC3F0_cameraRot[];
extern u8 D_8013EE38_strReady[];
extern u8 D_8013EE40_strGo[];

extern void GalaxyMonkey_ResetRound_801388A0(void);
extern void GalaxyMonkey_ClearPowerUps_8013B8D0(void);
extern void GalaxyMonkey_ClearMessages_801380F4(void);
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


extern void GalaxyMonkey_HowToInitShip_8013D560(void);
extern void GalaxyMonkey_HowToMovePointer_8013D07C(s32);
extern void GalaxyMonkey_HowToPlaceEnemies_8013D8F0(void);
extern void GalaxyMonkey_HowToScriptSticks_8013D5B0(void);
extern void GalaxyMonkey_HowToShowEnemies_8013D948(void);
extern void GalaxyMonkey_DrawHighScores_8013EA18(void);
extern void GalaxyMonkey_HowToDrawSticks_8013CDE8(void);
extern void GalaxyMonkey_HowToDrawLabels_8013D228(void);
extern void GalaxyMonkey_DrawPressToSkip_8013DB28(s32, s32);

typedef struct {
    u8 pad0[0x14];
    void *unk14;
    u8 pad18[0x24 - 0x18];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x60 - 0x30];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x74 - 0x66];
} Body;
typedef struct {
    u8 pad[0x74];
} Model;
typedef struct {
    u32 ot[0x1000];
    u8 pad[0x78];
} DrawBuf;
extern Body D_8013FDB0_ships[];
extern Model D_8013FE10[];
extern SVECTOR D_800F4BF0_boneAngles[3];
extern s32 D_8013F020_bgScroll;
extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800AF180_aspectMatrix;
extern u8 D_800E7DC0_projVerts[];
extern DrawBuf D_800EC490_gameDbOt[];
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void Matrix_FromDirXZ_80014824(Model *, void *);
extern void Model_BuildBoneMats_80015524(Body *, s32);
extern void Model_ProjectVerts_80016A80(Body *);
extern void Model_Draw_80017CF4(u32 *, u8 *, Body *);
extern void GalaxyMonkey_DrawJoinText_80136610(void);

void GalaxyMonkey_JoinScreen_80136744(void) {
    s32 i;
    s32 x;
    DrawBuf *b = D_800EC490_gameDbOt;
    Body *p;
    Model *q;
    s32 f;
    Model *m;
    Model *mb = D_8013FE10;

    while (1) {
        f = 1; f = 2; f = 3; f = 4; f = 5; f = 6; f = 7; f = 8; f = 9; f = 10; f = 11;
        GalaxyMonkey_ReadPads_801360F0();
        GalaxyMonkey_PollPadState_801364EC();
        D_800EC410_game.frame++;
        i = 0;
        m = mb;
        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();
        Matrix_Identity_8004639C(&D_800E7980_viewMatrix);
        func_8002FF70(&D_800AF180_aspectMatrix, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
        for (x = -0xFA; i < 2; i++) {
            f = 0;
            p = &D_8013FDB0_ships[i];
            q = m++;
            p->unk24 = x;
            x += 0x1F4;
            p->unk28 = 0xC0;
            p->unk2C = 0x3D8;
            p->unk60 = 0;
            p->unk62 = 0;
            p->unk64 = -0x1000;
            Matrix_FromDirXZ_80014824(q, p->unk14);
            D_800F4BF0_boneAngles[0].vx = 0;
            f = D_800EC410_game.frame;
            D_800F4BF0_boneAngles[0].vy = f << 3;
            D_800F4BF0_boneAngles[0].vz = 0;
            D_800F4BF0_boneAngles[1].vx = 0;
            D_800F4BF0_boneAngles[1].vy = f << 5;
            D_800F4BF0_boneAngles[1].vz = 0;
            D_800F4BF0_boneAngles[2].vx = 0;
            D_800F4BF0_boneAngles[2].vy = -f << 6;
            D_800F4BF0_boneAngles[2].vz = 0;
            Model_BuildBoneMats_80015524(p, 1);
            Model_ProjectVerts_80016A80(p);
            Model_Draw_80017CF4((u32 *)D_800EC410_game.ot, D_800E7DC0_projVerts, p);
        }
        D_8013F020_bgScroll = 0;
        GalaxyMonkey_DrawBackground_80137974();
        GalaxyMonkey_DrawJoinText_80136610();
        func_800286EC(0);
        func_8002E540(0);
        func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
        func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
        func_80028CE0((u32 *)(D_800EC410_game.bufIdx * 0x4078 + (u32)b + 0x3FFC));
        Cd_Manage_800125B8();
        if ((D_8013FC38_players.unk0 & D_8013FC38_players.unk4) & 0x860) {
            if (D_8013FC38_players.unk1D == 1) {
                break;
            }
            D_8013FC38_players.unk1D = 1;
        }
        if ((D_8013FC38_players.unk8 & D_8013FC38_players.unkC) & 0x860) {
            if (D_8013FC38_players.unk55 == 1) {
                break;
            }
            D_8013FC38_players.unk55 = 1;
        }
    }
    D_8013F420_playState.unk24 = 0;
    if (D_8013FC38_players.unk1D) {
        D_8013F420_playState.unk24 = 1;
    }
    if (D_8013FC38_players.unk55) {
        D_8013F420_playState.unk24 |= 2;
    }
    if (D_8013F420_playState.unk22 == 2) {
        D_8013F420_playState.unk28 = D_8013F420_playState.unk2C;
    } else {
        D_8013F420_playState.unk28 = D_8013F420_playState.unk30;
    }
}
