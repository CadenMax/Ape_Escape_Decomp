#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 type;                           // Mechanism.type
    s16 state;
    s16 index;
    s16 riderLatch;                     // set 1 when a run starts; a run starts only while 0; cleared whenever Spike is not standing on it (state 0); at the end of a run = whether he stands on it
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 stopStep;                       // the run ends (flags mode 1, state 0, SE 0x9C) when RoomObj.unk32 reaches stopStep * 2 + 1
    s16 seStep1;                        // SE 0x9C also plays when RoomObj.unk32 equals seStep1 * 2 + 1 (state 3)
    s16 seStep2;                        // second step that plays SE 0x9C (see seStep1)
} Actor;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

s32 Mechanism_StepLiftUpdate_801416D8(Actor *self) {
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
            if (self->riderLatch == 0) {
                obj->flags = (obj->flags & 0xFFF0) | 2;
                self->riderLatch = 1;
                self->state = 3;
                Sound_PlaySEAt_80087AF8(0x9C, obj);
            }
        } else {
            self->riderLatch = 0;
        }
        break;
    case 3:
        frame = obj->unk32;
        if ((frame == (self->seStep1 * 2) + 1) || (frame == (self->seStep2 * 2) + 1)) {
            Sound_PlaySEAt_80087AF8(0x9C, obj);
        }

        if (obj->unk32 >= (self->stopStep * 2) + 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            self->state = 0;
            Sound_PlaySEAt_80087AF8(0x9C, obj);
            self->riderLatch = (D_800EC2F8_playerFloorObj == self->index);
        }
        break;
    }

    return 0;
}
