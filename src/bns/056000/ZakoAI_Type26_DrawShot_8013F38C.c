#include "ctx.h"
#include "game.h"

typedef struct Foo {
    char unk00[0x14];
    s32 unk14;
    char unk18[0x70 - 0x18];
} Foo;

extern Foo D_80141380_type26ShotModel[];
extern Game D_800EC410_game;
extern s32 D_800E7DC0_projVerts;

extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void Matrix_FromDir_8001486C(void *, s32);
extern void func_80030E80(s32, void *);
extern void Model_PoseBones_800157A0(void *, s32);
extern void Model_ProjectVerts_80016A80(void *);
extern void Model_DrawEnvOrLit_80016EDC(void *, void *, void *);

void ZakoAI_Type26_DrawShot_8013F38C(s32 arg0, s32 arg1) {
    s32 sp10[3];
    Foo *s0;
    s32 v0;

    s0 = &D_80141380_type26ShotModel[arg0];
    if (Obj_IsOffscreen_80051430((void *)((u8 *)s0 + 0x24), 0, 0) == 0) {
        v0 = arg1 << 8;
        sp10[2] = v0;
        sp10[1] = v0;
        sp10[0] = v0;
        Matrix_FromDir_8001486C((void *)((u8 *)s0 + 0x60), s0->unk14);
        func_80030E80(s0->unk14, sp10);
        Model_PoseBones_800157A0(s0, 3);
        Model_ProjectVerts_80016A80(s0);
        Model_DrawEnvOrLit_80016EDC(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, s0);
    }
}
