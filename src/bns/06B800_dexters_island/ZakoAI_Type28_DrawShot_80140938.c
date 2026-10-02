#include "ctx.h"
#include "game.h"

typedef struct Entry80140938 {
    u8 unk00[0x14];
    s32 boneMats;                       // 0x14 MATRIX * (Zako.boneMats offset)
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

void ZakoAI_Type28_DrawShot_80140938(s32 idx, s32 scale) {
    s32 scl[3];
    Entry80140938 *shot;

    shot = &D_80144190_type28ShotModel[idx];
    if (Obj_IsOffscreen_80051430((u8 *)shot + 0x24, 0, 0) == 0) {
        scl[2] = scale << 8;
        scl[1] = scale << 8;
        scl[0] = scale << 8;
        Matrix_FromDir_8001486C((u8 *)shot + 0x60, shot->boneMats);
        func_80030E80(shot->boneMats, scl);
        Model_PoseBones_800157A0(shot, 3);
        Model_ProjectVerts_80016A80(shot);
        Model_DrawEnvOrLit_80016EDC(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, shot);
    }
}
