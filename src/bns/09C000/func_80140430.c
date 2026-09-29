#include "ctx.h"

typedef struct {
    s16 x, y, z;
    s16 rx, ry, rz;
    s16 unkC;
    s16 unkE;
} Node;

typedef struct {
    u8 pad0[0x8158];
    u16 unk8158;
    u8 pad815A[0x821C - 0x815A];
    Node *unk821C;
} Main;

typedef struct {
    u8 pad0[8];
    s32 unk8;
    u8 padC[8];
    s32 unk14;
    u8 pad18[4];
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    u8 pad2C[8];
    s32 unk34;
    s32 unk38;
} Base;

typedef struct {
    s16 handle;
    s16 active;
} Snd;

typedef struct {
    s16 a;
    s16 b;
} Vol;

typedef struct {
    u8 pad0[0x22];
    s16 unk22;
    u8 pad24[0xE];
    u16 unk32;
    u8 pad34[2];
    s16 unk36;
} Obj;

extern Main D_800EC410;
extern Base D_800E7940;
extern s16 D_80142C3C;
extern s16 D_80142C3E;
extern Snd D_801434C0;
extern Snd D_801434C4;
extern Vol D_800B4E70;
extern s32 D_800EC2D4;
extern s16 D_801434D2;

extern s32 func_800303E0(s32);
extern void func_80087D00(s32, s32, s32);
extern s16 func_80088590(s32, s32);
extern void Camera_Shake_80048A20(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Sound_StopLoop_800881A8(s32, s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);

s32 func_80140430(Obj *o) {
    Node *cur;
    Node *nxt;
    s32 d;
    s32 n;
    s32 i;

    if (D_80142C3E == 0) {
        D_80142C3C = 0x6E;
        D_80142C3E = 2;
    } else {
        D_80142C3C = 0;
        D_80142C3E--;
    }
    i = o->unk22;
    cur = &D_800EC410.unk821C[i];
    nxt = &D_800EC410.unk821C[o->unk22 = cur->unkE];
    o->unk32++;
    if (D_800E7940.unk1C == -1) {
        if (nxt->unkC <= 0) {
            o->unk32 = 0;
        } else if ((s16)o->unk32 >= D_800E7940.unk20 && D_800E7940.unk20 + 15 >= (s16)o->unk32 &&
                   D_800E7940.unk20 >= 0 && D_800E7940.unk8 != 0) {
            D_80142C3C = 0xF0;
            D_80142C3E = 5;
            o->unk22 = D_800E7940.unk28;
            D_800E7940.unk1C = 0;
        }
    } else if (nxt->unkC <= 0) {
        D_80142C3C = 0xF0;
        o->unk22 = D_800E7940.unk24;
        D_800E7940.unk1C = -1;
        D_80142C3E = 5;
        d = (s16)(D_800EC410.unk821C[o->unk22].y - D_800EC410.unk821C[i].y);
        if (d > 0) {
            D_800E7940.unk8 -= d;
        }
    }
    if (D_801434C0.active != 0 && D_800E7940.unk8 == 0) {
        n = func_800303E0((cur->x - nxt->x) * (cur->x - nxt->x) + (cur->y - nxt->y) * (cur->y - nxt->y) +
                          (cur->z - nxt->z) * (cur->z - nxt->z));
        D_800E7940.unk38 = n;
        D_800B4E70.b = D_800B4E70.a + (n - D_800E7940.unk34) * 12;
        if (D_800B4E70.b >= 0x2000) {
            D_800B4E70.b = 0x1FFF;
        }
        if (D_800B4E70.b < 0) {
            D_800B4E70.b = 0;
        }
        if (D_800B4E70.a != D_800B4E70.b) {
            func_80087D00(0xAD, D_801434C0.handle, D_800B4E70.b);
        }
        D_800E7940.unk34 = D_800E7940.unk38;
        D_800B4E70.a = D_800B4E70.b;
    }
    if (D_800E7940.unk8 < 0) {
        D_80142C3C = 0;
        D_800E7940.unk14 += 0x10;
        D_800E7940.unk8 += D_800E7940.unk14;
        if (D_800E7940.unk8 >= 0) {
            D_800E7940.unk8 = 0;
            D_800E7940.unk14 = 0;
            if (D_801434C0.active == 0) {
                D_801434C0.handle = func_80088590(0, 0x50AD);
                func_80087D00(0xAD, D_801434C0.handle, D_800B4E70.b);
                D_801434C0.active = 1;
                D_800B4E70.a = 0x1000;
                D_800B4E70.b = 0x1000;
                D_800E7940.unk34 = 0;
            }
            if (D_801434C4.active == 0) {
                D_801434C4.handle = func_80088590(0, 0x50AE);
                D_801434C4.active = 1;
            }
            Camera_Shake_80048A20(0);
            Sound_PlaySE_800878D0(0x19);
            D_80142C3C = 0xF0;
            D_80142C3E = 5;
        }
    } else if (D_800EC2D4 < 0 && D_801434D2 == 0 && o->unk36 != 4) {
        D_800E7940.unk14 = -0x80;
        D_800E7940.unk8 = -0x80;
        if (D_801434C0.active != 0) {
            Sound_StopLoop_800881A8(0x50AD, D_801434C0.handle);
            D_801434C0.active = 0;
        }
        if (D_801434C4.active != 0) {
            Sound_StopLoop_800881A8(0x50AE, D_801434C4.handle);
            D_801434C4.active = 0;
        }
    } else {
        D_800E7940.unk8 = 0;
    }
    if (D_80142C3C > 0 && D_800EC410.unk8158 == 2) {
        Pad_Vibrate_8001418C(1, D_80142C3C, D_80142C3E);
    }
    if (o->unk36 != 4) {
        D_800EC2D4 = 0;
    }
    return 0;
}
