#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} Actor;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Sound_SetBGMVolume_80086488(s32, s32);
extern void func_8009B890(s32);
extern s32 Cutscene_IsActive_8009B880(void);
extern void Camera_DisableAllZones_8004BD2C(void);

s32 Gimmick_CountCutsceneUpdate_80141D94(Actor *arg0) {
    s32 state;
    s32 t1;
    s32 t2;
    s32 t3;
    SpawnEntry *a;
    RoomObj *b;

    if (D_800EC410_game.gameMode == 0x13) {
        return 0;
    }
    state = arg0->unk2;
    if (state != 4) {
        if (state < 5) {
            if (state >= 0) {
                a = &D_800EC410_game.spawnEntries[arg0->unk12];
                if (a->count >= arg0->unkE && D_800EC410_game.playerMode == 0) {
                    t1 = arg0->unk10;
                    arg0->unk2 = 4;
                    arg0->unk6 = 0;
                    if (t1 >= 0) {
                        a = &D_800EC410_game.spawnEntries[t1];
                        b = &D_800EC410_game.roomObjs[a->roomObj];
                        t2 = b->model;
                        b->flags |= 0x8000;
                        if (t2 >= 0) {
                            D_800B4E24_roomModels[t2].areaMask = 0;
                        }
                    }
                    t3 = arg0->unkC;
                    if (t3 >= 0) {
                        D_800B4E24_roomModels[t3].areaMask = 0;
                    }
                    Sound_SetBGMVolume_80086488(2, 0x28);
                    func_8009B890(5);
                }
            }
        }
    } else {
        if (Cutscene_IsActive_8009B880() == 0) {
            arg0->unk2 = 5;
            Camera_DisableAllZones_8004BD2C();
            Sound_SetBGMVolume_80086488(0, 0);
        }
    }
    return 0;
}
