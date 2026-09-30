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
typedef struct { s16 v; } S16w;
extern S16w D_800EC2F8_playerFloorObj;
extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, void *);

s32 Gimmick_StepLiftUpdate_801446D4(Actor *self) {
    RoomObj *obj;
    s16 state;
    s16 idx;

    idx = self->index;
    state = self->state;
    obj = D_800EC410_game.roomObjs + idx;
    switch (state) {
    case 0:
        if (self->unk6 == 0 && D_800EC2F8_playerFloorObj.v == idx) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            self->unk6 = 1;
            self->state = 1;
            self->unkE = obj->x;
            self->unk10 = obj->y;
            self->unk12 = obj->z;
            self->unk8 = Sound_PlayLooped_800879B8(1, 0xAE);
        } else if (D_800EC2F8_playerFloorObj.v < 0 && self->unk6 != 0) {
            self->unk6 = 0;
        }
        break;
    case 1:
        if (obj->unk32 >= self->unkC * 2 + 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            self->state = 0;
            self->unk6 = (D_800EC2F8_playerFloorObj.v == self->index);
            Sound_StopSE_80088144(0xAE, self->unk8);
        } else {
            Sound_SetSEPosVolume_80087C0C(0xAE, self->unk8, 0x1000, obj);
        }
        break;
    }
    return 0;
}
