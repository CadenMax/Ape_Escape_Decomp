#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Unk800F5150;

extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_800308B0(s32, MATRIX *);
extern void func_800300D0(MATRIX *, void *, SVECTOR *);
extern s32 PlayerShot_Spawn_80085324(s32, void *, s32, s32);
extern s32 D_800B2A20[];
extern Unk800F5150 D_800F5150_slingLockOns[];

s32 PlayerShot_Fire_80085700(s32 arg0, void *arg1, s32 arg2) {
    MATRIX sp10;
    SVECTOR sp30;
    SVECTOR *out;
    s32 *var_s0;
    Unk800F5150 *var_s1;
    s32 i;

    if (arg2 != 3) {
        return PlayerShot_Spawn_80085324(arg0, arg1, arg2, 0);
    }
    i = 0;
    out = &sp30;
    var_s1 = D_800F5150_slingLockOns;
    var_s0 = D_800B2A20;
    do {
        Matrix_Identity_8004639C(&sp10);
        func_800308B0(*var_s0, &sp10);
        var_s0++;
        i++;
        func_800300D0(&sp10, arg1, out);
        PlayerShot_Spawn_80085324(arg0, out, 3, var_s1->unk0);
        var_s1++;
    } while (i < 3);
    return 0;
}
