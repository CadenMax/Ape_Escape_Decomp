#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Task {
    s16 unk00; // 0x00
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk06; // 0x06
    s16 unk08; // 0x08
    s16 unk0A; // 0x0A
    s16 stopStep;                       // the box stops (mode 1, state 2) once RoomObj.unk32 (path step counter) reaches stopStep*2
    s16 unk0E; // 0x0E
    s16 unk10; // 0x10
    s16 unk12; // 0x12
    s16 unk14; // 0x14
    s16 seStep;                         // SE 0x2A plays when RoomObj.unk32 (path step counter) equals seStep*2
} Task;

extern Game D_800EC410_game;
extern void Sound_PlaySE_800878D0(s32 arg0, Task *arg1);

s32 Mechanism_PathMoverUpdate_8013E4A8(Task *e) {
    RoomObj *obj;

    obj = D_800EC410_game.roomObjs + e->roomObj;

    if (e->state == 1) {
        if (obj->unk32 >= (s32)(e->stopStep * 2)) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            e->state = 2;
        }

        if (obj->unk32 == (s32)(e->seStep * 2)) {
            Sound_PlaySE_800878D0(0x2A, e);
        }
    }

    return 0;
}
