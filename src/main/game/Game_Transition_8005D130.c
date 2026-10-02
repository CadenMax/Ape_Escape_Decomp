#include "ctx.h"
#include "cd.h"
#include "player.h"
#include "game.h"

typedef struct Rect8 {
    s16 x, y, w, h;
} Rect8;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern CdManager D_800E3950_cd;
extern s32 D_800E3958_cdLoadPhase;
extern s32 D_800E3960_cdSeekSector;
extern s16 D_800EC388_playerCookies;
extern s16 D_800B02A2_clockHold;
extern Rect8 D_800A59C0_transitionClearRect;

extern void StageClock_Stop_8005DD58(void);
extern void Level_EnterRoom_80096794(s32);
extern void Player_Init_8003274C(void);
extern void Room_Enter_80031B80(s32, s32);
extern void Player_SetMode_8007B3D4(s32);
extern void func_80028870(Rect8 *, s32, s32, s32);
extern void func_800286EC(s32);
extern void StageClock_Start_8005DD48(void);
extern void Room_RestoreStateOnEnter_800973C0(s32);
extern void Sound_StopAndUnload_800870A8(s32);
extern s32 Sound_RoomSwapsBGM_80086FD8(s32, s32);
extern void Sound_StartBGM_80087534(void);
extern void Sound_PlaySE_800878D0(s32);
extern void Transition_ArrivalInit_80095000(void);
extern void Transition_StageStartInit_80095028(void);
extern void Save_SetProgressByte_80096440(s32, s32);
extern void Level_StoreProgress_80096EEC(void);
extern void Sound_FadeOutBGM_800876E4(void);
extern void Camera_ExitLook_80048450(void);
extern void Camera_EndSlingshotAim_8004B530(void);
extern void Level_UpdateClearStatus_80097CDC(void);
extern void Save_StoreLevelStatus_80096718(s32);
extern void Load_SeekRoom_800114D8(s32);
extern void Room_StoreStateOnExit_8009708C(s32);
extern s32 Load_StartsAtFirstFile_800115F4(s16, s16);
extern void Load_ReadCurrent_80011208(void);
extern void Gfx_WaitFlip_8005DEBC(void);
extern void StageClock_AddSeconds_8005DD74(s32);
extern void Transition_StageClearInit_8009551C(void);
extern void Transition_LeaveStageInit_8009554C(void);
extern void Cd_PlayXA_80011F6C(s32);
extern void Transition_LeaveStageEndInit_80095668(void);
extern void func_8013EA24(void);

