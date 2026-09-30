#include "ctx.h"
#include "game.h"

typedef struct Entry80140938 {
    u8 unk00[0x14];
    s32 unk14;
    u8 unk18[0x58];
} Entry80140938;

extern Entry80140938 D_80144190_type28ShotModel[];
extern u8 D_800E7DC0_projVerts[];
extern Game D_800EC410_game;

extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void Matrix_FromDir_8001486C(void *, s32);
extern void func_80030E80(s32, void *);
extern void Model_PoseBones_800157A0(void *, s32);
extern void Model_ProjectVerts_80016A80(void *);
extern void Model_DrawEnvOrLit_80016EDC(void *, void *, void *);

void ZakoAI_Type28_DrawShot_80140938(s32 arg0, s32 arg1) {
    s32 sp10[3];
    Entry80140938 *ptr;

    ptr = &D_80144190_type28ShotModel[arg0];
    if (Obj_IsOffscreen_80051430((u8 *)ptr + 0x24, 0, 0) == 0) {
        sp10[2] = arg1 << 8;
        sp10[1] = arg1 << 8;
        sp10[0] = arg1 << 8;
        Matrix_FromDir_8001486C((u8 *)ptr + 0x60, ptr->unk14);
        func_80030E80(ptr->unk14, sp10);
        Model_PoseBones_800157A0(ptr, 3);
        Model_ProjectVerts_80016A80(ptr);
        Model_DrawEnvOrLit_80016EDC(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, ptr);
    }
}
