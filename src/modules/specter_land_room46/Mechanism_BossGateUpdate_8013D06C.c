#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern s32 D_800EC2C4_playerPosX;
extern u16 D_800E6A7E_zako0Status;
extern RoomModel *D_800B4E24_roomModels;

extern void Sound_SetBGMVolume_80086488(s32, s32);
extern void Cutscene_Request_8009B890(s32);
extern s32 Cutscene_IsActive_8009B880(void);
extern void SpecterLand_Room46Boss_StartFight_8013EEB8(void);
extern void Sound_StopAndUnload_800870A8(s32);

// Shows its object and plays cutscene 7 when Spike reaches x >= -0x1BF, then starts the boss when the cutscene ends (state 2 does the same without the cutscene); hides the object, calls Sound_StopAndUnload(2) and plays cutscene 8 when the boss sets D_800E6A7E_zako0Status = 1 (end of its death sequence).
s32 Mechanism_BossGateUpdate_8013D06C(Mechanism *e) {
    RoomObj *obj;

    switch (e->state) {
    case 0:
        if (D_800EC2C4_playerPosX >= -0x1BF) {
            e->state = 1;
            e->unk6 = 0;
            obj = &D_800EC410_game.roomObjs[e->roomObj];
            obj->flags &= 0x7FFF;

            if (e->unkC >= 0) {
                D_800B4E24_roomModels[e->unkC].areaMask = 0xFFFF;
            }

            Sound_SetBGMVolume_80086488(2, 0x28);
            Cutscene_Request_8009B890(7);
        }
        break;
    case 1:
        if (Cutscene_IsActive_8009B880() == 0) {
            Sound_SetBGMVolume_80086488(0, 0);
            e->state = 3;
            SpecterLand_Room46Boss_StartFight_8013EEB8();
        }
        break;
    case 2:
        if (D_800EC2C4_playerPosX >= -0x1BF) {
            e->state = 3;
            obj = &D_800EC410_game.roomObjs[e->roomObj];
            obj->flags &= 0x7FFF;

            if (e->unkC >= 0) {
                D_800B4E24_roomModels[e->unkC].areaMask = 0xFFFF;
            }

            SpecterLand_Room46Boss_StartFight_8013EEB8();
        }
        break;
    case 3:
        if (D_800E6A7E_zako0Status == 1) {
            e->state = 4;
            obj = &D_800EC410_game.roomObjs[e->roomObj];
            obj->flags |= 0x8000;

            if (e->unkC >= 0) {
                D_800B4E24_roomModels[e->unkC].areaMask = 0;
            }

            Sound_StopAndUnload_800870A8(2);
            Cutscene_Request_8009B890(8);
        }
        break;
    case 4:
        if (Cutscene_IsActive_8009B880() == 0) {
            e->state = 5;
        }
        break;
    case 5:
        break;
    }

    return 0;
}
