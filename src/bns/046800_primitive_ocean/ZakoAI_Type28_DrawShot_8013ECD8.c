#include "ctx.h"
#include "game.h"

typedef struct {
    u8 unk00[0x14];
    s32 boneMats;                       // 0x14 MATRIX * (Zako.boneMats offset)
    u8 unk18[0x0C];
    u8 pos[0x3C];                       // 0x24 position (posX/Y/Z; the byte array runs on to 0x5F) passed to Obj_IsOffscreen_80051430 as the VECTOR *pos
    u8 dir[0x10];                       // 0x60 facing (Zako.dir offset), the shot's normalised velocity
} Actor;

typedef struct {
    u8 pad[0x4078];
} Item;

extern Actor D_801417F8_type28ShotModel[];
extern Game D_800EC410_game;
extern u8 D_800E7DC0_projVerts[];

extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void Matrix_FromDir_8001486C(void *, s32);
extern void func_80030E80(s32, void *);
extern void Model_PoseBones_800157A0(Actor *, s32);
extern void Model_ProjectVerts_80016A80(Actor *);
extern void Model_DrawEnvOrLit_80016EDC(Item *, u8 *, Actor *);

void ZakoAI_Type28_DrawShot_8013ECD8(s32 slot, s32 size) {
    s32 scale[3];
    Actor *self;

    self = &D_801417F8_type28ShotModel[slot];
    if (Obj_IsOffscreen_80051430(self->pos, 0, 0) == 0) {
        scale[0] = scale[1] = scale[2] = size << 8;
        Matrix_FromDir_8001486C(self->dir, self->boneMats);
        func_80030E80(self->boneMats, scale);
        Model_PoseBones_800157A0(self, 3);
        Model_ProjectVerts_80016A80(self);
        Model_DrawEnvOrLit_80016EDC((Item *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, self);
    }
}
