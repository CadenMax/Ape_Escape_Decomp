#include "ctx.h"

typedef struct Dobj {
    u32 unk[4];
} Dobj;

typedef struct BigElem {
    u8 pad[0x4078];
} BigElem;

typedef struct GlobalBlk {
    u32 frame;
    u8 pad04[8];
    s32 unkC;
    u8 pad10[0x70];
    BigElem elems[1];
} GlobalBlk;

extern GlobalBlk D_800EC410;
extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800AF180;
extern MATRIX D_800AE920;
extern s32 D_80138D28;
extern Dobj D_800EC120[];
extern Dobj D_800EC190[];
extern s32 D_800E7DC0;

extern void func_80030710(s32, MATRIX *);
extern void func_800308B0(s32, MATRIX *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void func_8007CB40(MATRIX *, s32, s32);
extern void func_800A3820(void *, s32, s32);
extern s16 func_8002FB70(s32);
extern s16 func_8002FC40(s32);
extern void func_8009A654(MATRIX *, MATRIX *, SVECTOR *, s32);
extern void func_800161E0(Dobj *, MATRIX *, s32 *);
extern void Model_Draw_80017CF4(void *, s32 *, Dobj *);
extern void func_80030A50(s32, MATRIX *);

void func_801380D4(void) {
    MATRIX m;
    SVECTOR v2;
    SVECTOR v;
    MATRIX m2;
    s32 state;
    BigElem *elem;
    s32 f;

    D_800E7980_viewMatrix = D_800AF180;
    m = D_800AE920;
    m.t[0] = 0x40;
    m.t[1] = 0x10;
    m.t[2] = 0x148;
    state = D_80138D28;
    elem = &D_800EC410.elems[D_800EC410.unkC];
    func_80030710(0x8C8, &m);
    func_800308B0(D_800EC410.frame << 4, &m);
    switch (state) {
    case 2:
        f = D_800EC410.frame << 6;
        func_800A3820(&v, 0, 8);
        v.vx = func_8002FB70(f);
        v.vz = func_8002FC40(f);
        v2 = v;
        m.t[1] = 0x56;
        m.t[2] = 0x200;
        func_8009A654(&m, &m, &v2, D_800EC410.frame << 7);
        return;
    case 7:
        m.t[2] = 0x200;
        func_800161E0(&D_800EC190[0], &m, &D_800E7DC0);
        Model_Draw_80017CF4(elem, &D_800E7DC0, &D_800EC190[0]);
        m.t[0] += 0x40;
        m.t[1] += 0x40;
        func_80030A50(0x800, &m);
        func_800161E0(&D_800EC190[4], &m, &D_800E7DC0);
        Model_Draw_80017CF4(elem, &D_800E7DC0, &D_800EC190[4]);
        return;
    case 5:
        Matrix_Identity_8004639C(&m2);
        m2.t[1] = -0xC8;
        v.vx = 0x400;
        v.vy = 0;
        v.vz = 0;
        func_8002FCE0(&v, &m2);
        func_8002FF70(&m, &m2, &m2);
        func_8007CB40(&m2, 0x555, 0);
        return;
    default:
        func_800161E0(&D_800EC120[state], &m, &D_800E7DC0);
        Model_Draw_80017CF4(elem, &D_800E7DC0, &D_800EC120[state]);
        break;
    }
}
