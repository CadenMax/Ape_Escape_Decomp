#include "ctx.h"
#include "gadget.h"

extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_800308B0(s32, MATRIX *);
extern void func_800300D0(MATRIX *, void *, SVECTOR *);
extern s32 PlayerShot_Spawn_80085324(s32, void *, s32, s32);
extern s32 D_800B2A20_guidedShotAngles[];
extern SlingLockOn D_800F5150_slingLockOns[];

// Fires a shot of `kind` (SHOT_*, include/gadget.h). A guided bullet (SHOT_GUIDED) is three rounds: one shot per
// lock-on in D_800F5150_slingLockOns, each turned by the next angle of D_800B2A20_guidedShotAngles.
s32 PlayerShot_Fire_80085700(s32 pos, void *dir, s32 kind) {
    MATRIX mtx;
    SVECTOR vec;
    SVECTOR *out;
    s32 *ang;
    SlingLockOn *lock;
    s32 i;

    if (kind != SHOT_GUIDED) {
        return PlayerShot_Spawn_80085324(pos, dir, kind, 0);
    }
    i = 0;
    out = &vec;
    lock = D_800F5150_slingLockOns;
    ang = D_800B2A20_guidedShotAngles;
    do {
        Matrix_Identity_8004639C(&mtx);
        func_800308B0(*ang, &mtx);
        ang++;
        i++;
        func_800300D0(&mtx, dir, out);
        PlayerShot_Spawn_80085324(pos, out, SHOT_GUIDED, lock->target);
        lock++;
    } while (i < 3);
    return 0;
}
