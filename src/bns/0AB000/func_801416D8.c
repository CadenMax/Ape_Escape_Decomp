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
    u8 unk0[0x18];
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
extern s16 D_800EC2F8;
extern void Sound_PlaySEAt_80087AF8(s32, Obj *);

s32 func_801416D8(Actor *arg0) {
    Obj *obj;
    s16 state;
    s16 idx;
    s16 tmp;

    idx = arg0->index;
    state = arg0->state;
    obj = D_800EC410.ptr + idx;
    switch (state) {
    case 0:
        if (D_800EC2F8 == idx) {
            if (arg0->unk6 == 0) {
                obj->unk18 = (obj->unk18 & 0xFFF0) | 2;
                arg0->unk6 = 1;
                arg0->state = 3;
                Sound_PlaySEAt_80087AF8(0x9C, obj);
            }
        } else {
            arg0->unk6 = 0;
        }
        break;
    case 3:
        tmp = obj->unk32;
        if ((tmp == (arg0->unk10 * 2) + 1) || (tmp == (arg0->unk12 * 2) + 1)) {
            Sound_PlaySEAt_80087AF8(0x9C, obj);
        }
        if (obj->unk32 >= (arg0->unkE * 2) + 1) {
            obj->unk18 = (obj->unk18 & 0xFFF0) | 1;
            arg0->state = 0;
            Sound_PlaySEAt_80087AF8(0x9C, obj);
            arg0->unk6 = (D_800EC2F8 == arg0->index);
        }
        break;
    }
    return 0;
}
