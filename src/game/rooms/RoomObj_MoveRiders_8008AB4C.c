#include "ctx.h"
#include "player.h"
#include "rccar.h"

typedef struct Vec3s16 {
    s16 vx;
    s16 vy;
    s16 vz;
} Vec3s16;

typedef struct Struct8008A9FC {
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
} Struct8008A9FC;

extern Player D_800EC2A0_player;
extern RCCar D_800F5AE0_rcCar;

extern void Camera_MoveCurrent_800476B0(s16, s16, s16);
extern int abs(int);

s32 RoomObj_MoveRiders_8008AB4C(Struct8008A9FC *obj, Vec3s16 *delta, s16 id) {
    s16 x;

    x = delta->vx;
    if (abs(x) > 0x200) {
        return 0;
    }

    if (abs(delta->vy) > 0x400) {
        return 0;
    }

    if (abs(delta->vz) > 0x200) {
        return 0;
    }

    if (D_800EC2A0_player.floorObj == id) {
        D_800EC2A0_player.posX += x;
        D_800EC2A0_player.posY += delta->vy;
        D_800EC2A0_player.posZ += delta->vz;
        Camera_MoveCurrent_800476B0(delta->vx, delta->vy, delta->vz);
    }

    if (D_800F5AE0_rcCar.floorObj == id) {
        D_800F5AE0_rcCar.posX += delta->vx;
        D_800F5AE0_rcCar.posY += delta->vy;
        D_800F5AE0_rcCar.posZ += delta->vz;
    }

    return 0;
}
