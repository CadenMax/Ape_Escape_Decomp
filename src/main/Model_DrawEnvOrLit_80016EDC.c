#include "ctx.h"

typedef struct UnkArgSub {
    s8 unk0[0xA];
    u16 unkA;
} UnkArgSub;

typedef struct UnkArg80039E70 {
    UnkArgSub *unk0;
    s8 unk4[0xC];
} UnkArg80039E70;

extern void Model_EnvMapUVs_80016BB4(UnkArg80039E70 *);
extern void Model_Draw_80017CF4(void *, void *, UnkArg80039E70 *);
extern void Model_DrawEnvMap_8001CE74(void *, void *, UnkArg80039E70 *);

void Model_DrawEnvOrLit_80016EDC(void *arg0, void *arg1, UnkArg80039E70 *arg2) {
    if (arg2->unk0->unkA != 0) {
        Model_EnvMapUVs_80016BB4(arg2);
        Model_DrawEnvMap_8001CE74(arg0, arg1, arg2);
    } else {
        Model_Draw_80017CF4(arg0, arg1, arg2);
    }
}
