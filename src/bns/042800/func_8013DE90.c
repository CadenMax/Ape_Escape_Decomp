#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u16 unk10;
} Arg;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

extern s32 func_8008FD10(s32, Arg *);

s32 func_8013DE90(Arg *arg0) {
    RoomObj *sp;
    s32 idx;
    s32 idx2;

    sp = &D_800EC410.roomObjs[arg0->unk4];
    sp->flags = (sp->flags & 0xFFF0) | 1;
    if (arg0->unk8 == 0) {
        arg0->unk2 = 0;
        arg0->unk6 = 0;
        sp->colFlags = 1;
        sp->kind = (sp->kind & 0xF0FF) | 0x500;
    } else {
        arg0->unk2 = 2;
        func_8008FD10(arg0->unkC, arg0);
        idx = sp->model;
        if (idx >= 0) {
            D_800B4E24[idx].areaMask = 0;
        }
        sp->kind = sp->kind & 0xF0FF;
        idx2 = sp->model;
        sp->y = sp->y + arg0->unk10;
        if (idx2 >= 0) {
            D_800B4E24[idx2].posY = D_800B4E24[idx2].posY + arg0->unk10;
        }
        arg0->unk6 = 0;
    }
    return 0;
}
