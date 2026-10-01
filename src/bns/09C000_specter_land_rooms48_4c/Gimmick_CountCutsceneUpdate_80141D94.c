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

s32 Gimmick_CountCutsceneUpdate_80141D94(Actor *self) {
    s32 state;
    s32 link;
    s32 model;
    s32 t3;
    SpawnEntry *e;
    RoomObj *obj;

    if (D_800EC410_game.gameMode == 0x13) {
        return 0;
    }
    state = self->unk2;
    if (state != 4) {
        if (state < 5) {
            if (state >= 0) {
                e = &D_800EC410_game.spawnEntries[self->unk12];
                if (e->count >= self->unkE && D_800EC410_game.playerMode == 0) {
                    link = self->unk10;
                    self->unk2 = 4;
                    self->unk6 = 0;
                    if (link >= 0) {
                        e = &D_800EC410_game.spawnEntries[link];
                        obj = &D_800EC410_game.roomObjs[e->roomObj];
                        model = obj->model;
                        obj->flags |= 0x8000;
                        if (model >= 0) {
                            D_800B4E24_roomModels[model].areaMask = 0;
                        }
                    }
                    t3 = self->unkC;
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
            self->unk2 = 5;
            Camera_DisableAllZones_8004BD2C();
            Sound_SetBGMVolume_80086488(0, 0);
        }
    }
    return 0;
}
