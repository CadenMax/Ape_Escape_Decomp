#include "ctx.h"
#include "game.h"

typedef struct RoomObj {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u8 pad6[0x20];
    /* 0x26 */ u16 unk26;
    /* 0x28 */ u8 pad28[0x10];
} Entry;

typedef struct Obj {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
} Obj;

extern Game D_800EC410;

s32 func_80143DE8(Obj *arg0) {
    Entry *e;

    e = &D_800EC410.roomObjs[arg0->unk4];
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk10 = e->unk0;
    arg0->unk12 = e->unk2;
    arg0->unk14 = e->unk4;
    arg0->unk16 = -1;
    e->unk26 = e->unk2;
    return 0;
}
