#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void Mechanism_Trigger_8008FD10(s32, Mechanism *);
extern void RoomModel_BindFromTable_80015CE8(RoomModel *, s32);
extern void func_8013D358(s32, s32, s32);
extern void Camera_Shake_80048A20(s32);
extern void Zako_TriggerGenerator_80052D0C(s32);
extern void EventCam_Start_8004D3BC(s32);

s32 Mechanism_Signal_8005B8A0(s32 cmd, s32 idx, s32 arg) {
    Mechanism *o;
    RoomObj *d;

    if (idx < 0)
        return -1;
    o = &D_800EC410_game.mechanisms[idx];
    d = &D_800EC410_game.roomObjs[o->roomObj];

    switch (cmd) {
    case 0:
        break;
    case 1:
        if (o->type == 0x2B) {
            if (o->state == 4) {
                o->state = 5;
                Sound_PlaySEAt_80087AF8(0xB0, d);
            }
        } else if (o->state == 0) {
            Mechanism_Trigger_8008FD10(o->unkC, o);
            o->state = 1;
            d->flags |= 0x8000;
            // cmd 1: unk10 is the mesh bound to the room object (RoomModel_BindFromTable_80015CE8), < 0 = no change
            Sound_PlaySEAt_80087AF8(0x75, d);

            if (o->unk10 >= 0 && d->model >= 0)
                RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[d->model], o->unk10);
        }
        break;
    case 2:
        if (o->state == 0) {
            o->state = 1;
            o->unk6 = o->unkA;

            if (D_800EC410_game.room == 0x29) {
                Sound_PlaySEAt_80087AF8(0xAC, d);
                func_8013D358(d->x, d->y, d->z);
            } else {
                Sound_PlaySEAt_80087AF8(0xAF, d);
            }

            Camera_Shake_80048A20(0);
            Zako_TriggerGenerator_80052D0C(1);
        }
        break;
    case 3:
    case 4:
        if (o->state == 4)
            o->state = 5;
        else if (o->state == 1)
            o->state = 2;
        break;
    case 7:
        o->state = 1;
        EventCam_Start_8004D3BC(0);
        D_800EC410_game.freezeFlags = 7;
        break;
    case 5:
        o->unk10 = 1;
        break;
    case 6:
        o->unkE = 1;
        break;
    case 11:
        if (o->state == 0)
            o->state = 1;
        break;
    case 9:
        if (arg == 0) {
    case 8:
            o->state = 1;
        } else if (arg == 1)
            o->state = 2;
        else if (arg == 2)
            o->state = 3;
        else if (arg == 3)
            o->state = 4;
        break;
    case 12:
    case 13:
    case 15:
        if (o->state == 4)
            o->state = 5;
        break;
    case 14:
        if (o->state == 0) {
            o->state = 1;
            o->unk6 = 0;
        }
        break;
    }

    return 0;
}
