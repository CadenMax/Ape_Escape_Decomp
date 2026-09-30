#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Task {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
} Task;

extern Game D_800EC410_game;
extern void Sound_PlaySE_800878D0(s32 arg0, Task *arg1);

s32 Gimmick_PathMoverUpdate_8013E4A8(Task *arg0) {
    RoomObj *ent;

    ent = D_800EC410_game.roomObjs + arg0->unk04;
    if (arg0->unk02 == 1) {
        if (ent->unk32 >= (s32)(arg0->unk0C * 2)) {
            ent->flags = (ent->flags & 0xFFF0) | 1;
            arg0->unk02 = 2;
        }
        if (ent->unk32 == (s32)(arg0->unk16 * 2)) {
            Sound_PlaySE_800878D0(0x2A, arg0);
        }
    }
    return 0;
}
