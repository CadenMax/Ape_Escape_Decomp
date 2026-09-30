#include "ctx.h"
#include "player.h"
#include "rccar.h"

typedef struct {
    u8 pad0[0x10];
    u16 unk10;
} Struct8008AC90;

extern Player D_800EC2A0_player;
extern RCCar D_800F5AE0_rcCar;

extern void RoomObj_RotateRiderPos_8008ADF4(Struct8008AC90 *, SVECTOR *, SVECTOR *, s16 *);
extern void Camera_MoveCurrent_800476B0(s16, s16, s16);

s32 RoomObj_RotateRiders_8008AC90(Struct8008AC90 *arg0, SVECTOR *arg1, s16 arg2) {
    SVECTOR sp10;
    SVECTOR sp18;
    SVECTOR sp20;

    if ((arg0->unk10 & 0xF000) != 0x3000) {
        return 0;
    }
    if (D_800EC2A0_player.floorObj == arg2) {
        sp10.vx = D_800EC2A0_player.posX - arg1->vx;
        sp10.vy = D_800EC2A0_player.posY - arg1->vy;
        sp10.vz = D_800EC2A0_player.posZ - arg1->vz;
        sp20.vx = D_800EC2A0_player.posX;
        sp20.vy = D_800EC2A0_player.posY;
        sp20.vz = D_800EC2A0_player.posZ;
        RoomObj_RotateRiderPos_8008ADF4(arg0, arg1, &sp10, (s16 *)&D_800EC2A0_player.posX);
        sp18.vx = D_800EC2A0_player.posX - sp20.vx;
        sp18.vy = D_800EC2A0_player.posY - sp20.vy;
        sp18.vz = D_800EC2A0_player.posZ - sp20.vz;
        Camera_MoveCurrent_800476B0(sp18.vx, sp18.vy, sp18.vz);
    }
    if (D_800F5AE0_rcCar.floorObj != arg2) {
        return 0;
    }
    sp10.vx = D_800F5AE0_rcCar.posX - arg1->vx;
    sp10.vy = D_800F5AE0_rcCar.posY - arg1->vy;
    sp10.vz = D_800F5AE0_rcCar.posZ - arg1->vz;
    RoomObj_RotateRiderPos_8008ADF4(arg0, arg1, &sp10, (s16 *)&D_800F5AE0_rcCar.posX);
    return 0;
}
