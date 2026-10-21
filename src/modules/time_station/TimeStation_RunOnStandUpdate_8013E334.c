#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

// Standing on the object starts it along its path (flags mode 2), once; it stops (mode 1) once
// unk32 reaches unkC * 2 + 1 and plays sound unk8 there (none when negative). Listed in the tables of rooms 0x58 and 0x5B.
s32 TimeStation_RunOnStandUpdate_8013E334(Mechanism *spawn) {
    RoomObj *obj;
    s32 idx;

    idx = spawn->roomObj;
    obj = &D_800EC410_game.roomObjs[idx];

    switch (spawn->state) {
    case 0:
        if (D_800EC2F8_playerFloorObj == idx && spawn->unk6 == 0) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            spawn->state = 1;
            spawn->unk6 = 1;
        }
        break;
    case 1:
        if (obj->unk32 >= spawn->unkC * 2 + 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            spawn->state = 2;

            if (spawn->unk8 >= 0) {
                Sound_PlaySEAt_80087AF8(spawn->unk8, obj);
            }
        }
        break;
    case 2:
        break;
    }

    return 0;
}
