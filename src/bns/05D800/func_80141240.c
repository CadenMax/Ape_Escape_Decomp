#include "ctx.h"

typedef struct Entity {
    u8 unk00[0xE];
    s16 unkE;
    u8 unk10[8];
    u16 unk18;
    u8 unk1A[0x1E];
} Entity;

typedef struct Obj {
    u8 unk00[0x16];
    s16 unk16;
    u8 unk18[8];
} Obj;

typedef struct Sub {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Sub;

typedef struct Table {
    u8 unk0[0x8214];
    Entity *unk8214;
} Table;

extern Obj *D_800B4E24;
extern Table D_800EC410;

s32 func_80141240(Sub *arg0) {
    Entity *e;
    s16 idx;

    e = &D_800EC410.unk8214[arg0->unk4];
    if (arg0->unkA == 0) {
        arg0->unk2 = 0;
    } else {
        arg0->unk2 = 1;
        idx = e->unkE;
        if (idx >= 0) {
            D_800B4E24[idx].unk16 = 0;
        }
        e->unk18 |= 0x8000;
    }
    return 0;
}
