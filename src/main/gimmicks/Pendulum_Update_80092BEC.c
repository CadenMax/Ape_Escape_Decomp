#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state: swing direction 0/1
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 counter;                        // frame within the current swing
    s16 axis;                           // 0 swings about x, else about z
    s16 halfPeriod;                     // frames per swing
    s16 model;                          // room model swung (-1 = none)
    s16 angle;                          // full swing: the angle runs between -angle/2 and +angle/2
    s16 hitSize;                        // size of the hit box passed to Gimmick_HazardBox_80091E04 (mode 4 uses it as the sphere size)
    s16 hitOffsetY;                     // y offset of the hit sphere from the model position, rotated with the swing
} Struct92BEC;

typedef struct {
    s16 x;                              // hazard box centre x
    s16 y;                              // hazard box y
    s16 z;                              // hazard box z
    s16 sizeX;                          // hazard box sizeX
    s16 sizeY;                          // hazard box sizeY
    s16 sizeZ;                          // hazard box sizeZ
} Struct92BEC_Out;

extern Game D_800EC410_game;
extern s32 D_800EC2C8_playerPosY;
extern RoomModel *D_800B4E24_roomModels;

extern s32 func_8002FC40(s32);
extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void Sound_PlaySEAt_80087AF8(s32, Struct92BEC_Out *);
extern void Gimmick_HazardBox_80091E04(s16, Struct92BEC_Out *, s32);

s32 Pendulum_Update_80092BEC(Struct92BEC *p) {
    SVECTOR sv;
    SVECTOR ofs;
    MATRIX mtx;
    Struct92BEC_Out box;
    s32 angle;

    sv.vz = 0;
    sv.vy = 0;
    sv.vx = 0;

    switch (p->state) {
    case 0:
        p->counter++;
        if (p->halfPeriod < (s16) p->counter) {
            p->state = 1;
            p->counter = 0;
            angle = p->angle / 2;
        } else {
            angle = (-p->angle / 2) * func_8002FC40(((s16) p->counter << 11) / p->halfPeriod) / 4096;
        }
        break;
    case 1:
        p->counter++;
        if (p->halfPeriod < (s16) p->counter) {
            p->state = 0;
            p->counter = 0;
            angle = -p->angle / 2;
        } else {
            angle = (p->angle / 2) * func_8002FC40(((s16) p->counter << 11) / p->halfPeriod) / 4096;
        }
        break;
    }

    if (p->model >= 0) {
        if (p->axis == 0) {
            sv.vx = angle;
        } else {
            sv.vz = angle;
        }
        func_8002FCE0(&sv, &mtx);
        sv.vx = 0;
        sv.vy = p->hitOffsetY;
        sv.vz = 0;
        func_800300D0(&mtx, &sv, &ofs);
        box.x = D_800B4E24_roomModels[p->model].posX + ofs.vx;
        box.y = D_800B4E24_roomModels[p->model].posY + ofs.vy;
        box.z = D_800B4E24_roomModels[p->model].posZ + ofs.vz;
        box.sizeX = p->hitSize;
        box.sizeY = p->hitSize;
        box.sizeZ = p->hitSize;
        Gimmick_HazardBox_80091E04(4, &box, p->hitSize);
        *(MATRIX *)D_800B4E24_roomModels[p->model].rotOrMtx = mtx;
        if (p->counter == p->halfPeriod / 2) {
            if (D_800EC410_game.room == 0x3C) {
                if (D_800EC2C8_playerPosY < -0xB00) {
                    Sound_PlaySEAt_80087AF8(0xB4, &box);
                }
            } else if (D_800EC410_game.room == 0x17) {
                Sound_PlaySEAt_80087AF8(0xB2, &box);
            }
        }
    }
    return 0;
}
