#include "ctx.h"

typedef struct Ctrl {
    s16 unk0;
    s16 state;
    s16 index;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Ctrl;

typedef struct Obj {
    u8 pad0[0xE];
    s16 unkE;
    u8 pad10[0x18 - 0x10];
    u16 unk18;
    u8 pad1A[0x32 - 0x1A];
    s16 unk32;
    u8 pad34[4];
} Obj;

typedef struct Ent {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x12];
} Ent;

typedef struct Big {
    u8 pad[0x8214];
    Obj *objs;
    u8 pad8218[0x10];
    Ent *ents;
} Big;

typedef struct Node {
    u8 pad0[0x16];
    u16 unk16;
    u8 pad18[8];
} Node;

extern Big D_800EC410;
extern s16 D_800EC2F8;
extern Node *D_800B4E24;
extern void Sound_PlaySEAt_80087AF8(s32, Obj *);

s32 func_8013D6D0(Ctrl *c) {
    Obj *obj = &D_800EC410.objs[c->index];
    Ent *e;

    switch (c->state) {
    case 0:
        break;
    case 1:
        if (c->unk6 == 0 && D_800EC2F8 == c->index) {
            obj->unk18 = (obj->unk18 & 0xFFF0) | 2;
            c->unk6 = 1;
            c->state = 2;
            e = &D_800EC410.ents[c->unkE];
            e->unk2 = 2;
            obj = &D_800EC410.objs[e->unk4];
            if (obj->unkE >= 0) {
                D_800B4E24[obj->unkE].unk16 = 0xFFFF;
            }
            Sound_PlaySEAt_80087AF8(0x9C, obj);
        } else if (D_800EC2F8 < 0 && c->unk6 != 0) {
            c->unk6 = 0;
        }
        break;
    case 2:
        if (obj->unk32 == ((c->unkC / 2) * 2 | 1)) {
            Sound_PlaySEAt_80087AF8(0x9C, obj);
        }
        if (obj->unk32 >= c->unkC * 2 + 1) {
            obj->unk18 = (obj->unk18 & 0xFFF0) | 1;
            e = &D_800EC410.ents[c->unkE];
            e->unk2 = 5;
            c->state = 1;
            Sound_PlaySEAt_80087AF8(0x9C, obj);
            c->unk6 = (D_800EC2F8 == c->index);
        }
        break;
    }
    return 0;
}
