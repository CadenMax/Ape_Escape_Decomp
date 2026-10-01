#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct {
    s16 x;                              // RoomObj.x
    s16 y;                              // RoomObj.y
    s16 z;                              // RoomObj.z
    u8 pad6[8];
    s16 model;                          // RoomObj.model
    s16 unk10;
} UnkA80091678;

typedef struct {
    u8 pad0[4];
    u16 roomObj;                        // SpawnEntry.roomObj
    u8 pad6[0x10];
    s16 fallSpeed;                      // 0x16 SpawnEntry.count slot; here the fall speed (+8 per frame, added to y, 0 on landing)
} UnkB80091678;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern s32 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

s32 Gimmick_FallToGround_80091678(UnkA80091678 *arg0, UnkB80091678 *arg1) {
    s32 groundY;
    s32 model;

    D_800EC410_game.floorIgnoreObj = arg1->roomObj;
    groundY = Ground_GetHeight_80043420(arg0->x, arg0->y + arg1->fallSpeed + 8, arg0->z);
    if (groundY < arg0->y + arg1->fallSpeed + 8) {
        arg1->fallSpeed = 0;
        model = arg0->model;
        arg0->y = groundY;
        if (model >= 0) {
            D_800B4E24_roomModels[model].posY = groundY;
        }
    } else {
        arg1->fallSpeed += 8;
        model = arg0->model;
        arg0->y += arg1->fallSpeed;
        if (model >= 0) {
            D_800B4E24_roomModels[model].posY += arg1->fallSpeed;
        }
    }
    return 0;
}
