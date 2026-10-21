#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state: 0 at start, 1 outward trip, 2 at the far end, 3 return trip
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 riderLatch;                     // set 1 when a trip starts, and a trip starts only while it is 0; cleared when the player stands on no room object; at the end of a trip set to whether he stands on it
    s16 endSE;                          // SE id played at the room object when a trip ends (-1 = none)
    s16 linked;                         // spawn entry started with the platform (-1 = none): Mechanism_StartLinked(linked, 1 or 3)
    s16 steps;                          // the outward trip ends when the room object's path step counter (unk32) reaches steps * 2 + 1
    s16 unk0E; // 0x0E
    s16 carryEntry;                     // spawn entry moved along with the platform (-1 = none), via Mechanism_CarryLinked
    s16 prevX;                          // the room object's position at the last carry step (CarryLinked's prevPos)
    s16 prevY;                          // see prevX
    s16 prevZ;                          // see prevX
} Ctrl;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;
extern void *D_80142320_platformLoopSE;

extern void Mechanism_CarryLinked_80094C4C(s32, RoomObj *, s16 *);
extern void Mechanism_StartLinked_8014173C(s32, s32);
extern void *Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void Sound_StopSE_80088144(s32, void *);
extern void Sound_SetSEPosVolume_80087C0C(s32, void *, s32, RoomObj *);

// Two-way path platform: each new step by Spike (D_800EC2F8_playerFloorObj = player.floorObj) sends it to the other end (state 0 -> 1 -> 2 -> 3 -> 0).
s32 Mechanism_RidePlatformUpdate_80141494(Ctrl *e) {
    s16 idx;
    RoomObj *obj;

    idx = e->roomObj;
    obj = &D_800EC410_game.roomObjs[idx];

    switch (e->state) {
    case 0:
        if ((D_800EC2F8_playerFloorObj == idx) && (e->riderLatch == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            e->riderLatch = 1;
            e->state = 1;
            e->prevX = obj->x;
            e->prevY = obj->y;
            e->prevZ = obj->z;

            if (e->linked >= 0) {
                Mechanism_StartLinked_8014173C(e->linked, 1);
            }

            D_80142320_platformLoopSE = Sound_PlayLooped_800879B8(0, 0xB3);
        } else if ((D_800EC2F8_playerFloorObj < 0) && (e->riderLatch != 0)) {
            e->riderLatch = 0;
        }
        break;
    case 1:
        if (e->carryEntry >= 0) {
            Mechanism_CarryLinked_80094C4C(e->carryEntry, obj, &e->prevX);
        }

        if (obj->unk32 >= ((e->steps * 2) + 1)) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            e->state = 2;

            if (e->endSE >= 0) {
                Sound_PlaySEAt_80087AF8(e->endSE, obj);
            }

            e->riderLatch = (D_800EC2F8_playerFloorObj == e->roomObj);
            Sound_StopSE_80088144(0xB3, D_80142320_platformLoopSE);
        } else {
            Sound_SetSEPosVolume_80087C0C(0xB3, D_80142320_platformLoopSE, 0x1000, obj);
        }
        break;
    case 2:
        if ((D_800EC2F8_playerFloorObj == idx) && (e->riderLatch == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            e->state = 3;
            e->riderLatch = 1;
            e->prevX = obj->x;
            e->prevY = obj->y;
            e->prevZ = obj->z;

            if (e->linked >= 0) {
                Mechanism_StartLinked_8014173C(e->linked, 3);
            }

            D_80142320_platformLoopSE = Sound_PlayLooped_800879B8(0, 0xB3);
        } else if ((D_800EC2F8_playerFloorObj < 0) && (e->riderLatch != 0)) {
            e->riderLatch = 0;
        }
        break;
    case 3:
        if (e->carryEntry >= 0) {
            Mechanism_CarryLinked_80094C4C(e->carryEntry, obj, &e->prevX);
        }

        if (obj->unk32 == 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            e->state = 0;

            if (e->endSE >= 0) {
                Sound_PlaySEAt_80087AF8(e->endSE, obj);
            }

            e->riderLatch = (D_800EC2F8_playerFloorObj == e->roomObj);
            Sound_StopSE_80088144(0xB3, D_80142320_platformLoopSE);
        } else {
            Sound_SetSEPosVolume_80087C0C(0xB3, D_80142320_platformLoopSE, 0x1000, obj);
        }
        break;
    }

    return 0;
}
