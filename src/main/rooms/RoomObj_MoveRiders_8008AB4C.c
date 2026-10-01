#include "ctx.h"
#include "player.h"
#include "rccar.h"

typedef struct Vec3s16 {
    s16 vx;
    s16 vy;
    s16 vz;
} Vec3s16;

typedef struct Struct8008A9FC {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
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
