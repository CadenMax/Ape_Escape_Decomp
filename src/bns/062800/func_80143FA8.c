#include "ctx.h"

typedef struct Actor {
    s16 unk0;
    s16 state;
    s16 idx;
    s16 timer;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Actor;

typedef struct Ent {
    u8 pad0[0x1E];
    s16 unk1E;
    u8 pad20[0x18];
} Ent;

typedef struct Node {
    u8 pad0[0x1C];
    MATRIX *mtx;
} Node;

typedef struct Root {
    u8 pad0[0x8214];
    Ent *ents;
} Root;

extern Root D_800EC410;
extern Node *D_800B4E24;

extern void Camera_Shake_80048A20(s32);
extern void func_80052D0C(s32);
extern void Sound_PlaySEAt_80087AF8(s32, Ent *);
extern s32 func_8002FB70(s32);
extern void func_8002FCE0(SVECTOR *, MATRIX *);

s32 func_80143FA8(Actor *arg0) {
    MATRIX mtx;
    SVECTOR rot;
    Ent *ent;
    s32 var_s2;
    s32 val;

    var_s2 = 0;
    ent = &D_800EC410.ents[arg0->idx];

    switch (arg0->state) {
    case 0:
        if (ent->unk1E >= 0) {
            arg0->state = 1;
            arg0->timer = arg0->unkA;
            Camera_Shake_80048A20(0);
            func_80052D0C(1);
            Sound_PlaySEAt_80087AF8(0xAF, ent);
        }
        break;
    case 1:
        arg0->timer = arg0->timer - 1;
        if (arg0->timer < 0) {
            arg0->state = 0;
            arg0->timer = 0;
        }
        if (arg0->timer * 2 == arg0->unkA) {
            Sound_PlaySEAt_80087AF8(0xAF, ent);
        }
        val = (-(arg0->timer << 9) / arg0->unkA) * func_8002FB70((arg0->timer << 13) / arg0->unkA);
        var_s2 = val / 0x1000;
        break;
    }

    if (arg0->unkA >= 0) {
        rot.vy = 0;
        rot.vz = 0;
        rot.vx = var_s2;
        func_8002FCE0(&rot, &mtx);
        *D_800B4E24[arg0->unkA].mtx = mtx;
    }
    if (arg0->unkC >= 0) {
        rot.vy = 0;
        rot.vz = 0;
        rot.vx = -var_s2;
        func_8002FCE0(&rot, &mtx);
        *D_800B4E24[arg0->unkC].mtx = mtx;
    }
    return 0;
}
