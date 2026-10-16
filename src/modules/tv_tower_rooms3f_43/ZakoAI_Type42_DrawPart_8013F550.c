#include "ctx.h"
#include "game.h"

typedef struct Obj70 {
    s32 unk00[5];
    s32 boneMats;                       // MATRIX * per bone
    s32 unk18[3];
    s32 pos[15];                        // position (posX/Y/Z as s32)
    s32 dir[4];                         // facing
} Obj70;

extern Obj70 D_80144690_type42Parts[];
extern Game D_800EC410_game;
extern s32 D_800E7DC0_projVerts;

extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void Matrix_FromDir_8001486C(void *, s32);
extern void Model_PoseBones_800157A0(Obj70 *, s32);
extern void Model_ProjectVerts_80016A80(Obj70 *);
extern void Model_DrawEnvOrLit_80016EDC(OtBuf *, s32 *, Obj70 *);

void ZakoAI_Type42_DrawPart_8013F550(s32 idx) {
    Obj70 *obj;

    obj = &D_80144690_type42Parts[idx];
    if (Obj_IsOffscreen_80051430(obj->pos, 0, 0) == 0) {
        Matrix_FromDir_8001486C(obj->dir, obj->boneMats);
        Model_PoseBones_800157A0(obj, 3);
        Model_ProjectVerts_80016A80(obj);
        Model_DrawEnvOrLit_80016EDC((OtBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, obj);
    }
}
