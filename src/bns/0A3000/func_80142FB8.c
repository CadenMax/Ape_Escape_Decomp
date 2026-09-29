#include "ctx.h"

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Actor;

typedef struct Obj {
    u8 unk0[0x18];
    u16 unk18;
    u8 unk1A[0x1E];
} Obj;

typedef struct Blah {
    u8 unk0[0x8100];
    s32 unk8100;
    u8 unk8104[0x110];
    Obj *unk8214;
} Blah;

extern Blah D_800EC410;
extern s16 D_800EC2F8;

extern s32 Save_ProgressByte_8009648C(s32);
extern void func_8007B3D4(s32);

s32 func_80142FB8(Actor *arg0) {
    s16 idx;
    s16 state;
    Obj *obj;

    if (Save_ProgressByte_8009648C(3) == 5) {
        return 0;
    }
    idx = arg0->unk4;
    state = arg0->unk2;
    obj = &D_800EC410.unk8214[idx];
    switch (state) {
    case 0:
        if (D_800EC2F8 == idx) {
            arg0->unk2 = 1;
            arg0->unk6 = 0;
            obj->unk18 = (obj->unk18 & 0xFFF0) | 2;
            func_8007B3D4(0xB);
            D_800EC410.unk8100 = 0;
        }
        return 0;
    case 1:
        arg0->unk6 = arg0->unk6 + 1;
        if (arg0->unk6 >= arg0->unk8) {
            obj->unk18 = (obj->unk18 & 0xFFF0) | 1;
        }
        return 0;
    }
    return 0;
}
