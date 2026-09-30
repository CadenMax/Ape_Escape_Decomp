#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 state;
    s16 index;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} Actor;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

s32 Gimmick_StepLiftUpdate_801416D8(Actor *arg0) {
    RoomObj *obj;
    s16 state;
    s16 idx;
    s16 tmp;

    idx = arg0->index;
    state = arg0->state;
    obj = D_800EC410_game.roomObjs + idx;
    switch (state) {
    case 0:
        if (D_800EC2F8_playerFloorObj == idx) {
            if (arg0->unk6 == 0) {
                obj->flags = (obj->flags & 0xFFF0) | 2;
                arg0->unk6 = 1;
                arg0->state = 3;
                Sound_PlaySEAt_80087AF8(0x9C, obj);
            }
        } else {
            arg0->unk6 = 0;
        }
        break;
    case 3:
        tmp = obj->unk32;
        if ((tmp == (arg0->unk10 * 2) + 1) || (tmp == (arg0->unk12 * 2) + 1)) {
            Sound_PlaySEAt_80087AF8(0x9C, obj);
        }
        if (obj->unk32 >= (arg0->unkE * 2) + 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            arg0->state = 0;
            Sound_PlaySEAt_80087AF8(0x9C, obj);
            arg0->unk6 = (D_800EC2F8_playerFloorObj == arg0->index);
        }
        break;
    }
    return 0;
}
