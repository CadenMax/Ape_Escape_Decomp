#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u8 pad8[0xE];
    /* 0x16 */ s16 unk16;
} Arg0;

extern Game D_800EC410_game;
extern s32 TiltPanel_UpdateBox_80092404(Arg0 *, RoomObj *, s32, s32);

s32 Gimmick_TiltOnceInit_80140FF4(Arg0 *arg0) {
    RoomObj *e;
    s32 temp6;
    s32 temp8;

    e = D_800EC410_game.roomObjs + arg0->unk4;
    e->baseX = e->x;
    e->baseY = e->y;
    e->baseZ = e->z;
    temp6 = ((u16)e->sizeX);
    temp8 = ((u16)e->sizeY);
    e->unk32 = temp6;
    e->unk34 = temp8;
    e->unk36 = e->sizeZ;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk16 = 0;
    e->shape = TiltPanel_UpdateBox_80092404(arg0, e, temp6, temp8);
    return 0;
}
