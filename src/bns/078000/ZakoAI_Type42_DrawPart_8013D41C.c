#include "ctx.h"
#include "game.h"

typedef struct Thing {
    /* 0x00 */ u8 unk00[0x14];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ u8 unk18[0x0C];
    /* 0x24 */ u8 unk24[0x3C];
    /* 0x60 */ u8 unk60[0x10];
} Thing;

typedef struct Elem {
    u8 unk00[0x4078];
} Elem;

extern Thing D_80141788_type42Parts[];
extern Game D_800EC410_game;
extern u8 D_800E7DC0_projVerts[];

extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void Matrix_FromDir_8001486C(void *, s32);
extern void Model_PoseBones_800157A0(Thing *, s32);
extern void Model_ProjectVerts_80016A80(Thing *);
extern void Model_DrawEnvOrLit_80016EDC(Elem *, u8 *, Thing *);

void ZakoAI_Type42_DrawPart_8013D41C(s32 arg0) {
    Thing *thing;

    thing = &D_80141788_type42Parts[arg0];
    if (Obj_IsOffscreen_80051430(thing->unk24, 0, 0) == 0) {
        Matrix_FromDir_8001486C(thing->unk60, thing->unk14);
        Model_PoseBones_800157A0(thing, 3);
        Model_ProjectVerts_80016A80(thing);
        Model_DrawEnvOrLit_80016EDC((Elem *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, thing);
    }
}
