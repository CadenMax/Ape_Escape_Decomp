#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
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
} Arg0;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern RoomModel *D_800B4E24_roomModels;

extern void Camera_DisableAllZones_8004BD2C(void);
extern void EventCam_Start_8004D3BC(s32);

s32 Gimmick_PassCaptureUpdate_8013F584(Arg0 *arg0) {
    SpawnEntry *node;
    RoomObj *obj;
    s16 idx;
    s16 y;
    s32 dx;
    s32 dy;
    s32 dist;
    s16 r;

    switch (arg0->unk2) {
    case 0:
        idx = arg0->unkA;
        if (idx < 0) {
            break;
        }
        node = &D_800EC410_game.spawnEntries[idx];
        obj = &D_800EC410_game.roomObjs[node->roomObj];
        dx = obj->x - D_800EC2A0_player.posX;
        y = obj->z;
        dy = y - D_800EC2A0_player.posZ;
        dist = (dx * dx) + (dy * dy);
        if (arg0->unk6 == 0) {
            r = arg0->unk10;
            if (dist < (r * r)) {
                arg0->unk6 = 1;
            }
        } else {
            r = arg0->unk10;
            if ((r * r) < dist) {
                if (y < D_800EC2A0_player.posZ) {
                    node->state = 2;
                    if (obj->model >= 0) {
                        D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
                    }
                    arg0->unk2 = 1;
                }
                arg0->unk6 = 0;
            }
        }
        break;
    case 1:
        idx = arg0->unk8;
        if (idx < 0) {
            break;
        }
        node = &D_800EC410_game.spawnEntries[idx];
        if (node->unk6 == 0) {
            break;
        }
        if (D_800EC410_game.playerMode != 8) {
            break;
        }
        arg0->unk2 = 2;
        arg0->unk6 = 0;
        break;
    case 2:
        if (D_800EC410_game.playerMode != 0) {
            break;
        }
        idx = arg0->unkC;
        if (idx >= 0) {
            node = &D_800EC410_game.spawnEntries[idx];
            node->state = 1;
            obj = &D_800EC410_game.roomObjs[node->roomObj];
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }
            obj->flags = (obj->flags & 0xFFF0) | 2;
        }
        idx = arg0->unkE;
        if (idx >= 0) {
            node = &D_800EC410_game.spawnEntries[idx];
            node->state = 1;
            obj = &D_800EC410_game.roomObjs[node->roomObj];
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }
            obj->flags = (obj->flags & 0xFFF0) | 2;
        }
        idx = arg0->unkA;
        if (idx >= 0) {
            node = &D_800EC410_game.spawnEntries[idx];
            node->state = 5;
        }
        Camera_DisableAllZones_8004BD2C();
        arg0->unk2 = 3;
        if (D_800EC410_game.gameMode != 0x13) {
            EventCam_Start_8004D3BC(0);
            D_800EC410_game.freezeFlags = 7;
        }
        break;
    }
    return 0;
}
