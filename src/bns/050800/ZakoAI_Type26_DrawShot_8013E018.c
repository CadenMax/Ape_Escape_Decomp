#include "ctx.h"
#include "game.h"

typedef struct Obj {
    u8 unk00[0x14];
    s32 unk14;
    u8 unk18[0x58];
} Obj;

extern Obj D_80142270_type26ShotModel[];
extern Game D_800EC410_game;
extern u8 D_800E7DC0_projVerts[];

extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void Matrix_FromDir_8001486C(void *, s32);
extern void func_80030E80(s32, s32 *);
extern void Model_PoseBones_800157A0(Obj *, s32);
extern void Model_ProjectVerts_80016A80(Obj *);
extern void Model_DrawEnvOrLit_80016EDC(void *, void *, Obj *);

void ZakoAI_Type26_DrawShot_8013E018(s32 arg0, s32 arg1) {
    s32 sp10[3];
    Obj *obj = &D_80142270_type26ShotModel[arg0];
    if (Obj_IsOffscreen_80051430((u8 *)obj + 0x24, 0, 0) == 0) {
        sp10[2] = arg1 << 8;
        sp10[1] = arg1 << 8;
        sp10[0] = arg1 << 8;
        Matrix_FromDir_8001486C((u8 *)obj + 0x60, obj->unk14);
        func_80030E80(obj->unk14, sp10);
        Model_PoseBones_800157A0(obj, 3);
        Model_ProjectVerts_80016A80(obj);
        Model_DrawEnvOrLit_80016EDC(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, obj);
    }
}
