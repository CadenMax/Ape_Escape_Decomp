#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Obj {
    s16 type;                           // 0x00 Mechanism.type
    s16 state; // 0x02
    s16 index; // 0x04
    s16 riderLatch;                     // set 1 when a run starts; a run starts only while 0; cleared when the player floorObj < 0; at the end of a run = whether the player stands on it
    s16 loopSE;                         // Sound_PlayLooped handle for SE 0xB5
    s16 unkA; // 0x0A
    s16 steps;                          // run ends when the box's unk32 step counter reaches steps * 2 + 1
    s16 unkE; // 0x0E
    s16 unk10; // 0x10
    s16 unk12;                          // the box's x when a run starts; this handler only writes it (main's StepPlatform_Update_800944C0 passes the same slots to Mechanism_CarryLinked_80094C4C as the box's last position)
    s16 unk14;                          // the box's y when a run starts; this handler only writes it (main's StepPlatform_Update_800944C0 passes the same slots to Mechanism_CarryLinked_80094C4C as the box's last position)
    s16 unk16;                          // the box's z when a run starts; this handler only writes it (main's StepPlatform_Update_800944C0 passes the same slots to Mechanism_CarryLinked_80094C4C as the box's last position)
} Obj;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, RoomObj *);

s32 Mechanism_SegmentLiftUpdate_8014164C(Obj *self) {
    RoomObj *obj;
    s16 idx;

    idx = self->index;
    obj = &D_800EC410_game.roomObjs[idx];

    switch (self->state) {
    case 0:
        if ((D_800EC2F8_playerFloorObj == idx) && (D_800EC410_game.playerMode == 6) && (self->riderLatch == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            self->riderLatch = 1;
            self->state = 1;
            self->unk12 = obj->x;
            self->unk14 = obj->y;
            self->unk16 = obj->z;
            self->loopSE = Sound_PlayLooped_800879B8(1, 0xB5);
        } else if ((D_800EC2F8_playerFloorObj < 0) && (self->riderLatch != 0)) {
            self->riderLatch = 0;
        }
        break;
    case 1:
        if (obj->unk32 >= ((self->steps * 2) + 1)) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            self->state = 2;
            Sound_StopSE_80088144(0xB5, self->loopSE);
            self->riderLatch = (D_800EC2F8_playerFloorObj == self->index);
        } else {
            Sound_SetSEPosVolume_80087C0C(0xB5, self->loopSE, 0x1000, obj);
        }
        break;
    case 2:
        if ((D_800EC2F8_playerFloorObj == idx) && (D_800EC410_game.playerMode == 6) && (self->riderLatch == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            self->state = 3;
            self->riderLatch = 1;
            self->unk12 = obj->x;
            self->unk14 = obj->y;
            self->unk16 = obj->z;
            self->loopSE = Sound_PlayLooped_800879B8(1, 0xB5);
        } else if ((D_800EC2F8_playerFloorObj < 0) && (self->riderLatch != 0)) {
            self->riderLatch = 0;
        }
        break;
    case 3:
        if (obj->unk32 == 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            self->state = 0;
            Sound_StopSE_80088144(0xB5, self->loopSE);
            self->riderLatch = (D_800EC2F8_playerFloorObj == self->index);
        } else {
            Sound_SetSEPosVolume_80087C0C(0xB5, self->loopSE, 0x1000, obj);
        }
        break;
    }

    return 0;
}
