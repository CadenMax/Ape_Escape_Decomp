#include "ctx.h"

typedef struct Actor {
    s16 unk0;
    s16 state;
    s16 index;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} Actor;

typedef struct Obj {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 unk6[0x12];
    u16 unk18;
    u8 unk1A[0x18];
    s16 unk32;
    u8 unk34[4];
} Obj;

typedef struct Big {
    u8 pad[0x8214];
    Obj *ptr;
} Big;

extern Big D_800EC410;
typedef struct { s16 v; } S16w;
extern S16w D_800EC2F8;
extern s16 func_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void func_80087C0C(s32, s32, s32, void *);

s32 func_801446D4(Actor *arg0) {
    Obj *obj;
    s16 state;
    s16 idx;

    idx = arg0->index;
    state = arg0->state;
    obj = D_800EC410.ptr + idx;
    switch (state) {
    case 0:
        if (arg0->unk6 == 0 && D_800EC2F8.v == idx) {
            obj->unk18 = (obj->unk18 & 0xFFF0) | 2;
            arg0->unk6 = 1;
            arg0->state = 1;
            arg0->unkE = obj->unk0;
            arg0->unk10 = obj->unk2;
            arg0->unk12 = obj->unk4;
            arg0->unk8 = func_800879B8(1, 0xAE);
        } else if (D_800EC2F8.v < 0 && arg0->unk6 != 0) {
            arg0->unk6 = 0;
        }
        break;
    case 1:
        if (obj->unk32 >= arg0->unkC * 2 + 1) {
            obj->unk18 = (obj->unk18 & 0xFFF0) | 1;
            arg0->state = 0;
            arg0->unk6 = (D_800EC2F8.v == arg0->index);
            Sound_StopSE_80088144(0xAE, arg0->unk8);
        } else {
            func_80087C0C(0xAE, arg0->unk8, 0x1000, obj);
        }
        break;
    }
    return 0;
}
