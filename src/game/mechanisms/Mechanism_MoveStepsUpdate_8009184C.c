#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    u16 x, y, z;
} Vec16_3;

extern Game D_800EC410_game;
extern void Sound_PlaySEAt_80087AF8(s32, Vec16_3 *);

// Mechanism update paired with Mechanism_MoveStepsInit_800917E4: once triggered (state 1) waits until the room object's path step counter unk32 reaches unkC, then mode 1 (stopped) and state 2; SE 0x9B at the first and last step except in level 6 / room 0x65.
s32 Mechanism_MoveStepsUpdate_8009184C(Mechanism *e) {
    RoomObj *obj;
    s16 state;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    state = e->state;
    if (state == 1) {
        if (obj->unk32 == state) {
            if ((D_800EC410_game.stage != 6) && (D_800EC410_game.room != 0x65)) {
                Sound_PlaySEAt_80087AF8(0x9B, (Vec16_3 *) obj);
            }
        }

        if (obj->unk32 >= e->unkC) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            e->state = 2;

            if ((D_800EC410_game.stage != 6) && (D_800EC410_game.room != 0x65)) {
                Sound_PlaySEAt_80087AF8(0x9B, (Vec16_3 *) obj);
            }
        }
    }

    return 0;
}
