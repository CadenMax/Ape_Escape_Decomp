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
    u16 roomObj;                        // Mechanism.roomObj
    u8 pad6[0x10];
    s16 fallSpeed;                      // 0x16 Mechanism.unk16 slot; here the fall speed (+8 per frame, added to y, 0 on landing)
} UnkB80091678;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern s32 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

s32 Mechanism_FallToGround_80091678(UnkA80091678 *obj, UnkB80091678 *entry) {
    s32 groundY;
    s32 model;

    D_800EC410_game.floorIgnoreObj = entry->roomObj;
    groundY = Ground_GetHeight_80043420(obj->x, obj->y + entry->fallSpeed + 8, obj->z);
    if (groundY < obj->y + entry->fallSpeed + 8) {
        entry->fallSpeed = 0;
        model = obj->model;
        obj->y = groundY;

        if (model >= 0) {
            D_800B4E24_roomModels[model].posY = groundY;
        }
    } else {
        entry->fallSpeed += 8;
        model = obj->model;
        obj->y += entry->fallSpeed;

        if (model >= 0) {
            D_800B4E24_roomModels[model].posY += entry->fallSpeed;
        }
    }

    return 0;
}
