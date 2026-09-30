#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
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
} Arg0;

extern Game D_800EC410_game;
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern s16 TiltPanel_UpdateBox_80092404(Arg0 *, RoomObj *);
extern void RoomModel_RotateByDir_80091CE4(s32, s32, s32);

s32 Gimmick_TriggeredTiltUpdate_801409D8(Arg0 *arg0) {
    RoomObj *e;
    s32 state;

    e = D_800EC410_game.roomObjs + arg0->unk4;
    state = arg0->unk2;
    if (state == 1) {
        goto state1;
    }
    if (state < 2) {
        goto done;
    }
    if (state == 3) {
        goto state3;
    }
    goto done;

state1:
    if (arg0->unk16 == arg0->unkE) {
        Sound_PlaySEAt_80087AF8(0xAF, e);
    }
    arg0->unk16 += arg0->unkE;
    if (arg0->unkA < arg0->unk16) {
        arg0->unk16 = arg0->unkA;
        arg0->unk2 = 3;
    }
    goto done;

state3:
    arg0->unk16 -= arg0->unk14;
    if (arg0->unk16 < 0) {
        arg0->unk16 = 0;
        arg0->unk2 = 0;
        arg0->unk6 = 0;
    }

done:
    e->shape = TiltPanel_UpdateBox_80092404(arg0, e);
    if (arg0->unkA / 2 < arg0->unk16) {
        e->colFlags = 0xE;
    } else {
        e->colFlags = 6;
    }
    if (arg0->unk8 == 1) {
        RoomModel_RotateByDir_80091CE4(3, arg0->unkC, arg0->unk16);
    } else {
        RoomModel_RotateByDir_80091CE4(2, arg0->unkC, arg0->unk16);
    }
    return 0;
}
