#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern Player D_800EC2A0_player;

extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Player_SetBounce_80066F94(void);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern void Player_SetPush_80066F4C(SVECTOR *, s32);
extern s32 rsin(s32);
extern void Matrix_FromScale_800147F0(SVECTOR *, s32);

s32 Bouncer_Update_80093A6C(Mechanism *e) {
    SVECTOR v;
    SVECTOR push;
    RoomObj *obj;
    Player *c;
    Player *c2;
    s32 dx;
    s32 dz;
    s32 r;
    s32 y;
    u16 room;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    // unk8 is the squash amount (0x300, halved after each wobble), unkA the wobble phase (+0x100 per frame) or animation frame; unk12 > 0 turns the side push off; state 3 steps the frame by unkE up to unk10 frames
    switch (e->state) {
    case 0:
        c = &D_800EC2A0_player;
        if (c->floorObj == e->roomObj) {
            if (e->unkC > 0) {
                e->state = 3;
            } else {
                e->state = 1;
            }

            e->unk8 = 0x300;
            e->unkA = 0;
            Pad_Vibrate_8001418C(0, 1, 5);
            room = D_800EC410_game.room;
            if (room == 7) {
                Sound_PlaySE_800878D0(0xB5);
            } else if (room == 0x51 || room == 0x52 || room == 0x54) {
                Sound_PlaySE_800878D0(0xB3);
            } else if (room == 0x32) {
                Sound_PlaySE_800878D0(0xB6);
            } else if (room == 0x47) {
                Sound_PlaySE_800878D0(0xAE);
            }

            Player_SetBounce_80066F94();
            break;
        }

        if (e->unk12 > 0) {
            break;
        }

        dx = obj->x - c->posX;
        dz = obj->z - c->posZ;
        r = obj->sizeX + c->radius + 0x20;
        if (dx * dx + dz * dz > r * r) {
            break;
        }

        y = obj->y;
        if (y < c->posY) {
            break;
        }

        if (c->posY < y - obj->sizeY) {
            break;
        }

        if (e->unkC > 0) {
            e->state = 3;
        } else {
            e->state = 2;
        }

        if (D_800EC410_game.room == 0x19) {
            Sound_PlaySE_800878D0(0xBB);
        }

        e->unk8 = 0x300;
        e->unkA = 0;
        Pad_Vibrate_8001418C(0, 1, 5);
        c2 = &D_800EC2A0_player;
        v.vx = c2->posX + c2->moveX - obj->x;
        v.vy = 0;
        v.vz = c2->posZ + c2->moveZ - obj->z;
        VectorNormalSS(&v, &v);
        push.vx = c2->moveX;
        push.vy = 0;
        push.vz = c2->moveZ;
        VectorNormalSS(&push, &push);
        push.vx += v.vx;
        push.vy = 0;
        push.vz += v.vz;
        VectorNormalSS(&push, &push);
        c2->dir.vx = push.vx;
        c2->dir.vz = push.vz;
        Player_SetPush_80066F4C(&push, 0x1E);
        break;
    case 1:
        v.vx = 0x1000;
        v.vy = 0x1000;
        v.vz = 0x1000;

        if (e->unk8 < 0x80) {
            e->state = 0;
        } else {
            v.vy = 0x1000 - e->unk8 * rsin(e->unkA) / 4096;
            e->unkA += 0x100;
            if (e->unkA > 0x1000) {
                e->unkA = 0;
                e->unk8 /= 2;
            }
        }

        if ((*D_800B4E24_roomModels[obj->model].model & 0xF) == 3) {
            Matrix_FromScale_800147F0(&v, D_800B4E24_roomModels[obj->model].rotOrMtx);
        }
        break;
    case 2:
        v.vx = 0x1000;
        v.vy = 0x1000;
        v.vz = 0x1000;

        if (e->unk8 < 0x80) {
            e->state = 0;
        } else {
            v.vx = 0x1000 - e->unk8 * rsin(e->unkA) / 4096;
            v.vz = 0x1000 - e->unk8 * rsin(e->unkA) / 4096;
            e->unkA += 0x100;
            if (e->unkA > 0x1000) {
                e->unkA = 0;
                e->unk8 /= 2;
            }
        }

        if ((*D_800B4E24_roomModels[obj->model].model & 0xF) == 3) {
            Matrix_FromScale_800147F0(&v, D_800B4E24_roomModels[obj->model].rotOrMtx);
        }
        break;
    case 3:
        e->unkA += e->unkE;
        if (e->unkA >= e->unk10 << 12) {
            e->unkA = 0;
            e->state = 0;
        }

        D_800B4E24_roomModels[obj->model].frame = e->unkA;
        break;
    }

    return 0;
}
