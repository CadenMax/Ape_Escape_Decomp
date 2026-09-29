#include "ctx.h"

typedef struct Obj {
    s16 x;
    s16 y;
    s16 z;
    s16 unk6;
    s16 unk8;
    u8 padA[0x38 - 0xA];
} Obj;

typedef struct Big {
    u8 pad[0x8214];
    Obj *objs;
} Big;

typedef struct Node {
    u8 pad0[0x10];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 pad18[4];
    s32 unk1C;
} Node;

typedef struct Ctrl {
    s16 unk0;
    s16 state;
    s16 unk4;
    s16 unk6;
    s16 arr[5];
    s16 unk12;
    s16 unk14;
} Ctrl;

extern Big D_800EC410;
extern Node *D_800B4E24;

extern void Sound_PlaySEAt_80087AF8(s32, Obj *);
extern void func_8013FC68(s32, s16 *, s32, s32);
extern void func_800147F0(SVECTOR *, s32);

s32 func_8013F8FC(Ctrl *c) {
    SVECTOR v;
    Obj *obj;
    s32 k;

    obj = &D_800EC410.objs[c->unk4];
    D_800B4E24[c->arr[1]].unk10 = obj->x;
    D_800B4E24[c->arr[1]].unk12 = obj->y - obj->unk8;
    D_800B4E24[c->arr[1]].unk14 = obj->z + obj->unk6;
    D_800B4E24[c->arr[2]].unk10 = obj->x;
    D_800B4E24[c->arr[2]].unk12 = obj->y - obj->unk8;
    D_800B4E24[c->arr[2]].unk14 = obj->z - obj->unk6;
    switch (c->state) {
    case 0:
        c->unk6 = 0x2AA;
        c->unk12 = 0x2A;
        c->state = c->unk14;
        break;
    case 1:
    case 3:
        k = (c->state == 1) ? 3 : 4;
        c->arr[k] += c->unk12;
        if (c->arr[k] >= c->unk6) {
            c->arr[k] = c->unk6;
            if (k == 3) {
                c->state = 2;
            } else {
                c->state = 4;
            }
        }
        break;
    case 2:
    case 4:
        k = (c->state == 2) ? 3 : 4;
        c->arr[k] -= c->unk12;
        if (c->arr[k] <= 0x100) {
            c->arr[k] = 0x100;
            if (c->unk6 == 0x2AA) {
                c->state = 5;
                c->unk6 = 0x14;
                c->unk14 = k;
            } else {
                c->state = 6;
                c->unk6 = 0x23;
                c->unk14 = (k == 3) ? 3 : 1;
            }
        }
        break;
    case 5:
        if (--c->unk6 < 0) {
            c->state = (c->unk14 == 3) ? 1 : 3;
            c->unk6 = 0x1000;
            c->unk12 = 0x199;
            Sound_PlaySEAt_80087AF8(0xAD, obj);
        }
        break;
    case 6:
        if (--c->unk6 < 0) {
            c->state = 0;
            c->unk6 = 0;
        }
        break;
    }
    func_8013FC68(c->unk6, &D_800B4E24[c->arr[1]].unk10, -1, c->arr[3]);
    func_8013FC68(c->unk6, &D_800B4E24[c->arr[2]].unk10, 1, c->arr[4]);
    v.vy = 0x1000;
    v.vx = 0x1000;
    v.vz = c->arr[3];
    func_800147F0(&v, D_800B4E24[c->arr[1]].unk1C);
    v.vz = c->arr[4];
    func_800147F0(&v, D_800B4E24[c->arr[2]].unk1C);
    return 0;
}
