#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    u16 x, y, z;
} Vec16_3;

typedef struct {
    char unk0[0x2];
    s16 unk2;
    s16 unk4;
    char unk6[0x6];
    s16 unkC;
} Arg8009184C;

extern Game D_800EC410;
extern void Sound_PlaySEAt_80087AF8(s32, Vec16_3 *);

s32 func_8009184C(Arg8009184C *arg0) {
    RoomObj *item;
    s16 state;

    item = &D_800EC410.roomObjs[arg0->unk4];
    state = arg0->unk2;
    if (state == 1) {
        if (item->unk32 == state) {
            if ((D_800EC410.level != 6) && (D_800EC410.room != 0x65)) {
                Sound_PlaySEAt_80087AF8(0x9B, (Vec16_3 *) item);
            }
        }
        if (item->unk32 >= arg0->unkC) {
            item->flags = (item->flags & 0xFFF0) | 1;
            arg0->unk2 = 2;
            if ((D_800EC410.level != 6) && (D_800EC410.room != 0x65)) {
                Sound_PlaySEAt_80087AF8(0x9B, (Vec16_3 *) item);
            }
        }
    }
    return 0;
}
