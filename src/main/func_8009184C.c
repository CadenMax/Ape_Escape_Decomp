#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    u16 x, y, z;
} Vec16_3;

extern Game D_800EC410;
extern void Sound_PlaySEAt_80087AF8(s32, Vec16_3 *);

// Gimmick update paired with func_800917E4: once triggered (state 1) waits until the room object's link counter unk32 reaches unkC, then mode 1 and state 2; SE 0x9B at the start and the end except in level 6 / room 0x65.
s32 func_8009184C(SpawnEntry *arg0) {
    RoomObj *item;
    s16 state;

    item = &D_800EC410.roomObjs[arg0->roomObj];
    state = arg0->state;
    if (state == 1) {
        if (item->unk32 == state) {
            if ((D_800EC410.level != 6) && (D_800EC410.room != 0x65)) {
                Sound_PlaySEAt_80087AF8(0x9B, (Vec16_3 *) item);
            }
        }
        if (item->unk32 >= arg0->unkC) {
            item->flags = (item->flags & 0xFFF0) | 1;
            arg0->state = 2;
            if ((D_800EC410.level != 6) && (D_800EC410.room != 0x65)) {
                Sound_PlaySEAt_80087AF8(0x9B, (Vec16_3 *) item);
            }
        }
    }
    return 0;
}
