#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
} Actor;

extern Game D_800EC410;

extern s32 func_800879B8(s32, s32);
extern s32 Sound_StopSE_80088144(s32, s32);

s32 func_801413AC(Actor *arg0) {
    RoomObj *slot;
    s16 state;

    slot = &D_800EC410.roomObjs[arg0->unk4];
    state = arg0->unk2;
    if (state == 1) {
        if (slot->unk32 == state) {
            arg0->unk8 = func_800879B8(0, 0x7C);
        }
        if (slot->unk32 >= (arg0->unkC * 2) + 1) {
            slot->flags = (slot->flags & 0xFFF0) | 1;
            arg0->unk2 = 2;
            Sound_StopSE_80088144(0x7C, arg0->unk8);
        }
    }
    return 0;
}
