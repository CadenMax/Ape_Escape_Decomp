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

s32 Gimmick_StepLiftUpdate_801416D8(Actor *self) {
    RoomObj *obj;
    s16 state;
    s16 idx;
    s16 frame;

    idx = self->index;
    state = self->state;
    obj = D_800EC410_game.roomObjs + idx;
    switch (state) {
    case 0:
        if (D_800EC2F8_playerFloorObj == idx) {
            if (self->unk6 == 0) {
                obj->flags = (obj->flags & 0xFFF0) | 2;
                self->unk6 = 1;
                self->state = 3;
                Sound_PlaySEAt_80087AF8(0x9C, obj);
            }
        } else {
            self->unk6 = 0;
        }
        break;
    case 3:
        frame = obj->unk32;
        if ((frame == (self->unk10 * 2) + 1) || (frame == (self->unk12 * 2) + 1)) {
            Sound_PlaySEAt_80087AF8(0x9C, obj);
        }
        if (obj->unk32 >= (self->unkE * 2) + 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            self->state = 0;
            Sound_PlaySEAt_80087AF8(0x9C, obj);
            self->unk6 = (D_800EC2F8_playerFloorObj == self->index);
        }
        break;
    }
    return 0;
}
