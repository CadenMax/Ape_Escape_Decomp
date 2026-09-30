#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Unk800F5150;

extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_800308B0(s32, MATRIX *);
extern void func_800300D0(MATRIX *, void *, SVECTOR *);
extern s32 PlayerShot_Spawn_80085324(s32, void *, s32, s32);
extern s32 D_800B2A20_spreadShotAngles[];
extern Unk800F5150 D_800F5150_slingLockOns[];

s32 PlayerShot_Fire_80085700(s32 pos, void *dir, s32 kind) {
    MATRIX mtx;
    SVECTOR vec;
    SVECTOR *out;
    s32 *ang;
    Unk800F5150 *lock;
    s32 i;

    if (kind != 3) {
        return PlayerShot_Spawn_80085324(pos, dir, kind, 0);
    }
    i = 0;
    out = &vec;
    lock = D_800F5150_slingLockOns;
    ang = D_800B2A20_spreadShotAngles;
    do {
        Matrix_Identity_8004639C(&mtx);
        func_800308B0(*ang, &mtx);
        ang++;
        i++;
        func_800300D0(&mtx, dir, out);
        PlayerShot_Spawn_80085324(pos, out, 3, lock->unk0);
        lock++;
    } while (i < 3);
    return 0;
}
