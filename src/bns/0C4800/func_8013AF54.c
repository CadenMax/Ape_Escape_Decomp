#include "ctx.h"

typedef struct Thing {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x48];
    SVECTOR unk60;
    SVECTOR unk68;
} Thing;

typedef struct Unk800EC410 {
    s32 unk00;
    s32 unk04;
    void *unk08;
} Unk800EC410;

extern SVECTOR D_800F4BF0[3];
extern Unk800EC410 D_800EC410;
extern u8 D_800E7DC0[];

extern void func_80014AA4(SVECTOR *, SVECTOR *, s32, s32);
extern void func_80015524(Thing *, s32);
extern void Model_ProjectVerts_80016A80(Thing *);
extern void Model_Draw_80017CF4(void *, u8 *, Thing *);

void func_8013AF54(Thing *arg0) {
    s32 x;

    func_80014AA4(&arg0->unk60, &arg0->unk68, arg0->unk14, 0);
    x = D_800EC410.unk00;
    D_800F4BF0[0].vx = 0;
    D_800F4BF0[0].vy = x * 8;
    D_800F4BF0[0].vz = 0;
    D_800F4BF0[1].vx = 0;
    D_800F4BF0[1].vy = x * 32;
    D_800F4BF0[1].vz = 0;
    D_800F4BF0[2].vx = 0;
    D_800F4BF0[2].vy = -x * 64;
    D_800F4BF0[2].vz = 0;
    func_80015524(arg0, 1);
    Model_ProjectVerts_80016A80(arg0);
    Model_Draw_80017CF4(D_800EC410.unk08, D_800E7DC0, arg0);
}
