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

s32 Gimmick_PassCaptureUpdate_8013F584(Arg0 *self) {
    SpawnEntry *entry;
    RoomObj *obj;
    s16 idx;
    s16 objZ;
    s32 dx;
    s32 dz;
    s32 dist;
    s16 r;

    switch (self->unk2) {
    case 0:
        idx = self->unkA;
        if (idx < 0) {
            break;
        }
        entry = &D_800EC410_game.spawnEntries[idx];
        obj = &D_800EC410_game.roomObjs[entry->roomObj];
        dx = obj->x - D_800EC2A0_player.posX;
        objZ = obj->z;
        dz = objZ - D_800EC2A0_player.posZ;
        dist = (dx * dx) + (dz * dz);
        if (self->unk6 == 0) {
            r = self->unk10;
            if (dist < (r * r)) {
                self->unk6 = 1;
            }
        } else {
            r = self->unk10;
            if ((r * r) < dist) {
                if (objZ < D_800EC2A0_player.posZ) {
                    entry->state = 2;
                    if (obj->model >= 0) {
                        D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
                    }
                    self->unk2 = 1;
                }
                self->unk6 = 0;
            }
        }
        break;
    case 1:
        idx = self->unk8;
        if (idx < 0) {
            break;
        }
        entry = &D_800EC410_game.spawnEntries[idx];
        if (entry->unk6 == 0) {
            break;
        }
        if (D_800EC410_game.playerMode != 8) {
            break;
        }
        self->unk2 = 2;
        self->unk6 = 0;
        break;
    case 2:
        if (D_800EC410_game.playerMode != 0) {
            break;
        }
        idx = self->unkC;
        if (idx >= 0) {
            entry = &D_800EC410_game.spawnEntries[idx];
            entry->state = 1;
            obj = &D_800EC410_game.roomObjs[entry->roomObj];
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }
            obj->flags = (obj->flags & 0xFFF0) | 2;
        }
        idx = self->unkE;
        if (idx >= 0) {
            entry = &D_800EC410_game.spawnEntries[idx];
            entry->state = 1;
            obj = &D_800EC410_game.roomObjs[entry->roomObj];
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }
            obj->flags = (obj->flags & 0xFFF0) | 2;
        }
        idx = self->unkA;
        if (idx >= 0) {
            entry = &D_800EC410_game.spawnEntries[idx];
            entry->state = 5;
        }
        Camera_DisableAllZones_8004BD2C();
        self->unk2 = 3;
        if (D_800EC410_game.gameMode != 0x13) {
            EventCam_Start_8004D3BC(0);
            D_800EC410_game.freezeFlags = 7;
        }
        break;
    }
    return 0;
}
