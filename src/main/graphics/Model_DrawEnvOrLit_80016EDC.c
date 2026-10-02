#include "ctx.h"

typedef struct UnkArgSub {
    s8 unk0[0xA];
    u16 unkA;                           // probably 'draw env-mapped' (nonzero picks Model_EnvMapUVs + Model_DrawEnvMap)
} UnkArgSub;

typedef struct UnkArg80039E70 {
    UnkArgSub *model;                   // model header
    s8 unk4[0xC];
} UnkArg80039E70;

extern void Model_EnvMapUVs_80016BB4(UnkArg80039E70 *);
extern void Model_Draw_80017CF4(void *, void *, UnkArg80039E70 *);
extern void Model_DrawEnvMap_8001CE74(void *, void *, UnkArg80039E70 *);

void Model_DrawEnvOrLit_80016EDC(void *ot, void *verts, UnkArg80039E70 *mdl) {
    if (mdl->model->unkA != 0) {
        Model_EnvMapUVs_80016BB4(mdl);
        Model_DrawEnvMap_8001CE74(ot, verts, mdl);
    } else {
        Model_Draw_80017CF4(ot, verts, mdl);
    }
}
