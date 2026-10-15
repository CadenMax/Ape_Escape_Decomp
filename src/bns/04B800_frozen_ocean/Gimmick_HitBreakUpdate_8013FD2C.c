#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 counter;                        // state 0: frames touched (RoomObj.contact >= 0; not reset when contact stops), breaks when it exceeds contactLimit; state 1: frames since breaking, state 2 at 0x5B
    s16 list[6];
    s16 targetEntry;                    // spawn entry whose unkA (Gimmick_SpinBar speed) this drives: each frame of state 1 it is set to targetEntry - targetEntry * counter / 90 (the formula uses this index itself as the start value), then 0 when broken
    s16 contactLimit;                   // frames touched needed: it breaks when counter exceeds this
} Ctrl;

extern Game D_800EC410_game;
typedef struct { s16 v; } S16w;
extern S16w D_800EC2F8_playerFloorObj;
extern RoomModel *D_800B4E24_roomModels;
extern u16 D_800AE9D0_rand1;

extern void Camera_Shake_80048A20(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void EventCam_Start_8004D3BC(s32);
extern void Effect_Break_8006AAC0(RoomObj *, s32, s32);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

// Breaking it winds down the linked Gimmick_SpinBar entry (gimmickEntries[targetEntry].unkA is the bar's speed) over 90 frames.
// In room 0x1D this entry (4) has targetEntry = 5, the SpinBar entry; there the machine's panels tumble apart and the
// bar's speed drops 10 -> 5 -> 4 -> 3 (seen in the running game). A letter's text at PAL .bin 0x2A7508 / 0x2A753D reads
// "this machine is moving the Propeller", "destroy this hazardous thing"; it is room 0x1D's letter, message 30 (seen in PCSX-Redux, in-game tests round 14).
s32 Gimmick_HitBreakUpdate_8013FD2C(Ctrl *c) {
    RoomObj *obj;
    RoomObj *o2;
    s32 i;
    SpawnEntry *e;

    obj = &D_800EC410_game.roomObjs[c->roomObj];
    switch (c->state) {
    case 0:
        if (obj->contact >= 0) {
            Camera_Shake_80048A20(0);
            if (c->contactLimit < ++c->counter) {
                obj->flags |= 0x8000;
                c->state = 1;
                c->counter = 0;
                Pad_Vibrate_8001418C(0, 1, 3);
                EventCam_Start_8004D3BC(0);
                D_800EC410_game.freezeFlags = 7;
                D_800EC2F8_playerFloorObj.v = -1;
                if (obj->model >= 0) {
                    D_800B4E24_roomModels[obj->model].areaMask = 0;
                    Effect_Break_8006AAC0(obj, obj->model, 1);
                }
            }
        } else if (D_800EC410_game.frame % 10 == 0) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            Sound_PlaySEAt_80087AF8(((D_800AE9D0_rand1 >> 8) & 3) + 0xB5, obj);
        }
        break;
    case 1:
        if (++c->counter >= 0x5B) {
            c->state = 2;
            for (i = 1; i < 4; i++) {
                if (c->list[i] >= 0) {
                    o2 = &D_800EC410_game.roomObjs[c->list[i]];
                    o2->flags = (o2->flags & 0xFFF0) | 1;
                }
            }
            if (c->targetEntry >= 0) {
                e = &D_800EC410_game.gimmickEntries[c->targetEntry];
                e->unkA = 0;
            }
        } else {
            for (i = 1; i < 4; i++) {
                if (c->list[i] >= 0) {
                    o2 = &D_800EC410_game.roomObjs[c->list[i]];
                    if (o2->unk2C > 0) {
                        o2->unk2C++;
                    } else {
                        o2->unk2C--;
                    }
                    if (i >= 3) {
                        o2->unk1C++;
                    }
                }
            }
            if (c->targetEntry >= 0) {
                e = &D_800EC410_game.gimmickEntries[c->targetEntry];
                e->unkA = c->targetEntry - c->targetEntry * c->counter / 90;
            }
        }
        break;
    case 2:
        break;
    }
    return 0;
}
