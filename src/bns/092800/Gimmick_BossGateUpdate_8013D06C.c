#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern s32 D_800EC2C4_playerPosX;
extern u16 D_800E6A7E_zako0Status;
extern RoomModel *D_800B4E24_roomModels;

extern void Sound_SetBGMVolume_80086488(s32, s32);
extern void func_8009B890(s32);
extern s32 Cutscene_IsActive_8009B880(void);
extern void SpecterLand_BossStartFight_8013EEB8(void);
extern void Sound_StopAndUnload_800870A8(s32);

// Shows its object and plays cutscene 7 when Spike enters the arena (x >= -0x1BF), starts the boss, and hides it with cutscene 8 when the boss dies (D_800E6A7E_zako0Status == 1).
s32 Gimmick_BossGateUpdate_8013D06C(SpawnEntry *arg0) {
    RoomObj *ent;

    switch (arg0->state) {
    case 0:
        if (D_800EC2C4_playerPosX >= -0x1BF) {
            arg0->state = 1;
            arg0->unk6 = 0;
            ent = &D_800EC410_game.roomObjs[arg0->roomObj];
            ent->flags &= 0x7FFF;
            if (arg0->unkC >= 0) {
                D_800B4E24_roomModels[arg0->unkC].areaMask = 0xFFFF;
            }
            Sound_SetBGMVolume_80086488(2, 0x28);
            func_8009B890(7);
        }
        break;
    case 1:
        if (Cutscene_IsActive_8009B880() == 0) {
            Sound_SetBGMVolume_80086488(0, 0);
            arg0->state = 3;
            SpecterLand_BossStartFight_8013EEB8();
        }
        break;
    case 2:
        if (D_800EC2C4_playerPosX >= -0x1BF) {
            arg0->state = 3;
            ent = &D_800EC410_game.roomObjs[arg0->roomObj];
            ent->flags &= 0x7FFF;
            if (arg0->unkC >= 0) {
                D_800B4E24_roomModels[arg0->unkC].areaMask = 0xFFFF;
            }
            SpecterLand_BossStartFight_8013EEB8();
        }
        break;
    case 3:
        if (D_800E6A7E_zako0Status == 1) {
            arg0->state = 4;
            ent = &D_800EC410_game.roomObjs[arg0->roomObj];
            ent->flags |= 0x8000;
            if (arg0->unkC >= 0) {
                D_800B4E24_roomModels[arg0->unkC].areaMask = 0;
            }
            Sound_StopAndUnload_800870A8(2);
            func_8009B890(8);
        }
        break;
    case 4:
        if (Cutscene_IsActive_8009B880() == 0) {
            arg0->state = 5;
        }
        break;
    case 5:
        break;
    }
    return 0;
}
