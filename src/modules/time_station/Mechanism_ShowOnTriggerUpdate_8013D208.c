#include "ctx.h"
#include "game.h"
#include "roomobj.h"
#include "roommodel.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern u16 D_800AE9D0_rand1;

extern void Camera_Shake_80048A20(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Player_SetState_80064268(s32);
extern void Cd_PlayXA_80011F6C(s32);

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

// Once entry unkC reaches state 1: shows the object model, shakes the camera and the pad, then either (unk8 != 0)
// throws effect 0x103 with sound 0x7A every 5 frames for 20 frames, or (unk8 == 0) turns collision off and, over
// 40 frames, hides the model at frame 20 (Player_SetState 0x22 and XA 0xD / 0xF) and throws effect 0x102 with
// sounds 0x4D / 0x5F every 5 frames from there. Ends in state 3. In game (Time Station, room 0x5C) the shown models
// are the three panels above the door turning from red to cyan, with flashes and sparkles by the cages.
s32 Mechanism_ShowOnTriggerUpdate_8013D208(Mechanism *spawn) {
    RoomObj *obj;
    Mechanism *e;
    SVECTOR pos;
    s32 state;

    if (spawn->unkC < 0) {
        return 0;
    }

    obj = &D_800EC410_game.roomObjs[spawn->roomObj];
    e = &D_800EC410_game.mechanisms[spawn->unkC];

    switch (spawn->state) {
    case 0:
        state = e->state;
        if (state != 1) {
            break;
        }

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
        }

        Camera_Shake_80048A20(0);
        Pad_Vibrate_8001418C(0, 1, 3);
        pos.vx = obj->x;
        pos.vy = obj->y - 0x80;
        pos.vz = obj->z;

        if (spawn->unk8 == 0) {
            spawn->state = 2;
            spawn->unk6 = 0x28;
            obj->flags |= 0x8000;
            break;
        }

        spawn->state = state;
        spawn->unk6 = 0x14;
        Sound_PlaySE_800878D0(0x7A);
        Effect_Spawn_80069918(0x103, &pos);
        break;
    case 1:
        if (--spawn->unk6 < 0) {
            spawn->state = 3;
            break;
        }

        if (spawn->unk6 % 5 == 0) {
            pos.vx = obj->x - (((RND() >> 7) & 0xFE) - 0x80);
            pos.vy = obj->y - (((RND() >> 7) & 0xFE) + 0x80);
            pos.vz = obj->z - (((RND() >> 7) & 0xFE) - 0x80);
            Sound_PlaySE_800878D0(0x7A);
            Effect_Spawn_80069918(0x103, &pos);
        }
        break;
    case 2:
        if (--spawn->unk6 < 0) {
            spawn->state = 3;
            break;
        }

        if (spawn->unk6 % 5 == 0 && spawn->unk6 <= 20) {
            if (spawn->unk6 == 20) {
                D_800B4E24_roomModels[obj->model].areaMask = 0;
                Player_SetState_80064268(0x22);
                Cd_PlayXA_80011F6C((D_800EC410_game.frame & 1) ? 0xD : 0xF);
            }

            pos.vx = obj->x - (((RND() >> 7) & 0xFE) - 0x80);
            pos.vy = obj->y - (((RND() >> 7) & 0xFE) + 0x80);
            pos.vz = obj->z - (((RND() >> 7) & 0xFE) - 0x80);
            Effect_Spawn_80069918(0x102, &pos);
            Sound_PlaySE_800878D0(0x4D);
            Sound_PlaySE_800878D0(0x5F);
        }
        break;
    }

    return 0;
}
