#include "ctx.h"
#include "player.h"

typedef struct UnkA {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 vertCount;                      // 0x06 vertex count of Spike's model
} UnkA;

typedef struct UnkB {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 tx;                             // 0x14 MATRIX t[0]
    s32 ty;                             // 0x18 MATRIX t[1]
    s32 tz;                             // 0x1C MATRIX t[2]
} UnkB;

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

extern Player D_800EC2A0_player;
extern s32 D_800E7DC0_projVerts;
extern s32 *D_800EC418_gameOt;

extern void Anim_DecodeFrame_80014D90(Player *);
extern void Matrix_FromDirYAxis_80014AA4(s32 *, s32 *, UnkB *, s32);
extern void ScaleMatrixL(UnkB *, Vec3 *);
extern void Model_BuildBoneMats_80015524(Player *, s32);
extern void Model_ProjectVerts_80016A80(Player *);
extern void Model_RainbowColours_8001D4C8(s32 *, u16);
extern void Model_DrawRainbow_8001D550(s32 *, s32 *, Player *);

// Player modes 12/13: while flyWarpTimer < 8, animates Spike and scales his bones (x/z shrink, y stretch by flyWarpTimer) before drawing. Called by Player_UpdateWarpIn_80068B3C and Player_UpdateWarpOut_80068B7C.
void Player_DrawWarp_80068A50(void) {
    Vec3 scale;
    s16 timer;
    s32 t;

    timer = D_800EC2A0_player.flyWarpTimer;
    if (timer < 8) {
        Anim_DecodeFrame_80014D90(&D_800EC2A0_player);
        Matrix_FromDirYAxis_80014AA4((s32 *)&D_800EC2A0_player.dir, (s32 *)&D_800EC2A0_player.yAxis, (UnkB *)D_800EC2A0_player.boneMats, 0);
        t = 0x1000 - (timer << 9);
        scale.x = t;
        scale.y = (timer << 11) + 0x1000;
        scale.z = t;
        ScaleMatrixL((UnkB *)D_800EC2A0_player.boneMats, &scale);
        ((UnkB *)D_800EC2A0_player.boneMats)->tx = 0;
        ((UnkB *)D_800EC2A0_player.boneMats)->ty = timer << 5;
        ((UnkB *)D_800EC2A0_player.boneMats)->tz = 0;
        Model_BuildBoneMats_80015524(&D_800EC2A0_player, 7);
        Model_ProjectVerts_80016A80(&D_800EC2A0_player);
        Model_RainbowColours_8001D4C8(&D_800E7DC0_projVerts, ((UnkA *)D_800EC2A0_player.model)->vertCount);
        Model_DrawRainbow_8001D550(D_800EC418_gameOt, &D_800E7DC0_projVerts, &D_800EC2A0_player);
    }
}
