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

s32 Gimmick_TriggeredTiltUpdate_801409D8(Arg0 *g) {
    RoomObj *obj;
    s32 state;

    obj = D_800EC410_game.roomObjs + g->unk4;
    state = g->unk2;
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
    if (g->unk16 == g->unkE) {
        Sound_PlaySEAt_80087AF8(0xAF, obj);
    }
    g->unk16 += g->unkE;
    if (g->unkA < g->unk16) {
        g->unk16 = g->unkA;
        g->unk2 = 3;
    }
    goto done;

state3:
    g->unk16 -= g->unk14;
    if (g->unk16 < 0) {
        g->unk16 = 0;
        g->unk2 = 0;
        g->unk6 = 0;
    }

done:
    obj->shape = TiltPanel_UpdateBox_80092404(g, obj);
    if (g->unkA / 2 < g->unk16) {
        obj->colFlags = 0xE;
    } else {
        obj->colFlags = 6;
    }
    if (g->unk8 == 1) {
        RoomModel_RotateByDir_80091CE4(3, g->unkC, g->unk16);
    } else {
        RoomModel_RotateByDir_80091CE4(2, g->unkC, g->unk16);
    }
    return 0;
}
