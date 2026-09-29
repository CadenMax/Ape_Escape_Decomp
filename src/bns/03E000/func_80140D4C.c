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
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Ctrl;

extern Mgr D_800EC410;
extern s16 D_800EC2F8;
extern Player D_800EC2A0_player;
extern Node *D_800B4E24;
extern void Sound_PlaySEAt_80087AF8(s32, Obj *);
extern s32 func_800303E0(s32);

extern s32 func_80141034(Obj *);
extern void Effect_Spawn_80069918(s32, Obj *);
extern void func_8006EF68(Obj *);
extern void func_800702E4(Obj *, void *, s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern u8 D_800B1E04[];

static inline void set_y(Obj *o, s16 y) {
    o->unk2 = y;
    if (o->unkE >= 0) {
        D_800B4E24[o->unkE].unk12 = y;
    }
}

s32 func_80140D4C(Ctrl *ctrl) {
    Obj *o = &D_800EC410.objs[ctrl->unk4];
    s32 dx, dy, dz;
    s32 d;
    s16 v;

    switch (ctrl->state) {
    case 0:
        d = func_80141034(o);
        if (D_800EC2F8 == ctrl->unk4 || d != 0) {
            ctrl->state = 1;
            ctrl->unk6 = 0;
        }
        break;
    case 1:
        ctrl->unk6++;
        if (ctrl->unk8 < ctrl->unk6) {
            ctrl->state = 2;
            ctrl->unk6 = 0;
            ctrl->unk14 = 0;
            if (ctrl->unk10 != 0) {
                Effect_Spawn_80069918(0x100, o);
                func_8006EF68(o);
                func_800702E4(o, D_800B1E04, 1, 0, 0);
                Sound_PlaySE_800878D0(0x72);
            }
        }
        break;
    case 2:
        ctrl->unk6 += ctrl->unkA;
        ctrl->unk14 += ctrl->unk6;
        if (ctrl->unkC < ctrl->unk14) {
            ctrl->state = 3;
            ctrl->unk6 = 0;
            if (ctrl->unk10 == 0) {
                o->unk18 |= 0x8000;
                v = o->unk26;
                o->unk2 = v;
                if (o->unkE >= 0) {
                    D_800B4E24[o->unkE].unk12 = v;
                    D_800B4E24[o->unkE].unk16 = 0;
                }
            } else {
                set_y(o, o->unk26 + ctrl->unkC);
            }
        } else {
            set_y(o, o->unk26 + ctrl->unk14);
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
            if (ctrl->unk10 == 0) {
                o->unk18 &= 0x7FFF;
                if (o->unkE >= 0) {
                    D_800B4E24[o->unkE].unk16 = 0xFFFF;
                }
            } else {
                set_y(o, o->unk26);
            }
        }
        break;
    }
    return 0;
}
