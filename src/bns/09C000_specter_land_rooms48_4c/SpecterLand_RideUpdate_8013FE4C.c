#include "ctx.h"
#include "ridecar.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"

typedef struct {
    u16 x, y, z;
    s16 rx, ry, rz;
    u8 padC[4];
} Node;

typedef struct {
    u16 x;                              // 0x00 RoomObj.x
    u16 y;                              // 0x02 RoomObj.y
    u16 z;                              // 0x04 RoomObj.z
    u8 pad6[2];
    s16 sizeY;                          // 0x08 RoomObj.sizeY
    u8 padA[4];
    s16 model;                          // 0x0E RoomObj.model (D_800B4E24_roomModels index)
    u8 pad10[0x10];
    s16 areaMask;                       // 0x20 RoomObj.areaMask
    s16 node;                           // 0x22 RoomObj.unk22, kind 13: current path node (index into Game.pathNodes), < 0 = none
    u8 pad24[0x12];
    s16 rideMode;                       // 0x36 RoomObj.unk36, kind 13: ride mode (0 ride, 1 falling, 2 fall step, 3 stopped, 4 runs empty)
} Obj;

extern Game D_800EC410_game;
extern RideCar D_800E7940_rideCar;
extern RoomModel *D_800B4E24_roomModels;
extern Player D_800EC2A0_player;
extern s16 D_801434CC_crashed;
extern s16 D_801434CE_crashPitch;
extern s16 D_801434D0_crashRoll;
extern s32 D_800E7958_rideCarPitch;

extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void func_80031380(MATRIX *, MATRIX *);
extern void func_80031490(MATRIX *, MATRIX *);
extern void Player_SetRootMatrix_80066E0C(MATRIX *, s32, s32, s32);
extern s16 RoomObj_AreaMask_80088ACC(Obj *);
extern void SpecterLand_RideStep_80140430(Obj *);
extern void SpecterLand_RideFall_801408CC(Obj *);
extern void SpecterLand_RideFallStep_80140988(Obj *);

// Kind-13 room object update (D_800B3404_roomObjHandlers[13]). unk22 = current path node, unk32 = node counter, unk36 = mode (0 ride, 1 fall + death, 2 fall, 3 stopped, 4 running empty). D_800E7940_rideCar: +0/+4/+8 x/z/y offset, +0xC/+0x10 drift, +0x14 vertical speed, +0x18 pitch, +0x1C on-branch flag, +0x20.. marker values.
s32 SpecterLand_RideUpdate_8013FE4C(Obj *o) {
    SVECTOR rot;
    MATRIX m1;
    MATRIX m2;
    Node *t;
    MATRIX *m;
    u16 x;
    u16 y;
    u16 z;

    if (o->node < 0) {
        return 0;
    }
    t = &((Node *)D_800EC410_game.pathNodes)[o->node];
    x = t->x + D_800E7940_rideCar.offX;
    y = t->y + D_800E7940_rideCar.offY;
    z = t->z + D_800E7940_rideCar.offZ;
    if (o->model >= 0) {
        D_800B4E24_roomModels[o->model].posX = x;
        D_800B4E24_roomModels[o->model].posY = y;
        D_800B4E24_roomModels[o->model].posZ = z;
        if ((*D_800B4E24_roomModels[o->model].model & 0xF) == 3) {
            if (o->rideMode != 4) {
                D_800EC2A0_player.posX = (s16)x;
                D_800EC2A0_player.posY = (s16)y;
                D_800EC2A0_player.posZ = (s16)z;
            }
            rot.vx = ((-t->rx / 100) << 12) / 360;
            rot.vy = ((-t->ry / 100) << 12) / 360;
            rot.vz = ((-t->rz / 100) << 12) / 360;
            m = (MATRIX *)D_800B4E24_roomModels[o->model].rotOrMtx;
            func_8002FCE0(&rot, m);
            rot.vx = 0;
            rot.vy = 0;
            rot.vz = 0;
            if (D_801434CC_crashed == 0) {
                if (D_800E7940_rideCar.velY != 0) {
                    rot.vz = ((D_800E7940_rideCar.velY * 30 / 128) << 12) / 360;
                }
                if (D_800E7940_rideCar.pitch != 0) {
                    rot.vx = D_800E7940_rideCar.pitch;
                }
            } else {
                rot.vz = (D_801434D0_crashRoll << 12) / 360;
                rot.vx = (D_801434CE_crashPitch << 12) / 360;
                D_801434D0_crashRoll += 30;
                D_801434CE_crashPitch += 10;
            }
            func_8002FCE0(&rot, &m1);
            func_80031380(m, &m1);
            m2.m[2][2] = 0x1000;
            m2.m[0][0] = 0x1000;
            m2.m[0][1] = 0;
            m2.m[2][0] = 0;
            m2.m[0][2] = 0;
            m2.m[1][0] = 0;
            m2.m[1][2] = 0;
            m2.m[2][1] = D_800E7958_rideCarPitch * 6;
            m2.m[1][1] = 0x1000 - abs(D_800E7958_rideCarPitch * 2);
            func_80031490(&m1, &m2);
            *m = m1;
            if (o->rideMode != 4) {
                Player_SetRootMatrix_80066E0C(m, 0, -o->sizeY, 0);
            }
        }
    }
    o->x = x;
    o->y = y;
    o->z = z;
    o->areaMask = RoomObj_AreaMask_80088ACC(o);
    switch (o->rideMode) {
    case 0:
    case 4:
        SpecterLand_RideStep_80140430(o);
        return 0;
    case 1:
        SpecterLand_RideFall_801408CC(o);
        return 0;
    case 2:
        SpecterLand_RideFallStep_80140988(o);
        break;
    case 3:
        break;
    }
    return 0;
}
