#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Cmd {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10[3];
    /* 0x16 */ s16 unk16;
} Cmd;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void Sound_StopSE_80088144(s32, s32);
extern s32 func_800879B8(s32, s32);
extern void func_80094C4C(s32, RoomObj *, s16 *);

s32 func_80143E54(Cmd *arg0) {
    RoomObj *ent;
    s16 mode;

    ent = &D_800EC410.roomObjs[arg0->unk4];
    mode = arg0->unk2;
    if (mode == 1) {
        goto case1;
    }
    if (mode < 2) {
        goto ret;
    }
    if (mode == 2) {
        goto case2;
    }
    goto ret;

case1:
    ent->y -= arg0->unkC;
    if (ent->y < ent->baseY + arg0->unkA) {
        ent->y = ent->baseY + arg0->unkA;
        if (arg0->unk16 >= 0) {
            Sound_PlaySEAt_80087AF8(0xC1, ent);
            Sound_StopSE_80088144(0xBF, arg0->unk16);
            arg0->unk16 = -1;
        }
        goto tail;
    }
    goto shared;

case2:
    ent->y += arg0->unkE;
    if (ent->baseY < ent->y) {
        ent->y = ent->baseY;
        if (arg0->unk16 >= 0) {
            Sound_PlaySEAt_80087AF8(0xC1, ent);
            Sound_StopSE_80088144(0xBF, arg0->unk16);
            arg0->unk16 = -1;
        }
        goto tail;
    }

shared:
    if (arg0->unk16 < 0) {
        arg0->unk16 = func_800879B8(0, 0xC1);
    }

tail:
    if (ent->model >= 0) {
        D_800B4E24[ent->model].posY = ent->y;
    }
    if (arg0->unk8 >= 0) {
        func_80094C4C(arg0->unk8, ent, arg0->unk10);
    }

ret:
    return 0;
}
