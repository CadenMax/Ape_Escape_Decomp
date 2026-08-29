#include "ctx.h"

typedef struct Obj {
    u16 unk00;
    u16 unk02;
    u16 unk04;
    u16 unk06;
    u16 unk08;
    u16 unk0A;
    u16 unk0C;
    s16 unk0E;
    u8 pad10[0x14];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u8 pad2A[0xE];
} Obj;

typedef struct Obj2 {
    s16 unk00;
    s16 unk02;
    u8 pad04[0x14];
} Obj2;

typedef struct Obj3 {
    u8 pad00[0x12];
    u16 unk12;
    u8 pad14[0xC];
} Obj3;

typedef struct Arg {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    s16 unk08;
} Arg;

typedef struct Big {
    u8 pad0000[0x8214];
    Obj *unk8214;
    u8 pad8218[0x10];
    Obj2 *unk8228;
} Big;

extern Big D_800EC410;
extern Obj3 *D_800B4E24;

s32 func_8014146C(Arg *arg0) {
    Obj *obj;
    Obj2 *o2;

    obj = &D_800EC410.unk8214[arg0->unk04];
    obj->unk24 = obj->unk00;
    obj->unk26 = obj->unk02;
    obj->unk28 = obj->unk04;
    o2 = &D_800EC410.unk8228[arg0->unk08];
    if (o2->unk02 == 3) {
        arg0->unk02 = 2;
        if (obj->unk0E >= 0) {
            D_800B4E24[obj->unk0E].unk12 -= obj->unk08;
        }
        obj->unk02 -= obj->unk08;
    } else {
        arg0->unk02 = 0;
        arg0->unk06 = 0;
    }
    return 0;
}
