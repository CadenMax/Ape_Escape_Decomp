#include "ctx.h"

typedef struct Entity {
    u8 pad0[0xC];
    u16 unkC;
    u8 padE[0x32 - 0xE];
    s8 unk32;
    s8 unk33;
    s8 unk34;
    u8 pad35[3];
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    u8 pad50[0x6C - 0x50];
    u16 unk6C;
} Entity;

typedef struct MyVec {
    s16 vx, vy, vz, pad;
} MyVec;

typedef struct Spad {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u8 pad16[0x40 - 0x16];
    vu16 unk40;
    vu16 unk42;
    vu16 unk44;
} Spad;

extern void Camera_TrackFocus_80048DF0(Entity *);
extern void Camera_ReadDpad_8004925C(Entity *);
extern u32 D_800E5538_padHeld;
extern u8 D_800EC300_playerDir[];
extern void Matrix_FromDirUp_80014AA4(void *, void *, MATRIX *, s32);
extern void func_800300D0(MATRIX *, MyVec *, MyVec *);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Camera_EaseAt_80047578(Entity *, s32, s32, s32);
extern void Camera_EaseEye_80047484(Entity *, s32, s32, s32);
extern void Camera_KeepEyeAboveGround_80048F8C(Entity *);

void SpecterFactory_TankCamFollow_8013D148(Entity *a) {
    MyVec vec;
    MATRIX mtx;
    Spad *sp = (Spad *)0x1F800000;
    s32 x;
    s32 y;
    s32 t;
    s32 d;

    Camera_TrackFocus_80048DF0(a);
    a->unk38 = (a->unk38 * 3 + 0x400) / 4;
    Camera_ReadDpad_8004925C(a);
    if (!(D_800E5538_padHeld & 0xA000)) {
        a->unk4C = (a->unk4C * 3) / 4;
    }
    d = a->unk4C + 0x1000;
    a->unk40 = (a->unk48 + d) % 0x1000;
    a->unk34 = 0;
    a->unk32 = 0;
    Matrix_FromDirUp_80014AA4(D_800EC300_playerDir, D_800EC300_playerDir + 8, &mtx, 0);
    vec.vx = 0;
    vec.vy = 0;
    vec.vz = -a->unk38;
    func_800300D0(&mtx, &vec, &vec);
    x = (s16)sp->unk40 / 16;
    y = (s16)sp->unk44;
    sp->unk8 = sp->unk10 + x;
    sp->unkA = sp->unk12 + (vec.vy - 0x3C);
    sp->unkC = sp->unk14 + y / 16;
    t = func_8002FC40(a->unk40) * a->unk38;
    sp->unk2 = sp->unk12 - (vec.vy + 0x140);
    sp->unk0 = sp->unk8 + (t >> 12);
    sp->unk4 = sp->unkC + ((func_8002FB70(a->unk40) * a->unk38) >> 12);
    Camera_EaseAt_80047578(a, 2, 8, 2);
    Camera_EaseEye_80047484(a, 2, 4, 2);
    a->unkC += a->unk6C;
    Camera_KeepEyeAboveGround_80048F8C(a);
    a->unk44 = a->unk40;
}
