#include "ctx.h"
#include "game.h"

typedef struct Thing {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ u8 pad18[0x0C];
    /* 0x24 */ u8 unk24[0x3C];
    /* 0x60 */ u8 unk60[0x10];
} Thing; /* size 0x70 */

extern Thing D_80141240_type28ShotModel[];
extern Game D_800EC410_game;
extern u8 D_800E7DC0_projVerts[];

extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void Matrix_FromDir_8001486C(void *, s32);
extern void func_80030E80(s32, s32 *);
extern void Model_PoseBones_800157A0(Thing *, s32);
extern void Model_ProjectVerts_80016A80(Thing *);
extern void Model_DrawEnvOrLit_80016EDC(void *, void *, Thing *);

void ZakoAI_Type28_DrawShot_80140024(s32 arg0, s32 arg1) {
    s32 sp10[3];
    Thing *thing;

    thing = &D_80141240_type28ShotModel[arg0];
    if (Obj_IsOffscreen_80051430(thing->unk24, 0, 0) == 0) {
        sp10[2] = arg1 << 8;
        sp10[1] = arg1 << 8;
        sp10[0] = arg1 << 8;
        Matrix_FromDir_8001486C(thing->unk60, thing->unk14);
        func_80030E80(thing->unk14, sp10);
        Model_PoseBones_800157A0(thing, 3);
        Model_ProjectVerts_80016A80(thing);
        Model_DrawEnvOrLit_80016EDC(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, thing);
    }
}
