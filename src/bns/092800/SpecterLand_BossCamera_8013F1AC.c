#include "ctx.h"
#include "player.h"

typedef struct {
    /* 0x00 */ SVECTOR unk00;
    /* 0x08 */ SVECTOR unk08;
    /* 0x10 */ SVECTOR unk10;
} CamScratch;

typedef struct {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 pad02[10];
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ u8 pad10[15];
    /* 0x1F */ u8 unk1F;
} PlayerState;

typedef struct {
    /* 0x00 */ u8 pad00[0x24];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ u8 pad30[0x54];
    /* 0x84 */ u8 unk84;
    /* 0x85 */ u8 pad85[3];
    /* 0x88 */ s16 unk88;
} CamCtx;

extern PlayerState D_80141880_bossCtl;
extern CamCtx D_80142260_bossBody;
extern Player D_800EC2A0_player;
extern s32 D_800EC2C4_playerPosX;
extern u16 D_800AE9D0_rand1;
extern s8 D_800EC392_heldGadget;
extern u8 D_800E69D6_camSlingshotAim;

extern void Camera_ResetFollowToEye_80049534(PlayerState *);
extern void Sound_PlaySE_800878D0(s32);
extern void func_8004AF98(s32);
extern void Camera_EaseAt_80047578(s32, s32, s32, s32);
extern void Camera_EaseEye_80047484(s32, s32, s32, s32);

// Room 0x46 stage-actor camera hook: frames Spike and the boss during the fight; returns 0 (normal camera) before it and after Spike leaves the arena.
s32 SpecterLand_BossCamera_8013F1AC(s32 arg0) {
    CamScratch *scr = (CamScratch *)0x1F800000;
    CamCtx *ctx = &D_80142260_bossBody;
    s32 ofs;

    if (D_80141880_bossCtl.unk00 != 0) {
        return 0;
    }
    if (ctx->unk84 == 0) {
        if (D_80141880_bossCtl.unk1F != 0) {
            return 0;
        }
        if (D_800EC2C4_playerPosX < -0x180) {
            D_80141880_bossCtl.unk1F = 1;
            Camera_ResetFollowToEye_80049534(&D_80141880_bossCtl);
            Sound_PlaySE_800878D0(4);
        }
    }
    if (D_80141880_bossCtl.unk1F != 0) {
        return 0;
    }

    scr->unk10.vx = D_800EC2A0_player.posX;
    scr->unk10.vy = D_800EC2A0_player.posY - 0x80;
    scr->unk10.vz = D_800EC2A0_player.posZ;
    if (ctx->unk2C < D_800EC2A0_player.posZ) {
        scr->unk10.vz = ctx->unk2C;
    }
    scr->unk08.vy = -0xA00;
    scr->unk00.vx = ((D_800EC2A0_player.posX - 0x600) * 3) / 2 + 0x600;
    scr->unk00.vy = ctx->unk28 - 0x44C;
    scr->unk00.vz = scr->unk10.vz - 0x640;
    scr->unk08.vx = (D_800EC2A0_player.posX - 0x600) / 2 + 0x600;
    scr->unk08.vz = scr->unk00.vz + 0xBB8;

    if (D_80141880_bossCtl.unk01 == 0xD) {
        scr->unk00.vz = scr->unk00.vz + 0x320;
    } else if (((D_80141880_bossCtl.unk01 == 4) || (D_80141880_bossCtl.unk01 == 8)) &&
               (ctx->unk2C < D_800EC2A0_player.posZ)) {
        scr->unk00.vz = scr->unk00.vz + 0x400;
        scr->unk08.vz = scr->unk08.vz + 0x400;
        scr->unk08.vy = scr->unk08.vy + 0x258;
    } else if (D_80141880_bossCtl.unk01 == 0x14) {
        scr->unk00.vz = scr->unk00.vz - 0x400;
    } else if (D_80141880_bossCtl.unk01 == 0x18) {
        ofs = -0x258;
        if (ctx->unk24 < D_800EC2C4_playerPosX) {
            ofs = 0x258;
        }
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        scr->unk08.vx = scr->unk08.vx + ((ofs - ctx->unk88 * 8) + ((D_800AE9D0_rand1 >> 8) - 0x80));
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        scr->unk00.vx = scr->unk00.vx + ((ctx->unk88 * 8 - ofs) + ((D_800AE9D0_rand1 >> 8) - 0x80));
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        scr->unk00.vz = scr->unk00.vz + (D_800AE9D0_rand1 >> 8);
    } else if (D_80141880_bossCtl.unk01 == 0x19) {
        if (D_80141880_bossCtl.unk0C >= 0x49) {
            scr->unk00.vz = scr->unk00.vz + 0x400;
            scr->unk08.vy = scr->unk08.vy - 0x100;
        } else {
            scr->unk00.vz = scr->unk00.vz - 0x200;
        }
    }

    scr->unk00.vx = (scr->unk00.vx < 0x80) ? 0x80 : ((scr->unk00.vx > 0xB80) ? 0xB80 : scr->unk00.vx);

    if ((D_800EC392_heldGadget == 3) && (D_800E69D6_camSlingshotAim != 1)) {
        func_8004AF98(arg0);
    }
    Camera_EaseAt_80047578(arg0, 8, 0x18, 0x10);
    Camera_EaseEye_80047484(arg0, 8, 0x18, 8);
    return 1;
}
