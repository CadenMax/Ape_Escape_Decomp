#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"
#include "rccar.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 padA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 pad12;
    s16 unk14;
    s16 unk16;
} Ctrl;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern Player D_800EC2A0_player;
extern RCCar D_800F5AE0_rcCar;
extern u16 D_800AE9D0_rand1;

extern void Sound_PlaySEAt_80087AF8(s32, void *);

// // Carries Spike and the RC car only while returning (state 2).
s32 Gimmick_DriftPlatformUpdate_80140F24(Ctrl *p) {
    RoomObj *e;
    RoomObj *f;
    SpawnEntry *u;
    s32 half;
    s32 v;
    s32 ox;
    s32 oz;

    e = &D_800EC410_game.roomObjs[p->unk4];
    switch (p->unk2) {
    case 0:
        p->unk6 += p->unkC;
        e->x = e->baseX - p->unk6;
        e->z = e->baseZ - (p->unk6 * p->unk14) / (e->baseX - p->unk10);
        if (e->model >= 0) {
            D_800B4E24_roomModels[e->model].posX = e->x;
            D_800B4E24_roomModels[e->model].posZ = e->z;
        }
        if (p->unk8 >= 0) {
            u = &D_800EC410_game.spawnEntries[p->unk8];
            f = &D_800EC410_game.roomObjs[u->roomObj];
            if (e->z + e->sizeZ > f->z - f->sizeZ && e->z - e->sizeZ < f->z + f->sizeZ &&
                e->x - f->x < e->sizeX + f->sizeX) {
                half = f->sizeZ / 2;
                if ((e->z - f->z < 0 ? -(e->z - f->z) : (e->z - f->z)) < half) {
                    p->unk14 = (e->baseZ - e->z) / ((e->baseX - f->x) / p->unkE);
                    p->unk16 = p->unkE;
                    p->unk2 = 1;
                } else {
                    p->unk16 = p->unkC;
                    if (e->z < f->z) {
                        p->unk14 = -p->unkC;
                    } else {
                        p->unk14 = p->unkC;
                    }
                    p->unk2 = 2;
                }
                Sound_PlaySEAt_80087AF8(0xB6, e);
                p->unk6 = 0;
                break;
            }
        }
        if (e->x < p->unk10) {
            p->unk6 = 0;
            v = ((((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) * 0x740) / 256);
            p->unk14 = v - 0x3A0;
            if (v - 0x3A0 < 0) {
                p->unk14 = v - 0x520;
            } else {
                p->unk14 = v - 0x220;
            }
            p->unk14 += 0x80;
            Sound_PlaySEAt_80087AF8(0xB5, &e->baseX);
        }
        break;
    case 1:
        if (++p->unk6 >= 0x1F) {
            p->unk2 = 2;
            p->unk6 = 0;
        }
        break;
    case 2:
        ox = e->x;
        oz = e->z;
        e->x += p->unk16;
        e->z += p->unk14;
        if (e->model >= 0) {
            D_800B4E24_roomModels[e->model].posX = e->x;
            D_800B4E24_roomModels[e->model].posZ = e->z;
        }
        if (D_800EC2A0_player.floorObj == p->unk4) {
            D_800EC2A0_player.posX += e->x - ox;
            D_800EC2A0_player.posZ += e->z - oz;
        }
        if (D_800F5AE0_rcCar.floorObj == p->unk4) {
            D_800F5AE0_rcCar.posX += e->x - ox;
            D_800F5AE0_rcCar.posZ += e->z - oz;
        }
        if (e->x > e->baseX) {
            p->unk6 = 0;
            v = ((((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) * 0x740) / 256);
            p->unk14 = v - 0x3A0;
            if (v - 0x3A0 < 0) {
                p->unk14 = v - 0x520;
            } else {
                p->unk14 = v - 0x220;
            }
            p->unk2 = 0;
            p->unk14 += 0x80;
            Sound_PlaySEAt_80087AF8(0xB5, &e->baseX);
        }
        break;
    }
    return 0;
}
