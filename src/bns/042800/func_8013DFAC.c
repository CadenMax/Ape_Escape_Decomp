#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s16 unk10;
} Actor;

extern RoomModel *D_800B4E24;
extern Game D_800EC410;
extern Player D_800EC2A0_player;
extern void func_8008FD10(s16, Actor *);

s32 func_8013DFAC(Actor *arg0) {
    RoomObj *obj;
    s16 tmp;
    s32 idx;
    s32 idx2;

    obj = &D_800EC410.roomObjs[arg0->unk04];
    switch (arg0->unk02) {
    case 0:
        if (D_800EC2A0_player.posX >= obj->x - obj->sizeX &&
            obj->x + obj->sizeX >= D_800EC2A0_player.posX &&
            D_800EC2A0_player.posZ >= obj->z - obj->sizeZ &&
            obj->z + obj->sizeZ >= D_800EC2A0_player.posZ &&
            D_800EC2A0_player.posY >= obj->y - obj->sizeY &&
            obj->y >= D_800EC2A0_player.posY) {
            idx = obj->model;
            if (idx >= 0) {
                D_800B4E24[idx].areaMask = 0;
            }
        }
        break;
    case 1:
        if (arg0->unk06 >= arg0->unk0E) {
            func_8008FD10(arg0->unk0C, arg0);
        }
        tmp = (s16)(arg0->unk06 + 0x20);
        arg0->unk06 = tmp;
        if (arg0->unk10 < tmp) {
            arg0->unk02 = 2;
            idx = obj->model;
            if (idx >= 0) {
                D_800B4E24[idx].areaMask = 0;
            }
            obj->kind = obj->kind & 0xF0FF;
        } else {
            idx2 = obj->model;
            obj->y = (s16)(obj->y + 0x20);
            if (idx2 >= 0) {
                D_800B4E24[idx2].posY += 0x20;
            }
        }
        break;
    case 2:
        break;
    }
    return 0;
}
