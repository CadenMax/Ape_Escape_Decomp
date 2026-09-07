#include "ctx.h"

typedef struct Arg {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
} Arg;

typedef struct Entity {
    /* 0x00 */ u8 pad0[0xE];
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u8 pad1A[0x1E];
} Entity;

typedef struct Obj {
    /* 0x00 */ u8 pad0[0x16];
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u8 pad18[8];
} Obj;

typedef struct Blob {
    /* 0x0000 */ u8 pad0[0x8214];
    /* 0x8214 */ Entity *entities;
} Blob;

extern Blob D_800EC410;
extern Obj *D_800B4E24;

s32 func_8013F9C0(Arg *arg0) {
    Entity *e;
    Entity *e2;

    e = &D_800EC410.entities[arg0->unk4];
    if (arg0->unk8 == 0) {
        arg0->unk2 = 0;
        arg0->unk6 = 0;
    } else {
        arg0->unk2 = 1;
        if (e->unkE >= 0) {
            D_800B4E24[e->unkE].unk16 = 0;
        }
        e->unk18 |= 0x8000;
        if (arg0->unkA >= 0) {
            e2 = &D_800EC410.entities[arg0->unkA];
            e2->unk18 |= 0x8000;
            if (e2->unkE >= 0) {
                D_800B4E24[e2->unkE].unk16 = 0;
            }
        }
    }
    return 0;
}
