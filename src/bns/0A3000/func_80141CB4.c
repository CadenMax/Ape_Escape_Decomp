#include "ctx.h"

typedef struct Anim {
    s16 unk0;
    s16 state;
    s16 id;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Anim;

typedef struct Obj {
    s8 pad0[8];
    s16 unk8;
    s8 padA[4];
    s16 unkE;
    s8 pad10[0x16];
    s16 unk26;
    s8 pad28[0x10];
} Obj;

typedef struct Ent {
    s8 pad0[0x16];
    u16 unk16;
    s8 pad18[4];
    void *unk1C;
} Ent;

typedef struct Cam {
    s8 pad0[0x28];
    s32 unk28;
    s8 pad2C[0x2C];
    s16 unk58;
} Cam;

typedef struct Bank {
    s8 pad0[0x8214];
    Obj *objs;
} Bank;

typedef struct Scale {
    s16 x;
    s16 y;
    s16 z;
} Scale;

extern Bank D_800EC410;
extern s16 D_800EC2F8;
extern Cam D_800EC2A0_player;
extern Ent *D_800B4E24;

extern s16 func_800879B8(s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void func_800476B0(s32, s32, s32);
extern void func_800147F0(Scale *, void *);

s32 func_80141CB4(Anim *arg0) {
    Scale sc;
    Bank *bank;
    Obj *obj;
    s16 id;

    bank = &D_800EC410;
    id = arg0->id;
    obj = &bank->objs[id];

    switch (arg0->state) {
    case 0:
        if (D_800EC2F8 == id && arg0->unk6 == 0) {
            arg0->state = 1;
            arg0->unk6 = 0;
            if (obj->unkE >= 0) {
                D_800B4E24[obj->unkE].unk16 = 0xFFFF;
            }
            arg0->unkE = func_800879B8(0, 0xB1);
        } else if (D_800EC2F8 < 0 && arg0->unk6 != 0) {
            arg0->unk6 = 0;
        }
        break;
    case 1:
        arg0->unk12++;
        if (arg0->unk8 < arg0->unk12) {
            arg0->state = 2;
            arg0->unk16 = 0;
            arg0->unk12 = arg0->unk8;
        }
        break;
    case 2:
        arg0->unk16++;
        if (arg0->unkC < arg0->unk16) {
            arg0->state = 3;
            arg0->unk16 = 0;
            Sound_PlaySE_800878D0(0xB2);
        }
        break;
    case 3:
        arg0->unk12--;
        if (arg0->unk12 < 0) {
            arg0->state = 0;
            arg0->unk12 = 0;
            if (obj->unkE >= 0) {
                D_800B4E24[obj->unkE].unk16 = 0;
            }
            arg0->unk6 = (D_800EC2F8 == arg0->id);
        }
        break;
    }

    obj->unk8 = obj->unk26 + (arg0->unkA * arg0->unk12) / arg0->unk8;
    if (D_800EC2A0_player.unk58 == arg0->id) {
        D_800EC2A0_player.unk28 += arg0->unk14 - obj->unk8;
        func_800476B0(0, (s16)(arg0->unk14 - obj->unk8), 0);
    }
    arg0->unk14 = obj->unk8;

    sc.x = sc.z = 0x1000;
    sc.y = (arg0->unk12 << 12) / arg0->unk8;
    if (obj->unkE >= 0) {
        func_800147F0(&sc, D_800B4E24[obj->unkE].unk1C);
    }
    return 0;
}
