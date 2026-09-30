#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Arg;

extern Game D_800EC410;
extern void func_8013D94C(RoomObj *);

s32 func_8013D620(Arg *arg0) {
    RoomObj *temp_s0;

    temp_s0 = &D_800EC410.roomObjs[arg0->unk4];
    temp_s0->flags = (u16) ((temp_s0->flags & 0xFFF0) | 1);
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    if (temp_s0->unk32 < ((arg0->unkA * 2) + 1)) {
        do {
            func_8013D94C(temp_s0);
        } while (temp_s0->unk32 < ((arg0->unkA * 2) + 1));
    }
    return 0;
}
