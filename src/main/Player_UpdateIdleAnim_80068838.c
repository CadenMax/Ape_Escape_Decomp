#include "ctx.h"
#include "player.h"
#include "game.h"

typedef struct UnkArgSub UnkArgSub;

typedef struct UnkArg80039E70 {
    UnkArgSub *unk0;
    s8 unk4[0xC];
} UnkArg80039E70;

typedef struct UnkEC410Entry {
    s8 unk0[16504];
} UnkEC410Entry;

typedef struct UnkB {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} UnkB;

typedef struct Unk6A20 {
    s8 pad0[0x10];
    s32 unk10;
    s32 unk14;
    s8 pad18[0xE0 - 0x18];
    s32 unkE0;
} Unk6A20;

typedef struct Scratch {
    s8 pad0[0x48];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
} Scratch;

typedef struct Struct800B4E30 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s8 pad10[0x24 - 0x10];
    UnkB *unk24;
    s8 pad28[0x34 - 0x28];
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s8 pad40[0x6C - 0x40];
    s16 unk6C;
    s8 pad6E[0x86 - 0x6E];
    s16 unk86;
} Struct800B4E30;

extern Struct800B4E30 *D_800B4E30_idleAnim;
extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern u8 D_800E7DC0_projVerts[];

extern void Player_CheckTransitions_80064A38(s32);
extern void Model_Draw_80017CF4(UnkEC410Entry *, s32 *, UnkArg80039E70 *);
extern void Matrix_FromDirUp_80014AA4(s32 *, s32 *, UnkB *, s32);
extern void Model_ProjectVerts_80016A80(Unk6A20 *);
extern void Effect_DrawGlowLine_8002022C(s32 *, s32 *, s32, s32);
extern void Model_PoseBones_800157A0(Unk6A20 *, s32);

// // Player_Update mode 10, the idle animation loaded into D_800B4E30_idleAnim after idleTimer reaches 0x385: runs its transition list, hands it Spike's position and frame, and draws its model.
void Player_UpdateIdleAnim_80068838(void) {
    Scratch *scr;
    s32 arg;
    u32 temp;

    scr = (Scratch *)0x1F800000;
    scr->unk48 = D_800B4E30_idleAnim->unk4;
    arg = D_800B4E30_idleAnim->unk8;
    scr->unk4C = arg;
    scr->unk50 = D_800B4E30_idleAnim->unkC;
    D_800EC2A0_player.animData = D_800B4E30_idleAnim->unk0;
    D_800EC2A0_player.animFrame++;
    D_800EC2A0_player.velX = 0;
    D_800EC2A0_player.velY = 0;
    D_800EC2A0_player.velZ = 0;
    Player_CheckTransitions_80064A38(arg);
    D_800B4E30_idleAnim->unk34 = D_800EC2A0_player.posX;
    D_800B4E30_idleAnim->unk38 = D_800EC2A0_player.posY;
    D_800B4E30_idleAnim->unk3C = D_800EC2A0_player.posZ;
    D_800B4E30_idleAnim->unk6C = D_800EC2A0_player.animFrame;
    Matrix_FromDirUp_80014AA4((s32 *)&D_800EC2A0_player.dir, (s32 *)&D_800EC2A0_player.up, D_800B4E30_idleAnim->unk24, 1);
    Model_PoseBones_800157A0((Unk6A20 *)((u8 *)D_800B4E30_idleAnim + 0x10), 1);
    Model_ProjectVerts_80016A80((Unk6A20 *)((u8 *)D_800B4E30_idleAnim + 0x10));
    Model_Draw_80017CF4((UnkEC410Entry *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, (s32 *)D_800E7DC0_projVerts,
                  (UnkArg80039E70 *)((u8 *)D_800B4E30_idleAnim + 0x10));
    if (D_800B4E30_idleAnim->unk86 == 5) {
        temp = D_800EC410_game.frame & 0x1F;
        if (temp >= 0x11U) {
            temp = 0x20 - temp;
        }
        Effect_DrawGlowLine_8002022C((s32 *)&D_800E7DC0_projVerts[0x268], (s32 *)&D_800E7DC0_projVerts[0x270], temp + 0x18, 0xFF8080);
    }
    scr->unk48 = D_800B4E30_idleAnim->unk4;
    scr->unk4C = D_800B4E30_idleAnim->unk8;
    scr->unk50 = D_800B4E30_idleAnim->unkC;
}
