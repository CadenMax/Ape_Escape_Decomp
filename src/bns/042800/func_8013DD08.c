#include "ctx.h"

typedef struct Ent {
    u8 unk0[0x12];
    u16 unk12;
    s16 unk14;
    s16 unk16;
    u16 unk18;
    u8 unk1A[0x1E];
} Ent;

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

typedef struct Blk {
    u8 pad[0x8214];
    Ent *unk8214;
} Blk;

extern Blk D_800EC410;
extern void func_8008FD10(s16, Actor *);

s32 func_8013DD08(Actor *arg0) {
    Ent *e;
    u16 tmp;

    e = &D_800EC410.unk8214[arg0->unk4];
    e->unk18 = (e->unk18 & 0xFFF0) | 1;
    if (arg0->unk8 == 0) {
        arg0->unk2 = 0;
        e->unk14 = 0;
        e->unk12 = e->unk12 & 0xF0FF;
    } else {
        tmp = e->unk12 & 0xF0FF;
        e->unk14 = arg0->unkA;
        e->unk12 = tmp;
        if (arg0->unkA & 0xE) {
            e->unk12 = tmp | 0x400;
        } else {
            e->unk12 = tmp | 0x500;
        }
        func_8008FD10(arg0->unkC, arg0);
        arg0->unk2 = 2;
    }
    arg0->unk6 = 0;
    return 0;
}
