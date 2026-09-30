#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Unk801408E4_Arg {
    /* 0x00 */ u8  unk0[0x4];
    /* 0x04 */ s16 unk4;
    /* 0x06 */ u8  unk6[0x8];
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
} Unk801408E4_Arg;

extern Game D_800EC410;

s32 func_801408E4(Unk801408E4_Arg *arg0) {
    RoomObj *entry;

    entry = &D_800EC410.roomObjs[arg0->unk4];
    arg0->unkE = entry->x;
    arg0->unk10 = entry->y;
    arg0->unk12 = entry->z;
    return 0;
}
