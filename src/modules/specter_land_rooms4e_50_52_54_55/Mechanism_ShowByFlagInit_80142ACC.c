#include "ctx.h"
#include "roommodel.h"

typedef struct Unk38 {
    u16 x;                              // 0x00 RoomObj.x
    u8 pad2[0xC];
    s16 model;                          // 0x0E RoomObj.model
    u8 pad10[8];
    u16 flags;                          // 0x18 RoomObj.flags
    u8 pad1A[0x1E];
} Unk38;

typedef struct Arg0 {
    u8 pad0[4];
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    u8 pad6[2];
    s16 mode;                           // 0 hidden unless the flag is 1, 1 hidden when the flag is set, else moved by shiftX when the flag is 1
    s16 shiftX;                         // x offset added to the object and its model when the flag is 1 (mode 2+)
} Arg0;

extern struct UnkBig {
    u8 pad0[0x812E];
    u16 room;                           // Game.room (0x812E)
    u8 pad8130[0xE4];
    Unk38 *roomObjs;                    // Game.roomObjs (0x8214)
} D_800EC410_game;

extern u16 D_800AFB04_poweredRideFlag;
extern RoomModel *D_800B4E24_roomModels;
extern s32 Save_ProgressByte_8009648C(s32);

// D_800AFB04_poweredRideFlag is set by Mechanism_PoweredRide in room 0x52. Story byte 13 == 5 is the same test the room 0x4E/0x4F/0x55 mechanisms use.
s32 Mechanism_ShowByFlagInit_80142ACC(Arg0 *self) {
    s16 flag;
    Unk38 *obj;

    if (D_800EC410_game.room == 0x50) {
        flag = D_800AFB04_poweredRideFlag;
    } else {
        flag = Save_ProgressByte_8009648C(13) == 5;
    }

    obj = &D_800EC410_game.roomObjs[self->roomObj];

    if (self->mode == 0) {
        if (flag != 1) {
            obj->flags |= 0x8000;

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0;
            }
        }

        return 0;
    } else if (self->mode == 1) {
        if (flag != 0) {
            obj->flags |= 0x8000;

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0;
            }
        }

        return 0;
    } else if (flag == 1) {
        if (self->shiftX != 0) {
            obj->x += (u16)self->shiftX;
            D_800B4E24_roomModels[obj->model].posX += (u16)self->shiftX;
        }
    }

    return 0;
}
