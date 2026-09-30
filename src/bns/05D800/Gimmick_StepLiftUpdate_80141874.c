#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
} Arg;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

s32 Gimmick_StepLiftUpdate_80141874(Arg *self) {
    RoomObj *obj;
    s16 idx;

    idx = self->unk4;
    obj = &D_800EC410_game.roomObjs[idx];

    switch (self->unk2) {
    case 0:
        if ((D_800EC2F8_playerFloorObj == idx) && (self->unk6 == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            self->unk6 = 1;
            self->unk2 = 1;
            self->unk12 = obj->x;
            self->unk14 = obj->y;
            self->unk16 = obj->z;
            Sound_PlaySEAt_80087AF8(0x9C, obj);
            break;
        }
        goto block_17;
    case 1:
        if (obj->unk32 == 0xB5) {
            Sound_PlaySEAt_80087AF8(0x9C, obj);
        }
        if (obj->unk32 >= ((self->unkC * 2) + 1)) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            self->unk2 = 2;
            goto block_24;
        }
        break;
    case 2:
        if ((D_800EC2F8_playerFloorObj == idx) && (self->unk6 == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            self->unk2 = 3;
            self->unk6 = 1;
            self->unk12 = obj->x;
            self->unk14 = obj->y;
            self->unk16 = obj->z;
            break;
        }
block_17:
        if ((D_800EC2F8_playerFloorObj < 0) && (self->unk6 != 0)) {
            self->unk6 = 0;
        }
        break;
    case 3:
        if (obj->unk32 == 0xDD) {
            Sound_PlaySEAt_80087AF8(0x9C, obj);
        }
        if (obj->unk32 == 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            self->unk2 = 0;
            Sound_PlaySEAt_80087AF8(0x9C, obj);
block_24:
            self->unk6 = (D_800EC2F8_playerFloorObj == self->unk4);
        }
        break;
    }
    return 0;
}
