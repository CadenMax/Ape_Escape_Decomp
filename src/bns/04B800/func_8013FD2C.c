#include "ctx.h"

typedef struct Obj {
    u8 pad0[0xE];
    s16 unkE;
    u8 pad10[0x18 - 0x10];
    u16 unk18;
    u8 pad1A[2];
    s16 unk1C;
    s16 unk1E;
    u8 pad20[0x2C - 0x20];
    s16 unk2C;
    u8 pad2E[0x38 - 0x2E];
} Obj;

typedef struct Ent {
    u8 pad0[0xA];
    s16 unkA;
    u8 padC[0xC];
} Ent;

typedef struct Big {
    u32 frame;
    u8 pad4[0x8100 - 4];
    s32 unk8100;
    u8 pad8104[0x8214 - 0x8104];
    Obj *objs;
    u8 pad8218[0x10];
    Ent *ents;
} Big;

typedef struct Node {
    u8 pad0[0x16];
    s16 unk16;
    u8 pad18[8];
} Node;

typedef struct Ctrl {
    s16 unk0;
    s16 state;
    s16 unk4;
    s16 unk6;
    s16 list[6];
    s16 unk14;
    s16 unk16;
} Ctrl;

extern Big D_800EC410;
typedef struct { s16 v; } S16w;
extern S16w D_800EC2F8;
extern Node *D_800B4E24;
extern u16 D_800AE9D0;

extern void Camera_Shake_80048A20(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void EventCam_Start_8004D3BC(s32);
extern void func_8006AAC0(Obj *, s32, s32);
extern void Sound_PlaySEAt_80087AF8(s32, Obj *);

s32 func_8013FD2C(Ctrl *c) {
    Obj *obj;
    Obj *o2;
    s32 i;
    Ent *e;

    obj = &D_800EC410.objs[c->unk4];
    switch (c->state) {
    case 0:
        if (obj->unk1E >= 0) {
            Camera_Shake_80048A20(0);
            if (c->unk16 < ++c->unk6) {
                obj->unk18 |= 0x8000;
                c->state = 1;
                c->unk6 = 0;
                Pad_Vibrate_8001418C(0, 1, 3);
                EventCam_Start_8004D3BC(0);
                D_800EC410.unk8100 = 7;
                D_800EC2F8.v = -1;
                if (obj->unkE >= 0) {
                    D_800B4E24[obj->unkE].unk16 = 0;
                    func_8006AAC0(obj, obj->unkE, 1);
                }
            }
        } else if (D_800EC410.frame % 10 == 0) {
            D_800AE9D0 = D_800AE9D0 * 5 + 1;
            Sound_PlaySEAt_80087AF8(((D_800AE9D0 >> 8) & 3) + 0xB5, obj);
        }
        break;
    case 1:
        if (++c->unk6 >= 0x5B) {
            c->state = 2;
            for (i = 1; i < 4; i++) {
                if (c->list[i] >= 0) {
                    o2 = &D_800EC410.objs[c->list[i]];
                    o2->unk18 = (o2->unk18 & 0xFFF0) | 1;
                }
            }
            if (c->unk14 >= 0) {
                e = &D_800EC410.ents[c->unk14];
                e->unkA = 0;
            }
        } else {
            for (i = 1; i < 4; i++) {
                if (c->list[i] >= 0) {
                    o2 = &D_800EC410.objs[c->list[i]];
                    if (o2->unk2C > 0) {
                        o2->unk2C++;
                    } else {
                        o2->unk2C--;
                    }
                    if (i >= 3) {
                        o2->unk1C++;
                    }
                }
            }
            if (c->unk14 >= 0) {
                e = &D_800EC410.ents[c->unk14];
                e->unkA = c->unk14 - c->unk14 * c->unk6 / 90;
            }
        }
        break;
    case 2:
        break;
    }
    return 0;
}
