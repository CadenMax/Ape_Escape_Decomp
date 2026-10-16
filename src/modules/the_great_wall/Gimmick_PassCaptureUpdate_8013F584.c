#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 unk4;
    s16 inside;                         // 1 while Spike is within radius of the pass entry's object
    s16 watchEntry;                     // spawn entry whose unk6 != 0 during a capture (playerMode 8) moves state 1 -> 2; already non-zero at init skips to state 3
    s16 passEntry;                      // spawn entry whose object Spike passes; set to state 2 when passed, 5 at the end
    s16 target;                         // first spawn entry started at the end (state 1, links running, model shown)
    s16 target2;                        // second spawn entry started at the end
    s16 radius;                         // distance from the pass object that counts as near
    s16 unk12;
} Arg0;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern RoomModel *D_800B4E24_roomModels;

extern void Camera_SetAllZonesPersistent_8004BD2C(void);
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

    switch (self->state) {
    case 0:
        idx = self->passEntry;
        if (idx < 0) {
            break;
        }
        entry = &D_800EC410_game.gimmickEntries[idx];
        obj = &D_800EC410_game.roomObjs[entry->roomObj];
        dx = obj->x - D_800EC2A0_player.posX;
        objZ = obj->z;
        dz = objZ - D_800EC2A0_player.posZ;
        dist = (dx * dx) + (dz * dz);
        if (self->inside == 0) {
            r = self->radius;
            if (dist < (r * r)) {
                self->inside = 1;
            }
        } else {
            r = self->radius;
            if ((r * r) < dist) {
                if (objZ < D_800EC2A0_player.posZ) {
                    entry->state = 2;
                    if (obj->model >= 0) {
                        D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
                    }
                    self->state = 1;
                }
                self->inside = 0;
            }
        }
        break;
    case 1:
        idx = self->watchEntry;
        if (idx < 0) {
            break;
        }
        entry = &D_800EC410_game.gimmickEntries[idx];
        if (entry->unk6 == 0) {
            break;
        }
        if (D_800EC410_game.playerMode != 8) {
            break;
        }
        self->state = 2;
        self->inside = 0;
        break;
    case 2:
        if (D_800EC410_game.playerMode != 0) {
            break;
        }
        idx = self->target;
        if (idx >= 0) {
            entry = &D_800EC410_game.gimmickEntries[idx];
            entry->state = 1;
            obj = &D_800EC410_game.roomObjs[entry->roomObj];
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }
            obj->flags = (obj->flags & 0xFFF0) | 2;
        }
        idx = self->target2;
        if (idx >= 0) {
            entry = &D_800EC410_game.gimmickEntries[idx];
            entry->state = 1;
            obj = &D_800EC410_game.roomObjs[entry->roomObj];
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }
            obj->flags = (obj->flags & 0xFFF0) | 2;
        }
        idx = self->passEntry;
        if (idx >= 0) {
            entry = &D_800EC410_game.gimmickEntries[idx];
            entry->state = 5;
        }
        Camera_SetAllZonesPersistent_8004BD2C();
        self->state = 3;
        if (D_800EC410_game.gameMode != 0x13) {
            EventCam_Start_8004D3BC(0);
            D_800EC410_game.freezeFlags = 7;
        }
        break;
    }
    return 0;
}
