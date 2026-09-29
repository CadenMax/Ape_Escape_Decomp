#include "ctx.h"

typedef struct Monkey {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x7C - 0x30];
    u8 unk7C;
    u8 pad7D[0x20C - 0x7D];
    s32 unk20C;
    u8 pad210[0x248 - 0x210];
    u32 unk248;
} Monkey;

typedef struct Obj {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Obj;

extern Monkey *D_800B4DC8_curMonkey;
extern s32 D_800AEC40;
extern u8 D_800B4DC4;
extern Obj *D_800B4DB8;
extern MATRIX D_800E7980_viewMatrix;

extern void func_800154FC(Obj *, SVECTOR *);
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);
extern s32 Vec_DistanceXZ_800345F4(s32 *, SVECTOR *);
extern s32 func_800303E0(s32);
extern s32 func_80043420(s32, s32, s32);

extern int abs(int);

s32 func_80040214(s32 mode) {
    SVECTOR tp;
    s32 stepx;
    s32 stepz;
    u8 flagY;
    u8 flagXZ;
    s32 mx;
    s32 my;
    s32 dist;
    s32 tx;
    s32 ty;
    s32 tz;
    s32 mz;
    s32 i;
    s32 dy;
    s16 i16;
    s32 px;
    s32 pz;
    s16 h;
    Monkey *m;

    m = D_800B4DC8_curMonkey;
    if (m->unk20C < 0xFA) {
        return 1;
    }
    if (mode == 1 && ((D_800AEC40 + m->unk7C) & 1) == 0) {
        return (m->unk248 >> 28) & 1;
    }
    if (D_800B4DC4 == 0) {
        func_800154FC(D_800B4DB8, &tp);
    } else {
        tp.vx = D_800B4DB8->unk24;
        tp.vy = D_800B4DB8->unk28;
        tp.vz = D_800B4DB8->unk2C;
    }
    func_8002FB20(&D_800E7980_viewMatrix);
    func_8002FB50(&D_800E7980_viewMatrix);
    dist = Vec_DistanceXZ_800345F4(&D_800B4DC8_curMonkey->unk24, &tp);
    if (dist == 0) {
        return 1;
    }
    tx = tp.vx;
    ty = tp.vy;
    my = D_800B4DC8_curMonkey->unk28 - 0x7D;
    tz = tp.vz;
    mx = D_800B4DC8_curMonkey->unk24;
    mz = D_800B4DC8_curMonkey->unk2C;
    if (tx == mx && tz == mz) {
        return 1;
    }
    m = D_800B4DC8_curMonkey;
    flagY = abs(my - ty) < 100;
    flagXZ = abs(mx - tx) > abs(mz - tz);
    dy = my - ty;
    stepz = ((m->unk2C - tp.vz) << 12) / dist;
    stepx = ((m->unk24 - tp.vx) << 12) / dist;
    for (i = 1;; i++) {
        i16 = i;
        if (i16 >= dist / func_800303E0(0x20000)) {
            break;
        }
        px = tx + func_800303E0(0x20000) * i16 * stepx / 4096;
        pz = tz + func_800303E0(0x20000) * i16 * stepz / 4096;
        if (flagY) {
            if (func_80043420(px, my, pz) - ty < -200) {
                return 0;
            }
        } else {
            if (flagXZ) {
                h = ty + dy * (px - tx) / (mx - tx);
            } else {
                h = ty + dy * (pz - tz) / (mz - tz);
            }
            if (func_80043420(px, h, pz) - h < -50) {
                return 0;
            }
        }
    }
    return 1;
}
