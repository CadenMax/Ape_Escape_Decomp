#include "ctx.h"
#include "player.h"
#include "game.h"

typedef struct UnkArgSub {
    s8 unk0[4];
    u16 unk4;
} UnkArgSub;

typedef struct UnkArg80039E70 {
    UnkArgSub *unk0;
    s8 unk4[12];
} UnkArg80039E70;

typedef struct UnkE9D20 {
    s32 unk0[8];
} UnkE9D20;

extern UnkArg80039E70 D_800EC120_gadgetModels[];
extern Player D_800EC2A0_player;
extern UnkE9D20 D_800E9D20_boneMats[];
extern UnkE9D20 D_800F47F0_poseMats[];
extern s32 D_800E7DC0_projVerts;
extern Game D_800EC410_game;

extern void Model_ProjectRigid_800161E0(UnkArg80039E70 *, UnkE9D20 *, s32 *);
extern void RCCar_SetSignalOrigin_8006D01C(UnkE9D20 *);
extern void Model_Draw_80017CF4(u32 *, s32 *, UnkArg80039E70 *);

void RCCar_DrawRemote_80099D24(void) {
    Model_ProjectRigid_800161E0(&D_800EC120_gadgetModels[D_800EC2A0_player.heldGadget],
                  &D_800E9D20_boneMats[D_800EC120_gadgetModels[D_800EC2A0_player.heldGadget].unk0->unk4],
                  &D_800E7DC0_projVerts);
    RCCar_SetSignalOrigin_8006D01C(&D_800F47F0_poseMats[D_800EC120_gadgetModels[D_800EC2A0_player.heldGadget].unk0->unk4]);
    Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts,
                  &D_800EC120_gadgetModels[D_800EC2A0_player.heldGadget]);
}
