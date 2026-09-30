#include "ctx.h"

typedef struct UnkArgSub { s32 x; } UnkArgSub;

typedef struct UnkArg80039E70 {
    UnkArgSub *unk0;
    s8 unk4[0xC];
} UnkArg80039E70;

typedef struct UnkEC410Entry {
    s8 unk0[16504];
} UnkEC410Entry;

typedef struct UnkE9D20 {
    s32 unk0[8];
} UnkE9D20;

typedef struct StructF51E0 {
    s8 unk0[0xC];
    s16 unkC;
    s16 unkE;
    s16 unk10;
} StructF51E0;

extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void func_80030E80(MATRIX *, VECTOR *);
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);
extern void func_80031960(SVECTOR *, VECTOR *, VECTOR *);
extern void Model_ProjectRigid_800161E0(UnkArg80039E70 *, UnkE9D20 *, s32 *);
extern void Model_Draw_80017CF4(UnkEC410Entry *, s32 *, UnkArg80039E70 *);

extern StructF51E0 D_800F51E0_gadgets;
extern MATRIX D_800E7980_viewMatrix;
extern UnkArg80039E70 D_800EC170;
extern UnkArg80039E70 D_800EC1C0;
extern UnkEC410Entry *D_800EC418_gameOt;
extern s32 D_800E7DC0_projVerts[];

void MagicPunch_Draw_8007CB40(MATRIX *arg0, s32 arg1, s32 arg2) {
    VECTOR scale;
    SVECTOR rot;
    MATRIX m1;
    MATRIX m2;
    s32 sp68[2];
    s32 temp;
    s32 val;

    Matrix_Identity_8004639C(&m1);
    m1.t[1] = -0x10;
    m1.t[2] = -0x40;
    func_8002FF70(arg0, &m1, &m1);
    temp = 0x1000000 / arg1;
    m2 = m1;
    scale.vx = 0x1000;
    scale.vz = arg1;
    if (temp > 0x1000) {
        temp = 0x1000;
    }
    scale.vx = temp;
    func_80030E80(&m1, &scale);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = -0x1AE;
    func_8002FB20(&m1);
    func_8002FB50(&m1);
    func_80031960(&rot, (VECTOR *)&m2.t[0], (VECTOR *)sp68);
    if (arg2 != 0) {
        D_800F51E0_gadgets.unkC = m2.t[0];
        D_800F51E0_gadgets.unkE = m2.t[1];
        D_800F51E0_gadgets.unk10 = m2.t[2];
    }
    func_8002FF70(&D_800E7980_viewMatrix, &m1, &m1);
    Model_ProjectRigid_800161E0(&D_800EC170, (UnkE9D20 *)&m1, D_800E7DC0_projVerts);
    Model_Draw_80017CF4(D_800EC418_gameOt, D_800E7DC0_projVerts, &D_800EC170);
    temp = arg1 * 3;
    val = temp < 0x1000 ? 0x1000 : (temp > 0x2000 ? 0x2000 : temp);
    temp = val;
    scale.vx = temp;
    scale.vy = temp;
    scale.vz = temp;
    func_8002FF70(&D_800E7980_viewMatrix, &m2, &m2);
    func_80030E80(&m2, &scale);
    Model_ProjectRigid_800161E0(&D_800EC1C0, (UnkE9D20 *)&m2, D_800E7DC0_projVerts);
    Model_Draw_80017CF4(D_800EC418_gameOt, D_800E7DC0_projVerts, &D_800EC1C0);
}
