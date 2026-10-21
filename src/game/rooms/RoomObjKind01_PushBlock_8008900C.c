#include "ctx.h"
#include "player.h"
#include "roommodel.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

typedef struct Struct8008900C {
    s16 x;                              // RoomObj.x (include/roomobj.h:14)
    s16 y;                              // RoomObj.y (include/roomobj.h:15)
    s16 z;                              // RoomObj.z (include/roomobj.h:16)
    s16 sizeX;                          // RoomObj.sizeX (include/roomobj.h:17)
    s16 sizeY;                          // RoomObj.sizeY (include/roomobj.h:18)
    s16 sizeZ;                          // RoomObj.sizeZ (include/roomobj.h:19)
    s16 phase;                          // RoomObj.phase (include/roomobj.h:20)
    s16 model;                          // RoomObj.model (include/roomobj.h:27)
    s16 shape;                          // RoomObj.shape (include/roomobj.h:28)
    s16 kind;                           // RoomObj.kind (include/roomobj.h:29)
    s16 colFlags;                       // RoomObj.colFlags (include/roomobj.h:30)
    s16 surface;                        // RoomObj.surface (include/roomobj.h:31)
    s16 flags;                          // RoomObj.flags (include/roomobj.h:32)
    s16 radius;                         // RoomObj.radius (include/roomobj.h:33)
    s16 unk1C;
    s16 contact;                        // RoomObj.contact (include/roomobj.h:42)
    s16 areaMask;                       // RoomObj.areaMask (include/roomobj.h:43)
    s16 unk22;
    s16 baseX;                          // RoomObj.baseX (include/roomobj.h:49)
    s16 baseY;                          // RoomObj.baseY (include/roomobj.h:50)
    s16 baseZ;                          // RoomObj.baseZ (include/roomobj.h:51)
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 link;                           // RoomObj.link (include/roomobj.h:61)
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Struct8008900C;

extern RoomModel *D_800B4E24_roomModels;
extern s32 D_800B3448_pushBlockSeTimer;
extern Player D_800EC2A0_player;
extern struct StructEC410 {
    s8 pad0[0x812E];
    u16 room;                           // Game.room (game.h:97)
} D_800EC410_game;

extern void Sound_PlaySE_800878D0(s32);
extern void RoomObj_MoveRiders_8008AB4C(Struct8008900C *, Vec3s16 *, s16);
extern s16 RoomObj_AreaMask_80088ACC(Struct8008900C *);
extern s32 RoomObj_ProbeGround_8008B484(Struct8008900C *, s16, s16, s16 *);

// D_800B3404_roomObjHandlers[1], the kind-1 push block: falls with gravity (+0x10 per frame) to RoomObj_ProbeGround, sliding on by last frame's move (unk34/unk36) while the ground there is lower; while player stateFlags & 0xF0 == 0x70 and unk32 >= 0 it moves by the player's moveX/moveZ instead, halving the step until clear, with SE 0xAE (room 0xB) or 0xB1 (rooms 0xF, 0x65) at most every 0x18 frames. Below y 0xC00 it hides its model and switches to mode 1.
s32 RoomObjKind01_PushBlock_8008900C(Struct8008900C *obj, s16 id) {
    Vec3s16 move;
    s16 groundY;
    s16 aheadY;
    s16 dx;
    s16 dz;
    s16 t;

    move.z = 0;
    move.y = 0;
    move.x = 0;

    if (obj->y >= 0xC01) {
        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].areaMask = 0;
        }

        obj->flags = (obj->flags & 0x8000) | 1;
        return 0;
    }

    if (D_800B3448_pushBlockSeTimer > 0) {
        D_800B3448_pushBlockSeTimer--;
    }

    if (obj->unk32 < 0 || (D_800EC2A0_player.stateFlags & 0xF0) != 0x70) {
        RoomObj_ProbeGround_8008B484(obj, 0, 0, &groundY);

        if ((obj->unk34 != 0 || obj->unk36 != 0) &&
            (RoomObj_ProbeGround_8008B484(obj, obj->unk34, obj->unk36, &aheadY), groundY < aheadY)) {
            move.x = obj->unk34;
            groundY = aheadY;
            move.z = obj->unk36;
        } else {
            move.z = 0;
            move.x = 0;
        }

        t = obj->unk1C + 0x10;
        obj->unk1C = t;
        move.y = t;
        if (obj->y + t > groundY) {
            move.y = groundY - obj->y;
            if (move.y == 0) {
                move.z = 0;
                move.x = 0;
            }

            obj->unk1C = 0;
        }
    } else {
        move.x = D_800EC2A0_player.moveX;
        move.z = D_800EC2A0_player.moveZ;
        while (RoomObj_ProbeGround_8008B484(obj, move.x, move.z, &groundY) != 0) {
            dx = move.x / 2;
            dz = move.z / 2;
            if (dx == 0 && dz == 0) {
                move.z = 0;
                move.x = 0;
                break;
            }

            move.x -= dx;
            move.z -= dz;
        }

        obj->unk1C = 0x20;
        move.y = 0x20;
        if (groundY < obj->y + 0x20) {
            move.y = groundY - obj->y;
            obj->unk1C = 0;
        }

        if (D_800B3448_pushBlockSeTimer == 0) {
            D_800B3448_pushBlockSeTimer = 0x18;

            if (D_800EC410_game.room == 0xB) {
                Sound_PlaySE_800878D0(0xAE);
            } else if (D_800EC410_game.room == 0xF || D_800EC410_game.room == 0x65) {
                Sound_PlaySE_800878D0(0xB1);
            }
        }
    }

    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posX += move.x;
        D_800B4E24_roomModels[obj->model].posY += move.y;
        D_800B4E24_roomModels[obj->model].posZ += move.z;
    }

    RoomObj_MoveRiders_8008AB4C(obj, &move, id);
    obj->x += move.x;
    obj->y += move.y;
    obj->z += move.z;
    obj->unk34 = move.x;
    obj->unk36 = move.z;
    obj->areaMask = RoomObj_AreaMask_80088ACC(obj);
    return 0;
}
