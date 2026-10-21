#include "ctx.h"
#include "player.h"
#include "rccar.h"

typedef struct {
    u8 pad0[0x10];
    u16 shape;                          // RoomObj.shape (include/roomobj.h:28)
} Struct8008AC90;

extern Player D_800EC2A0_player;
extern RCCar D_800F5AE0_rcCar;

extern void RoomObj_RotateRiderPos_8008ADF4(Struct8008AC90 *, SVECTOR *, SVECTOR *, s16 *);
extern void Camera_MoveCurrent_800476B0(s16, s16, s16);

s32 RoomObj_RotateRiders_8008AC90(Struct8008AC90 *obj, SVECTOR *center, s16 id) {
    SVECTOR rel;
    SVECTOR delta;
    SVECTOR prev;

    if ((obj->shape & 0xF000) != 0x3000) {
        return 0;
    }

    if (D_800EC2A0_player.floorObj == id) {
        rel.vx = D_800EC2A0_player.posX - center->vx;
        rel.vy = D_800EC2A0_player.posY - center->vy;
        rel.vz = D_800EC2A0_player.posZ - center->vz;
        prev.vx = D_800EC2A0_player.posX;
        prev.vy = D_800EC2A0_player.posY;
        prev.vz = D_800EC2A0_player.posZ;
        RoomObj_RotateRiderPos_8008ADF4(obj, center, &rel, (s16 *)&D_800EC2A0_player.posX);
        delta.vx = D_800EC2A0_player.posX - prev.vx;
        delta.vy = D_800EC2A0_player.posY - prev.vy;
        delta.vz = D_800EC2A0_player.posZ - prev.vz;
        Camera_MoveCurrent_800476B0(delta.vx, delta.vy, delta.vz);
    }

    if (D_800F5AE0_rcCar.floorObj != id) {
        return 0;
    }

    rel.vx = D_800F5AE0_rcCar.posX - center->vx;
    rel.vy = D_800F5AE0_rcCar.posY - center->vy;
    rel.vz = D_800F5AE0_rcCar.posZ - center->vz;
    RoomObj_RotateRiderPos_8008ADF4(obj, center, &rel, (s16 *)&D_800F5AE0_rcCar.posX);
    return 0;
}
