#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Obj {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 state;
    /* 0x04 */ s16 index;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
} Obj;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, RoomObj *);

s32 Gimmick_SegmentLiftUpdate_8014164C(Obj *self) {
    RoomObj *obj;
    s16 idx;

    idx = self->index;
    obj = &D_800EC410_game.roomObjs[idx];

    switch (self->state) {
    case 0:
        if ((D_800EC2F8_playerFloorObj == idx) && (D_800EC410_game.playerMode == 6) && (self->unk6 == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            self->unk6 = 1;
            self->state = 1;
            self->unk12 = obj->x;
            self->unk14 = obj->y;
            self->unk16 = obj->z;
            self->unk8 = Sound_PlayLooped_800879B8(1, 0xB5);
        } else if ((D_800EC2F8_playerFloorObj < 0) && (self->unk6 != 0)) {
            self->unk6 = 0;
        }
        break;
    case 1:
        if (obj->unk32 >= ((self->unkC * 2) + 1)) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            self->state = 2;
            Sound_StopSE_80088144(0xB5, self->unk8);
            self->unk6 = (D_800EC2F8_playerFloorObj == self->index);
        } else {
            Sound_SetSEPosVolume_80087C0C(0xB5, self->unk8, 0x1000, obj);
        }
        break;
    case 2:
        if ((D_800EC2F8_playerFloorObj == idx) && (D_800EC410_game.playerMode == 6) && (self->unk6 == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            self->state = 3;
            self->unk6 = 1;
            self->unk12 = obj->x;
            self->unk14 = obj->y;
            self->unk16 = obj->z;
            self->unk8 = Sound_PlayLooped_800879B8(1, 0xB5);
        } else if ((D_800EC2F8_playerFloorObj < 0) && (self->unk6 != 0)) {
            self->unk6 = 0;
        }
        break;
    case 3:
        if (obj->unk32 == 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            self->state = 0;
            Sound_StopSE_80088144(0xB5, self->unk8);
            self->unk6 = (D_800EC2F8_playerFloorObj == self->index);
        } else {
            Sound_SetSEPosVolume_80087C0C(0xB5, self->unk8, 0x1000, obj);
        }
        break;
    }
    return 0;
}
