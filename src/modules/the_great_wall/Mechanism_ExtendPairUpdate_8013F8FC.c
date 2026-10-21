#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 unk6;                           // the target scale while extending (states 1/3 stop at it) and a countdown in states 5/6
    s16 arr[5];
    s16 step;                           // scale change per frame
    s16 unk14;                          // which model moves next (see Mechanism_ExtendPairInit_8013F8D4)
} Ctrl;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void GreatWall_ExtendPairHit_8013FC68(s32, s16 *, s32, s32);
extern void Matrix_FromScale_800147F0(SVECTOR *, s32);

s32 Mechanism_ExtendPairUpdate_8013F8FC(Ctrl *c) {
    SVECTOR v;
    RoomObj *obj;
    s32 k;

    obj = &D_800EC410_game.roomObjs[c->roomObj];
    D_800B4E24_roomModels[c->arr[1]].posX = obj->x;
    D_800B4E24_roomModels[c->arr[1]].posY = obj->y - obj->sizeY;
    D_800B4E24_roomModels[c->arr[1]].posZ = obj->z + obj->sizeX;
    D_800B4E24_roomModels[c->arr[2]].posX = obj->x;
    D_800B4E24_roomModels[c->arr[2]].posY = obj->y - obj->sizeY;
    D_800B4E24_roomModels[c->arr[2]].posZ = obj->z - obj->sizeX;

    switch (c->state) {
    case 0:
        c->unk6 = 0x2AA;
        c->step = 0x2A;
        c->state = c->unk14;
        break;
    case 1:
    case 3:
        k = (c->state == 1) ? 3 : 4;
        c->arr[k] += c->step;
        if (c->arr[k] >= c->unk6) {
            c->arr[k] = c->unk6;

            if (k == 3) {
                c->state = 2;
            } else {
                c->state = 4;
            }
        }
        break;
    case 2:
    case 4:
        k = (c->state == 2) ? 3 : 4;
        c->arr[k] -= c->step;
        if (c->arr[k] <= 0x100) {
            c->arr[k] = 0x100;

            if (c->unk6 == 0x2AA) {
                c->state = 5;
                c->unk6 = 0x14;
                c->unk14 = k;
            } else {
                c->state = 6;
                c->unk6 = 0x23;
                c->unk14 = (k == 3) ? 3 : 1;
            }
        }
        break;
    case 5:
        if (--c->unk6 < 0) {
            c->state = (c->unk14 == 3) ? 1 : 3;
            c->unk6 = 0x1000;
            c->step = 0x199;
            Sound_PlaySEAt_80087AF8(0xAD, obj);
        }
        break;
    case 6:
        if (--c->unk6 < 0) {
            c->state = 0;
            c->unk6 = 0;
        }
        break;
    }

    GreatWall_ExtendPairHit_8013FC68(c->unk6, &D_800B4E24_roomModels[c->arr[1]].posX, -1, c->arr[3]);
    GreatWall_ExtendPairHit_8013FC68(c->unk6, &D_800B4E24_roomModels[c->arr[2]].posX, 1, c->arr[4]);
    v.vy = 0x1000;
    v.vx = 0x1000;
    v.vz = c->arr[3];
    Matrix_FromScale_800147F0(&v, D_800B4E24_roomModels[c->arr[1]].rotOrMtx);
    v.vz = c->arr[4];
    Matrix_FromScale_800147F0(&v, D_800B4E24_roomModels[c->arr[2]].rotOrMtx);
    return 0;
}
