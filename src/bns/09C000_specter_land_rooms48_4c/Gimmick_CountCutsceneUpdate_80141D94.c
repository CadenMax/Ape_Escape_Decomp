#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 model;                          // D_800B4E24_roomModels index hidden when the cutscene starts
    s16 threshold;                      // count of the watched entry (watchEntry) that starts Cutscene_Request_8009B890(5)
    s16 hideEntry;                      // spawn entry whose room object is hidden when the cutscene starts
    s16 watchEntry;                     // spawn entry whose count is watched
} Actor;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Sound_SetBGMVolume_80086488(s32, s32);
extern void Cutscene_Request_8009B890(s32);
extern s32 Cutscene_IsActive_8009B880(void);
extern void Camera_SetAllZonesPersistent_8004BD2C(void);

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
    state = self->state;
    if (state != 4) {
        if (state < 5) {
            if (state >= 0) {
                e = &D_800EC410_game.gimmickEntries[self->watchEntry];
                if (e->unk16 >= self->threshold && D_800EC410_game.playerMode == 0) {
                    link = self->hideEntry;
                    self->state = 4;
                    self->unk6 = 0;
                    if (link >= 0) {
                        e = &D_800EC410_game.gimmickEntries[link];
                        obj = &D_800EC410_game.roomObjs[e->roomObj];
                        model = obj->model;
                        obj->flags |= 0x8000;
                        if (model >= 0) {
                            D_800B4E24_roomModels[model].areaMask = 0;
                        }
                    }
                    t3 = self->model;
                    if (t3 >= 0) {
                        D_800B4E24_roomModels[t3].areaMask = 0;
                    }
                    Sound_SetBGMVolume_80086488(2, 0x28);
                    Cutscene_Request_8009B890(5);
                }
            }
        }
    } else {
        if (Cutscene_IsActive_8009B880() == 0) {
            self->state = 5;
            Camera_SetAllZonesPersistent_8004BD2C();
            Sound_SetBGMVolume_80086488(0, 0);
        }
    }
    return 0;
}
