#include "ctx.h"
#include "game.h"

typedef struct Unk70 {
    unsigned char unk00[0x14];
    s32 unk14;
    unsigned char unk18[0x58];
} Unk70;

typedef struct UnkBig {
    unsigned char unk00[0x4078];
} UnkBig;

extern Unk70 D_80141E40_type3FParts[];
extern Game D_800EC410_game;
extern s32 D_800E7DC0_projVerts;

extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void Matrix_FromDir_8001486C(void *, s32);
extern void Model_PoseBones_800157A0(Unk70 *, s32);
extern void Model_ProjectVerts_80016A80(Unk70 *);
extern void Model_DrawEnvOrLit_80016EDC(UnkBig *, s32 *, Unk70 *);

void ZakoAI_Type3F_DrawPart_8013D208(s32 arg0) {
    Unk70 *sp;

    sp = &D_80141E40_type3FParts[arg0];
    if (Obj_IsOffscreen_80051430(&sp->unk14 + 4, 0, 0) == 0) {
        Matrix_FromDir_8001486C(&sp->unk18[0x48], sp->unk14);
        Model_PoseBones_800157A0(sp, 3);
        Model_ProjectVerts_80016A80(sp);
        Model_DrawEnvOrLit_80016EDC((UnkBig *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, sp);
    }
}
