#include "ctx.h"
#include "game.h"

typedef struct Entry {
    s32 unk_00[5];
    s32 unk_14;
    s32 unk_18[22];
} Entry;

extern Entry D_8013F340_type28ShotModel[];
extern Game D_800EC410_game;
extern char D_800E7DC0_projVerts[];

extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void Matrix_FromDir_8001486C(void *, s32);
extern void func_80030E80(s32, void *);
extern void Model_PoseBones_800157A0(void *, s32);
extern void Model_ProjectVerts_80016A80(void *);
extern void Model_DrawEnvOrLit_80016EDC(void *, void *, void *);

void ZakoAI_Type28_DrawShot_8013D700(s32 arg0, s32 arg1) {
    s32 sp10[3];
    Entry *e;

    e = &D_8013F340_type28ShotModel[arg0];
    if (Obj_IsOffscreen_80051430((char *)e + 0x24, 0, 0) == 0) {
        sp10[2] = arg1 << 8;
        sp10[1] = arg1 << 8;
        sp10[0] = arg1 << 8;
        Matrix_FromDir_8001486C((char *)e + 0x60, e->unk_14);
        func_80030E80(e->unk_14, sp10);
        Model_PoseBones_800157A0(e, 3);
        Model_ProjectVerts_80016A80(e);
        Model_DrawEnvOrLit_80016EDC(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, e);
    }
}
