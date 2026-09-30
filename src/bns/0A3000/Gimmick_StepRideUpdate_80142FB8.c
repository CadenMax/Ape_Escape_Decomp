#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Actor;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;

extern s32 Save_ProgressByte_8009648C(s32);
extern void Player_SetMode_8007B3D4(s32);

s32 Gimmick_StepRideUpdate_80142FB8(Actor *arg0) {
    s16 idx;
    s16 state;
    RoomObj *obj;

    if (Save_ProgressByte_8009648C(3) == 5) {
        return 0;
    }
    idx = arg0->unk4;
    state = arg0->unk2;
    obj = &D_800EC410_game.roomObjs[idx];
    switch (state) {
    case 0:
        if (D_800EC2F8_playerFloorObj == idx) {
            arg0->unk2 = 1;
            arg0->unk6 = 0;
            obj->flags = (obj->flags & 0xFFF0) | 2;
            Player_SetMode_8007B3D4(0xB);
            D_800EC410_game.freezeFlags = 0;
        }
        return 0;
    case 1:
        arg0->unk6 = arg0->unk6 + 1;
        if (arg0->unk6 >= arg0->unk8) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
        }
        return 0;
    }
    return 0;
}
