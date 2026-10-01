#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
    s16 unk0;
    s16 state;
    s16 index;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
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
        if (c->unk6 == 0 && D_800EC2F8_playerFloorObj == c->index) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            c->unk6 = 1;
            c->state = 2;
            e = &D_800EC410_game.spawnEntries[c->unkE];
            e->state = 2;
            obj = &D_800EC410_game.roomObjs[e->roomObj];
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }
            Sound_PlaySEAt_80087AF8(0x9C, obj);
        } else if (D_800EC2F8_playerFloorObj < 0 && c->unk6 != 0) {
            c->unk6 = 0;
        }
        break;
    case 2:
        if (obj->unk32 == ((c->unkC / 2) * 2 | 1)) {
            Sound_PlaySEAt_80087AF8(0x9C, obj);
        }
        if (obj->unk32 >= c->unkC * 2 + 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            e = &D_800EC410_game.spawnEntries[c->unkE];
            e->state = 5;
            c->state = 1;
            Sound_PlaySEAt_80087AF8(0x9C, obj);
            c->unk6 = (D_800EC2F8_playerFloorObj == c->index);
        }
        break;
    }
    return 0;
}
