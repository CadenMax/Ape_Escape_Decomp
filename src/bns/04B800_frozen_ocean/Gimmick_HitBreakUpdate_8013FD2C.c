#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
    s16 unk0;
    s16 state;
    s16 unk4;
    s16 unk6;
    s16 list[6];
    s16 unk14;
    s16 unk16;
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

// Breaking it winds down the linked Gimmick_SpinBar entry (spawnEntries[unk14].unkA is the bar's speed) over 90 frames.
// Probably the machine of room 0x1D's letter (message 30, PAL .bin 0x2A7508 / 0x2A753D): "this machine is moving
// the Propeller", "destroy this hazardous thing". In room 0x1D this entry (4) has unk14 = 5, the SpinBar entry.
s32 Gimmick_HitBreakUpdate_8013FD2C(Ctrl *c) {
    RoomObj *obj;
    RoomObj *o2;
    s32 i;
    SpawnEntry *e;

    obj = &D_800EC410_game.roomObjs[c->unk4];
    switch (c->state) {
    case 0:
        if (obj->contact >= 0) {
            Camera_Shake_80048A20(0);
            if (c->unk16 < ++c->unk6) {
                obj->flags |= 0x8000;
                c->state = 1;
                c->unk6 = 0;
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
        if (++c->unk6 >= 0x5B) {
            c->state = 2;
            for (i = 1; i < 4; i++) {
                if (c->list[i] >= 0) {
                    o2 = &D_800EC410_game.roomObjs[c->list[i]];
                    o2->flags = (o2->flags & 0xFFF0) | 1;
                }
            }
            if (c->unk14 >= 0) {
                e = &D_800EC410_game.spawnEntries[c->unk14];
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
            if (c->unk14 >= 0) {
                e = &D_800EC410_game.spawnEntries[c->unk14];
                e->unkA = c->unk14 - c->unk14 * c->unk6 / 90;
            }
        }
        break;
    case 2:
        break;
    }
    return 0;
}
