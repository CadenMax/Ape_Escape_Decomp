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
} Arg;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

extern s32 func_8008EC38(RoomObj *, s16, s16 *);
extern void func_8008EBC4(RoomObj *);

s32 func_8008F19C(Arg *arg0) {
    RoomObj *e;

    e = &D_800EC410.roomObjs[arg0->unk4];
    switch (arg0->unk2) {
    case 3:
        if (func_8008EC38(e, 1, &arg0->unkE) != 0) {
            arg0->unk2 = 5;
        }
        break;
    case 5:
        arg0->unk6 += 0x20;
        if (arg0->unk6 == 0x80) {
            func_8008EBC4(e);
        }
        if (arg0->unk6 > e->sizeY) {
            arg0->unk6 = e->sizeY;
            if (arg0->unk0 == 1) {
                arg0->unk2 = 0;
            } else {
                arg0->unk2 = 1;
            }
            if (e->model >= 0) {
                D_800B4E24[e->model].areaMask = 0;
            }
        } else {
            e->y -= 0x20;
            if (e->model >= 0) {
                D_800B4E24[e->model].posY -= 0x20;
            }
        }
        break;
    case 0:
        if (func_8008EC38(e, 1, &arg0->unkE) == 0) {
            arg0->unk2 = 2;
            if (e->model >= 0) {
                D_800B4E24[e->model].areaMask = 0xFFFF;
            }
        }
        break;
    case 2:
        arg0->unk6 -= 0x20;
        if (arg0->unk6 == (e->sizeY / 32 - 4) * 32) {
            func_8008EBC4(e);
        }
        if (arg0->unk6 < 0) {
            arg0->unk6 = 0;
            if (arg0->unk0 == 1) {
                arg0->unk2 = 3;
            } else {
                arg0->unk2 = 4;
            }
        } else {
            e->y += 0x20;
            if (e->model >= 0) {
                D_800B4E24[e->model].posY += 0x20;
            }
        }
        break;
    case 1:
    case 4:
        break;
    }
    return 0;
}
