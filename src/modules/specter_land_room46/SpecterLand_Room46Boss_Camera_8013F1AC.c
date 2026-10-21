#include "ctx.h"
#include "player.h"
#include "room46boss.h"

typedef struct {
    SVECTOR eyeTarget;                  // camera eye target (Camera_EaseEye_80047484 reads scratchpad 0x00)
    SVECTOR atTarget;                   // camera look-at target (Camera_EaseAt_80047578 reads scratchpad 0x08)
    SVECTOR focus;                      // focus point (Spike, z capped at the boss)
} CamScratch;

extern Room46BossCtl D_80141880_bossCtl;
extern Room46BossBody D_80142260_bossBody;
extern Player D_800EC2A0_player;
extern s32 D_800EC2C4_playerPosX;
extern u16 D_800AE9D0_rand1;
extern s8 D_800EC392_heldGadget;
extern u8 D_800E69D6_camSlingshotAim;

extern void Camera_ResetFollowToEye_80049534(Room46BossCtl *);
extern void Sound_PlaySE_800878D0(s32);
extern void Slingshot_AimMarker_8004AF98(s32);
extern void Camera_EaseAt_80047578(s32, s32, s32, s32);
extern void Camera_EaseEye_80047484(s32, s32, s32, s32);

// Room 0x46 boss camera hook: frames Spike and the boss during the fight; returns 0 (normal camera) while the boss is dormant, and once the boss is gone from the frame Spike is at x < -0x180 (SE 4, Camera_ResetFollowToEye).
s32 SpecterLand_Room46Boss_Camera_8013F1AC(s32 cam) {
    CamScratch *scr = (CamScratch *)0x1F800000;
    Room46BossBody *ctx = &D_80142260_bossBody;
    s32 ofs;

    if (D_80141880_bossCtl.dormant != 0) {
        return 0;
    }

    if (ctx->active == 0) {
        if (D_80141880_bossCtl.camReleased != 0) {
            return 0;
        }

        if (D_800EC2C4_playerPosX < -0x180) {
            D_80141880_bossCtl.camReleased = 1;
            Camera_ResetFollowToEye_80049534(&D_80141880_bossCtl);
            Sound_PlaySE_800878D0(4);
        }
    }

    if (D_80141880_bossCtl.camReleased != 0) {
        return 0;
    }

    scr->focus.vx = D_800EC2A0_player.posX;
    scr->focus.vy = D_800EC2A0_player.posY - 0x80;
    scr->focus.vz = D_800EC2A0_player.posZ;

    if (ctx->posZ < D_800EC2A0_player.posZ) {
        scr->focus.vz = ctx->posZ;
    }

    scr->atTarget.vy = -0xA00;
    scr->eyeTarget.vx = ((D_800EC2A0_player.posX - 0x600) * 3) / 2 + 0x600;
    scr->eyeTarget.vy = ctx->posY - 0x44C;
    scr->eyeTarget.vz = scr->focus.vz - 0x640;
    scr->atTarget.vx = (D_800EC2A0_player.posX - 0x600) / 2 + 0x600;
    scr->atTarget.vz = scr->eyeTarget.vz + 0xBB8;

    if (D_80141880_bossCtl.state == 0xD) {
        scr->eyeTarget.vz = scr->eyeTarget.vz + 0x320;
    } else if (((D_80141880_bossCtl.state == 4) || (D_80141880_bossCtl.state == 8)) &&
               (ctx->posZ < D_800EC2A0_player.posZ)) {
        scr->eyeTarget.vz = scr->eyeTarget.vz + 0x400;
        scr->atTarget.vz = scr->atTarget.vz + 0x400;
        scr->atTarget.vy = scr->atTarget.vy + 0x258;
    } else if (D_80141880_bossCtl.state == 0x14) {
        scr->eyeTarget.vz = scr->eyeTarget.vz - 0x400;
    } else if (D_80141880_bossCtl.state == 0x18) {
        ofs = -0x258;

        if (ctx->posX < D_800EC2C4_playerPosX) {
            ofs = 0x258;
        }

        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        scr->atTarget.vx = scr->atTarget.vx + ((ofs - ctx->velX * 8) + ((D_800AE9D0_rand1 >> 8) - 0x80));
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        scr->eyeTarget.vx = scr->eyeTarget.vx + ((ctx->velX * 8 - ofs) + ((D_800AE9D0_rand1 >> 8) - 0x80));
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        scr->eyeTarget.vz = scr->eyeTarget.vz + (D_800AE9D0_rand1 >> 8);
    } else if (D_80141880_bossCtl.state == 0x19) {
        if (D_80141880_bossCtl.stateTimer >= 0x49) {
            scr->eyeTarget.vz = scr->eyeTarget.vz + 0x400;
            scr->atTarget.vy = scr->atTarget.vy - 0x100;
        } else {
            scr->eyeTarget.vz = scr->eyeTarget.vz - 0x200;
        }
    }

    scr->eyeTarget.vx = (scr->eyeTarget.vx < 0x80) ? 0x80 : ((scr->eyeTarget.vx > 0xB80) ? 0xB80 : scr->eyeTarget.vx);

    if ((D_800EC392_heldGadget == 3) && (D_800E69D6_camSlingshotAim != 1)) {
        Slingshot_AimMarker_8004AF98(cam);
    }

    Camera_EaseAt_80047578(cam, 8, 0x18, 0x10);
    Camera_EaseEye_80047484(cam, 8, 0x18, 8);
    return 1;
}
