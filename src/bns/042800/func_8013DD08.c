#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s16 unkE;
} Actor;

extern Game D_800EC410;
extern void func_8008FD10(s16, Actor *);

s32 func_8013DD08(Actor *arg0) {
    RoomObj *e;
    u16 tmp;

    e = &D_800EC410.roomObjs[arg0->unk4];
    e->flags = (e->flags & 0xFFF0) | 1;
    if (arg0->unk8 == 0) {
        arg0->unk2 = 0;
        e->colFlags = 0;
        e->kind = e->kind & 0xF0FF;
    } else {
        tmp = e->kind & 0xF0FF;
        e->colFlags = arg0->unkA;
        e->kind = tmp;
        if (arg0->unkA & 0xE) {
            e->kind = tmp | 0x400;
        } else {
            e->kind = tmp | 0x500;
        }
        func_8008FD10(arg0->unkC, arg0);
        arg0->unk2 = 2;
    }
    arg0->unk6 = 0;
    return 0;
}
