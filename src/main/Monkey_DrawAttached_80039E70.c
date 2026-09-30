#include "ctx.h"
#include "game.h"

typedef struct UnkE9D20 {
    s32 unk0[8];
} UnkE9D20;

typedef struct UnkEC410Entry {
    s8 unk0[16504];
} UnkEC410Entry;

typedef struct UnkArgSub {
    s8 unk0[4];
    u16 unk4;
} UnkArgSub;

typedef struct UnkArg80039E70 {
    UnkArgSub *unk0;
} UnkArg80039E70;

extern UnkE9D20 D_800E9D20_boneMats[];
extern s32 D_800E7DC0_projVerts;
extern Game D_800EC410_game;

extern void Model_ProjectRigid_800161E0(UnkArg80039E70 *, UnkE9D20 *, s32 *);
extern void Model_Draw_80017CF4(UnkEC410Entry *, s32 *, UnkArg80039E70 *);

void Monkey_DrawAttached_80039E70(UnkArg80039E70 *arg0) {
    Model_ProjectRigid_800161E0(arg0, &D_800E9D20_boneMats[arg0->unk0->unk4], &D_800E7DC0_projVerts);
    Model_Draw_80017CF4((UnkEC410Entry *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, arg0);
}
