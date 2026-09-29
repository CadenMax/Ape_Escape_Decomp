#include "ctx.h"

typedef struct Obj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xE - 0x6];
    s16 unkE;
    u8 pad10[0x18 - 0x10];
    u16 unk18;
    u8 pad1A[0x26 - 0x1A];
    s16 unk26;
    u8 pad28[0x38 - 0x28];
} Obj;

typedef struct Mgr {
    u8 pad0[0x8214];
    Obj *objs;
} Mgr;

typedef struct Node {
    u8 pad0[0x12];
    s16 unk12;
    u8 pad14[2];
    u16 unk16;
    u8 pad18[0x20 - 0x18];
} Node;

typedef struct Player {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
} Player;

typedef struct Ctrl {
    s16 unk0;
    s16 state;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Ctrl;

extern Mgr D_800EC410;
extern s16 D_800EC2F8;
extern Player D_800EC2A0_player;
extern Node *D_800B4E24;
extern void Sound_PlaySEAt_80087AF8(s32, Obj *);
extern s32 func_800303E0(s32);

s32 func_80140730(Ctrl *ctrl) {
    Obj *o = &D_800EC410.objs[ctrl->unk4];
    s32 dx, dy, dz;
    s32 d;
    s16 v;
    u8 unused[8];

    switch (ctrl->state) {
    case 0:
        if (D_800EC2F8 == ctrl->unk4) {
            ctrl->state = 1;
            ctrl->unk6 = 0;
        }
        break;
    case 1:
        ctrl->unk6++;
        if (ctrl->unk8 < ctrl->unk6) {
            ctrl->state = 2;
            ctrl->unk6 = 0;
            Sound_PlaySEAt_80087AF8(0xB1, o);
        }
        break;
    case 2:
        ctrl->unk6 += ctrl->unkA;
        if (ctrl->unkC < ctrl->unk6) {
            ctrl->state = 3;
            ctrl->unk6 = 0;
            o->unk18 |= 0x8000;
            v = o->unk26;
            o->unk2 = v;
            if (o->unkE >= 0) {
                D_800B4E24[o->unkE].unk12 = v;
                D_800B4E24[o->unkE].unk16 = 0;
            }
        } else {
            o->unk2 += ctrl->unk6;
            if (o->unkE >= 0) {
                D_800B4E24[o->unkE].unk12 = o->unk2;
            }
        }
        break;
    case 3:
        dx = D_800EC2A0_player.x - o->unk0;
        dy = D_800EC2A0_player.y - o->unk2;
        dz = D_800EC2A0_player.z - o->unk4;
        d = func_800303E0(dx * dx + dy * dy + dz * dz);
        if (ctrl->unkE < d) {
            ctrl->state = 0;
            ctrl->unk6 = 0;
            o->unk18 &= 0x7FFF;
            if (o->unkE >= 0) {
                D_800B4E24[o->unkE].unk16 = 0xFFFF;
            }
        }
        break;
    }
    return 0;
}
