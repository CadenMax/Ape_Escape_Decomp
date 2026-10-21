#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"
#include "rccar.h"

typedef struct {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 bounceEntry;                    // spawn entry whose room object ends the drift: on overlap SE 0xB6 and the platform goes back (-1 = none)
    s16 padA;
    s16 speed;                          // x distance per frame while drifting, also the return speed after an off-centre hit
    s16 speedCentre;                    // return x speed after a centre hit
    s16 endX;                           // x at which the drift restarts (the bounce object's baseX, Init)
    s16 pad12;
    s16 moveZ;                          // state 0: z = baseZ - moveZ by the time x reaches endX (random each drift); after a hit: z step per frame (state 2 z += moveZ)
    s16 moveX;                          // x step per frame in state 2 (the Mechanism.unk16 slot)
} Ctrl;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern Player D_800EC2A0_player;
extern RCCar D_800F5AE0_rcCar;
extern u16 D_800AE9D0_rand1;

extern void Sound_PlaySEAt_80087AF8(s32, void *);

// Carries Spike and the RC car only while returning (state 2).
s32 Mechanism_DriftPlatformUpdate_80140F24(Ctrl *p) {
    RoomObj *e;
    RoomObj *f;
    Mechanism *u;
    s32 half;
    s32 v;
    s32 ox;
    s32 oz;

    e = &D_800EC410_game.roomObjs[p->roomObj];

    switch (p->state) {
    case 0:
        p->unk6 += p->speed;
        e->x = e->baseX - p->unk6;
        e->z = e->baseZ - (p->unk6 * p->moveZ) / (e->baseX - p->endX);

        if (e->model >= 0) {
            D_800B4E24_roomModels[e->model].posX = e->x;
            D_800B4E24_roomModels[e->model].posZ = e->z;
        }

        if (p->bounceEntry >= 0) {
            u = &D_800EC410_game.mechanisms[p->bounceEntry];
            f = &D_800EC410_game.roomObjs[u->roomObj];
            if (e->z + e->sizeZ > f->z - f->sizeZ && e->z - e->sizeZ < f->z + f->sizeZ &&
                e->x - f->x < e->sizeX + f->sizeX) {
                half = f->sizeZ / 2;
                if ((e->z - f->z < 0 ? -(e->z - f->z) : (e->z - f->z)) < half) {
                    p->moveZ = (e->baseZ - e->z) / ((e->baseX - f->x) / p->speedCentre);
                    p->moveX = p->speedCentre;
                    p->state = 1;
                } else {
                    p->moveX = p->speed;

                    if (e->z < f->z) {
                        p->moveZ = -p->speed;
                    } else {
                        p->moveZ = p->speed;
                    }

                    p->state = 2;
                }

                Sound_PlaySEAt_80087AF8(0xB6, e);
                p->unk6 = 0;
                break;
            }
        }

        if (e->x < p->endX) {
            p->unk6 = 0;
            v = ((((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) * 0x740) / 256);
            p->moveZ = v - 0x3A0;

            if (v - 0x3A0 < 0) {
                p->moveZ = v - 0x520;
            } else {
                p->moveZ = v - 0x220;
            }

            p->moveZ += 0x80;
            Sound_PlaySEAt_80087AF8(0xB5, &e->baseX);
        }
        break;
    case 1:
        if (++p->unk6 >= 0x1F) {
            p->state = 2;
            p->unk6 = 0;
        }
        break;
    case 2:
        ox = e->x;
        oz = e->z;
        e->x += p->moveX;
        e->z += p->moveZ;

        if (e->model >= 0) {
            D_800B4E24_roomModels[e->model].posX = e->x;
            D_800B4E24_roomModels[e->model].posZ = e->z;
        }

        if (D_800EC2A0_player.floorObj == p->roomObj) {
            D_800EC2A0_player.posX += e->x - ox;
            D_800EC2A0_player.posZ += e->z - oz;
        }

        if (D_800F5AE0_rcCar.floorObj == p->roomObj) {
            D_800F5AE0_rcCar.posX += e->x - ox;
            D_800F5AE0_rcCar.posZ += e->z - oz;
        }

        if (e->x > e->baseX) {
            p->unk6 = 0;
            v = ((((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) * 0x740) / 256);
            p->moveZ = v - 0x3A0;

            if (v - 0x3A0 < 0) {
                p->moveZ = v - 0x520;
            } else {
                p->moveZ = v - 0x220;
            }

            p->state = 0;
            p->moveZ += 0x80;
            Sound_PlaySEAt_80087AF8(0xB5, &e->baseX);
        }
        break;
    }

    return 0;
}
