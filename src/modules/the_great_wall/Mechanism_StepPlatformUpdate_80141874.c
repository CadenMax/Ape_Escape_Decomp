#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 riderLatch;                     // set 1 when a run starts; a run starts only while 0; cleared when the player floorObj < 0; at the end of a run = whether the player stands on it
    s16 unk8; // 0x08
    s16 unkA; // 0x0A
    s16 steps;                          // run ends when the box's unk32 step counter reaches steps * 2 + 1
    s16 unkE; // 0x0E
    s16 unk10; // 0x10
    s16 unk12;                          // the box's x when a run starts; this handler only writes it (main's StepPlatform_Update_800944C0 passes the same slots to Mechanism_CarryLinked_80094C4C as the box's last position)
    s16 unk14;                          // the box's y when a run starts; this handler only writes it (main's StepPlatform_Update_800944C0 passes the same slots to Mechanism_CarryLinked_80094C4C as the box's last position)
    s16 unk16;                          // the box's z when a run starts; this handler only writes it (main's StepPlatform_Update_800944C0 passes the same slots to Mechanism_CarryLinked_80094C4C as the box's last position)
} Arg;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

s32 Mechanism_StepPlatformUpdate_80141874(Arg *self) {
    RoomObj *obj;
    s16 idx;

    idx = self->roomObj;
    obj = &D_800EC410_game.roomObjs[idx];

    switch (self->state) {
    case 0:
        if ((D_800EC2F8_playerFloorObj == idx) && (self->riderLatch == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            self->riderLatch = 1;
            self->state = 1;
            self->unk12 = obj->x;
            self->unk14 = obj->y;
            self->unk16 = obj->z;
            Sound_PlaySEAt_80087AF8(0x9C, obj);
            break;
        }

        if ((D_800EC2F8_playerFloorObj < 0) && (self->riderLatch != 0)) {
            self->riderLatch = 0;
        }
        break;
    case 1:
        if (obj->unk32 == 0xB5) {
            Sound_PlaySEAt_80087AF8(0x9C, obj);
        }

        if (obj->unk32 >= ((self->steps * 2) + 1)) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            self->state = 2;
            // shares case 3's latch update; a copy here compiles differently -- needed for the byte match
            goto block_24;
        }
        break;
    case 2:
        if ((D_800EC2F8_playerFloorObj == idx) && (self->riderLatch == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            self->state = 3;
            self->riderLatch = 1;
            self->unk12 = obj->x;
            self->unk14 = obj->y;
            self->unk16 = obj->z;
            break;
        }

        if ((D_800EC2F8_playerFloorObj < 0) && (self->riderLatch != 0)) {
            self->riderLatch = 0;
        }
        break;
    case 3:
        if (obj->unk32 == 0xDD) {
            Sound_PlaySEAt_80087AF8(0x9C, obj);
        }

        if (obj->unk32 == 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            self->state = 0;
            Sound_PlaySEAt_80087AF8(0x9C, obj);
block_24:
            self->riderLatch = (D_800EC2F8_playerFloorObj == self->roomObj);
        }
        break;
    }

    return 0;
}
