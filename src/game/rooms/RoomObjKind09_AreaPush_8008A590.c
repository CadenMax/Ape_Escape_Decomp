#include "ctx.h"
#include "player.h"
#include "game.h"
#include "rccar.h"

typedef struct Thing {
    s16 x;                              // RoomObj.x (include/roomobj.h:14)
    s16 y;                              // RoomObj.y (include/roomobj.h:15)
    s16 z;                              // RoomObj.z (include/roomobj.h:16)
    s16 sizeX;                          // RoomObj.sizeX (include/roomobj.h:17)
    s16 sizeY;                          // RoomObj.sizeY (include/roomobj.h:18)
    s16 sizeZ;                          // RoomObj.sizeZ (include/roomobj.h:19)
    s16 phase;                          // RoomObj.phase (include/roomobj.h:20)
    s16 model;                          // RoomObj.model (include/roomobj.h:27)
    s16 shape;                          // RoomObj.shape (include/roomobj.h:28)
    u16 kind;                           // RoomObj.kind (include/roomobj.h:29)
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
} Thing;

extern Player D_800EC2A0_player;
extern RCCar D_800F5AE0_rcCar;
extern Game D_800EC410_game;
extern void func_8013FC18(s16, s16);
extern void Camera_MoveCurrent_800476B0(s16, s16, s16);
extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern void Player_SetState_80064268(s32);

// D_800B3404_roomObjHandlers[9], the kind-9 area box: while Spike (or the RC car) is inside, moves him by (unk2A, unk2C, unk2E) * unk1C per frame; sub-kind 0x300 adds to his move vector instead (halved in stateFlags class 0x80; in room 0x1D it also calls func_8013FC18), 0x800 only calls the stage module's func_8013FC18, 0x100 moves him only in class 0xC0. The RC car is moved for every sub-kind except 0x300 and 0x800.
s32 RoomObjKind09_AreaPush_8008A590(Thing *a) {
    Player *p;
    RCCar *q;
    s16 dx, dy, dz;
    s16 kind;
    s16 off;

    dz = 0;
    dy = 0;
    dx = 0;
    kind = a->kind & 0xF00;

    if (a->unk2A != 0) {
        dx = a->unk2A * a->unk1C;
    }

    if (a->unk2C != 0) {
        dy = a->unk2C * a->unk1C;
    }

    if (a->unk2E != 0) {
        dz = a->unk2E * a->unk1C;
    }

    off = 0;

    if (kind == 0x300 && (D_800EC2A0_player.stateFlags & 0xF0) == 0x60) {
        off = D_800EC2A0_player.height;
    }

    p = &D_800EC2A0_player;
    if (p->posX >= a->x - a->sizeX && a->x + a->sizeX >= p->posX &&
        p->posZ >= a->z - a->sizeZ && a->z + a->sizeZ >= p->posZ &&
        p->posY + off >= a->y - a->sizeY && a->y >= p->posY + off) {
        switch (kind) {
        case 0x800:
            func_8013FC18(dx, dz);
            break;
        case 0x300:
            if (D_800EC410_game.room == 0x1D) {
                func_8013FC18(dx, dz);
            }

            if ((p->stateFlags & 0xF0) == 0x80) {
                p->moveX += dx / 2;
                p->moveY += dy / 2;
                p->moveZ += dz / 2;
            } else {
                p->moveX += dx;
                p->moveY += dy;
                p->moveZ += dz;
            }

            Camera_MoveCurrent_800476B0(dx, 0, dz);
            p = &D_800EC2A0_player;
            if ((p->stateFlags & 0xF0) == 0x60) {
                if (Ground_GetHeight_80043420(p->posX + p->moveX, p->posY + p->moveY, p->posZ + p->moveZ) > p->posY + p->moveY) {
                    Player_SetState_80064268(8);
                }
            }
            break;
        case 0x100:
            if ((p->stateFlags & 0xF0) != 0xC0) {
                break;
            }
        default:
            D_800EC2A0_player.posX += dx;
            D_800EC2A0_player.posY += dy;
            D_800EC2A0_player.posZ += dz;
            Camera_MoveCurrent_800476B0(dx, dy, dz);
            break;
        }
    }

    q = &D_800F5AE0_rcCar;
    if (q->active == 0) {
        return 0;
    }

    if (q->posX < a->x - a->sizeX || a->x + a->sizeX < q->posX ||
        q->posZ < a->z - a->sizeZ || a->z + a->sizeZ < q->posZ ||
        q->posY < a->y - a->sizeY || a->y < q->posY) {
        return 0;
    }

    if (kind != 0x300 && kind != 0x800) {
        q->posX += dx;
        q->posY += dy;
        q->posZ += dz;
    }

    return 0;
}