// Starts a transition: stores `mode` as the exit reason D_800EC410_game+0x8134 and
// runs its setup. The in-game loop (Game_InGame_8005BF90) keeps running until
// the transition completes, then maps the reason to the next game mode.
// Reasons seen in PCSX-Redux or followed through the code (docs/game-modes.md):
//   1 enter a room, 3 playing, 7 leave to the level select (Time Station pad,
//   pause QUIT), 0x13 -> 0x14 -> 8 reached the stage exit/goal, 10 death
//   (takes a life; at 0 lives -> 9, game over), 0xB respawn, 0x18/0x19 stage
//   arrival, 16 monkey caught (+0x816E++), 0x1C pause Retry, 0x20 / 0x22 attract demo ended / interrupted.
// While the reason is 0x20 or 0x22 further requests are ignored.
s32 Game_Transition_8005D130(s32 mode, s32 room, s32 entrance) {
    Rect8 r;
    Game *g;
    s32 v;

    r = D_800A59C0_transitionClearRect;
    g = (Game *)((u8 *)&D_800EC410_game + 0x8000);
    if ((u8)D_800EC410_game.transitionReq.h == 0x20 || (u8)D_800EC410_game.transitionReq.h == 0x22) {
        return 0;
    }
    D_800EC410_game.transitionReq.h = mode;
    switch (mode & 0xFF) {
    case 1:
        D_800E3950_cd.exitPending = -1;
        D_800E3950_cd.loadPhase = 0;
        D_800E3950_cd.seekSector = -1;
        StageClock_Stop_8005DD58();
        D_800B02A2_clockHold = 0;
        D_800EC410_game.stageClock = 0;
        if (D_800EC410_game.room != 0x56) {
            Level_EnterRoom_80096794(room);
            Player_Init_8003274C();
        }
        Room_Enter_80031B80(room, entrance);
        D_800EC410_game.transitionKind = 1;
        D_800EC410_game.transitionTimer = 0x30;
        if (D_800EC410_game.stageKind == 3) {
            break;
        }
        if (D_800EC410_game.room == 0x4E) {
            break;
        }
        if (D_800EC410_game.room == 0x56) {
            break;
        }
        if (D_800EC410_game.level == 0x21) {
            break;
        }
        Player_SetMode_8007B3D4(0xC);
        break;
    case 2:
        func_80028870(&r, 0, 0, 0);
        func_800286EC(0);
        StageClock_Start_8005DD48();
        Room_RestoreStateOnEnter_800973C0(room);
        if (room == 0x35 || room == 0x18) {
            Sound_StopAndUnload_800870A8(2);
        }
        if (Sound_RoomSwapsBGM_80086FD8(room, D_800EC410_game.room)) {
            Sound_StopAndUnload_800870A8(3);
        }
        if ((u32)(room - 0x36) < 2 || room == 0x19 || room == 0x49) {
            Sound_StartBGM_80087534();
        }
        Room_Enter_80031B80(room, entrance);
        D_800EC410_game.transitionKind = 4;
        D_800EC410_game.transitionTimer = 0x18;
        Sound_PlaySE_800878D0(0x7B);
        break;
    case 13:
        StageClock_Start_8005DD48();
        D_800B02A2_clockHold = 0;
        Room_RestoreStateOnEnter_800973C0(room);
        if (room != 0x35 && room != 0x18 && room != 0x57 && room != 0x48) {
            Sound_StartBGM_80087534();
        }
        Player_Init_8003274C();
        Room_Enter_80031B80(room, entrance);
        D_800EC410_game.db[1].draw.isbg = 0;
        D_800EC410_game.db[0].draw.isbg = 0;
        D_800EC410_game.transitionKind = 1;
        D_800EC410_game.transitionTimer = 0x30;
        break;
    case 24:
        Transition_ArrivalInit_80095000();
        break;
    case 25:
        Transition_StageStartInit_80095028();
        break;
    case 27:
        Save_SetProgressByte_80096440(0xA, 5);
    case 7:
        Level_StoreProgress_80096EEC();
    case 21:
    case 23:
    case 28:
    case 30:
        if ((mode & 0xFF) != 0x1B) {
            Player_SetMode_8007B3D4(0xD);
            D_800EC410_game.freezeFlags = 6;
        } else {
            Player_SetMode_8007B3D4(0xB);
        }
    case 26:
    case 31:
    case 32:
    case 34:
        Sound_FadeOutBGM_800876E4();
        D_800EC410_game.transitionKind = 2;
        D_800EC410_game.transitionTimer = 0;
        Camera_ExitLook_80048450();
        Camera_EndSlingshotAim_8004B530();
        if ((mode & 0xFF) == 0x20 || (mode & 0xFF) == 0x22) {
            Player_SetMode_8007B3D4(0xB);
        }
        break;
    case 29:
        Level_UpdateClearStatus_80097CDC();
        Save_StoreLevelStatus_80096718(D_800EC410_game.level);
    case 22:
        D_800EC410_game.freezeFlags = -1;
        D_800EC2A0_player.moveZ = 0;
        D_800EC2A0_player.moveY = 0;
        D_800EC2A0_player.moveX = 0;
        Sound_FadeOutBGM_800876E4();
        D_800EC410_game.transitionKind = 2;
        D_800EC410_game.transitionTimer = 0;
        break;
    case 9:
        Sound_FadeOutBGM_800876E4();
        if (++D_800EC410_game.gameOvers >= 0x100) {
            D_800EC410_game.gameOvers = 0xFF;
        }
    case 8:
        if (D_800EC410_game.level == 0x21) {
            Game_Transition_8005D130(0x20, D_800EC410_game.room, D_800EC410_game.entrance);
            break;
        }
        if ((mode & 0xFF) == 8) {
            Save_StoreLevelStatus_80096718(D_800EC410_game.level);
        }
        Level_StoreProgress_80096EEC();
        D_800EC410_game.transitionKind = 2;
        D_800EC410_game.transitionTimer = 0;
        break;
    case 3:
    case 12:
        D_800E3950_cd.exitPending = -1;
        D_800E3950_cd.seekSector = -1;
        break;
    case 4:
        D_800E3960_cdSeekSector = -1;
        Load_SeekRoom_800114D8(room);
        break;
    case 6:
        StageClock_Stop_8005DD58();
        Room_StoreStateOnExit_8009708C(room);
        if (Load_StartsAtFirstFile_800115F4(D_800EC410_game.room, room)) {
            Sound_StopAndUnload_800870A8(1);
        }
        Sound_PlaySE_800878D0(0x7B);
        Load_ReadCurrent_80011208();
        D_800EC410_game.transitionTimer = 0;
        if (D_800EC410_game.playerMode == 1) {
            D_800EC2A0_player.heldGadget = D_800EC2A0_player.prevGadget;
        }
        Gfx_WaitFlip_8005DEBC();
        D_800EC410_game.unk813E = 1;
        D_800EC410_game.savedBufIdx = D_800EC410_game.bufIdx;
        break;
    case 10:
        StageClock_Stop_8005DD58();
        if (D_800EC410_game.level == 0x21) {
            Game_Transition_8005D130(0x20, D_800EC410_game.room, D_800EC410_game.entrance);
            break;
        }
        if (D_800EC410_game.stageKind == 3) {
            Game_Transition_8005D130(0x1A, D_800EC410_game.room, D_800EC410_game.entrance);
            break;
        }
        if ((u16)(D_800EC410_game.level - 0x1F) >= 2 && D_800EC410_game.gameMode != 0x13) {
            D_800EC410_game.lives--;
        }
        if (D_800EC410_game.gameMode == 0x13) {
            StageClock_AddSeconds_8005DD74(0xA);
        }
        D_800EC410_game.db[1].draw.isbg = 1;
        D_800EC410_game.db[0].draw.isbg = 1;
        if (D_800EC410_game.lives == 0) {
            Game_Transition_8005D130(9, D_800EC410_game.room, D_800EC410_game.entrance);
            break;
        }
        D_800E3958_cdLoadPhase = 0;
        Game_Transition_8005D130(0xB, D_800EC410_game.room, D_800EC410_game.entrance);
        break;
    case 11:
        StageClock_Stop_8005DD58();
        D_800E3950_cd.exitPending = -1;
        D_800E3950_cd.loadPhase = 0;
        D_800E3950_cd.seekSector = -1;
        Room_StoreStateOnExit_8009708C(room);
        Sound_FadeOutBGM_800876E4();
        D_800EC388_playerCookies = 0;
        D_800EC410_game.transitionKind = 3;
        D_800EC410_game.transitionTimer = 0;
        Load_SeekRoom_800114D8(room);
        break;
    case 16:
        D_800EC410_game.monkeysCaught++;
        Player_SetMode_8007B3D4(8);
        break;
    case 17:
        Game_Transition_8005D130(3, D_800EC410_game.room, D_800EC410_game.entrance);
        break;
    case 18:
        StageClock_Stop_8005DD58();
        Level_UpdateClearStatus_80097CDC();
        Transition_StageClearInit_8009551C();
        break;
    case 19:
        Player_SetMode_8007B3D4(9);
        Transition_LeaveStageInit_8009554C();
        Cd_PlayXA_80011F6C(0x39);
        break;
    case 20:
        Transition_LeaveStageEndInit_80095668();
        break;
    case 33:
        func_8013EA24();
        D_800EC410_game.freezeFlags = 1;
        break;
    case 5:
    case 14:
    case 15:
        break;
    }
    return 0;
}
