#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;
    s16 index;
    s16 steppedOn;                      // 1 once the player has stood on it (playerFloorObj == the room object); cleared when he stands on no room object; a run starts only from 0
    s16 unk8;
    s16 unkA;
    s16 endStep;                        // the run stops when RoomObj.unk32 reaches endStep * 2 + 1 (SE 0x9C when the run starts, at the halfway step and when it stops)
    s16 targetEntry;                    // spawn entry whose state this sets: 2 when a run starts (its room object's model is shown), 5 when it ends
} Ctrl;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;
extern RoomModel *D_800B4E24_roomModels;
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

s32 Gimmick_StepPathLiftUpdate_8013D6D0(Ctrl *c) {
    RoomObj *obj = &D_800EC410_game.roomObjs[c->index];
    SpawnEntry *e;

    switch (c->state) {
    case 0:
        break;
    case 1:
        if (c->steppedOn == 0 && D_800EC2F8_playerFloorObj == c->index) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            c->steppedOn = 1;
            c->state = 2;
            e = &D_800EC410_game.gimmickEntries[c->targetEntry];
            e->state = 2;
            obj = &D_800EC410_game.roomObjs[e->roomObj];
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }
            Sound_PlaySEAt_80087AF8(0x9C, obj);
        } else if (D_800EC2F8_playerFloorObj < 0 && c->steppedOn != 0) {
            c->steppedOn = 0;
        }
        break;
    case 2:
        if (obj->unk32 == ((c->endStep / 2) * 2 | 1)) {
            Sound_PlaySEAt_80087AF8(0x9C, obj);
        }
        if (obj->unk32 >= c->endStep * 2 + 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            e = &D_800EC410_game.gimmickEntries[c->targetEntry];
            e->state = 5;
            c->state = 1;
            Sound_PlaySEAt_80087AF8(0x9C, obj);
            c->steppedOn = (D_800EC2F8_playerFloorObj == c->index);
        }
        break;
    }
    return 0;
}
