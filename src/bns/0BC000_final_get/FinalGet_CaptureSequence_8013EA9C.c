#include "ctx.h"
#include "finalget.h"
#include "player.h"
#include "game.h"

typedef struct {
    u8 pad0[0xA];
    s16 eyeX;                           // 0x0A CameraActor.eye.vx
    s16 eyeY;                           // 0x0C CameraActor.eye.vy
    s16 eyeZ;                           // 0x0E CameraActor.eye.vz
    u8 pad10[2];
    s16 atX;                            // 0x12 CameraActor.at.vx
    s16 atY;                            // 0x14 CameraActor.at.vy
    s16 atZ;                            // 0x16 CameraActor.at.vz
} Cam;

typedef struct {
    u16 x, y, z, pad;
} Off;

extern FinalGetCtl D_80142320_bossCtl;
extern FinalGetBoss D_80142338_boss;
extern Player D_800EC2A0_player;
extern Off D_801422F8_captureEyeOffsets[];
extern u8 D_80142250_captureRings[];
extern Game D_800EC410_game;
extern s16 D_800E6A7E_zako0Status;

extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, s32);
extern void Camera_Shake_80048A20(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void func_800A3820(void *, s32, s32);
extern void Camera_StartCaptureShot_8004BCBC(void);
extern void Capture_StartEffects_8006C704(VECTOR *);
extern void Game_Transition_8005D130(s32, s32, s32);

void FinalGet_CaptureSequence_8013EA9C(Cam *c) {
    SVECTOR sv;
    VECTOR vb;
    VECTOR va;
    FinalGetBoss *o = &D_80142338_boss;

    if (D_80142320_bossCtl.captureFrames == 16) {
        o->posX = D_800EC2A0_player.posX + (((u16)D_800EC2A0_player.dir.vx << 16) >> 20);
        o->posY = D_800EC2A0_player.posY;
        o->posZ = D_800EC2A0_player.posZ + (((u16)D_800EC2A0_player.dir.vz << 16) >> 20);
        sv.vx = o->posX;
        sv.vy = o->posY;
        sv.vz = o->posZ;
        Effect_Spawn_80069918(0x113, &sv);
        Effect_SpawnRings_800702E4(&sv, D_80142250_captureRings, 1, 0, 0);
        Effect_SpawnRings_800702E4(&sv, D_80142250_captureRings + 0x54, 2, 3, 0);
        Camera_Shake_80048A20(0);
        Sound_PlaySE_800878D0(0x36);
        Sound_PlaySE_800878D0(0x39);
        Sound_PlaySE_800878D0(0x3B);
        Sound_PlaySE_800878D0(0x6C);
        c->eyeX = o->posX + D_801422F8_captureEyeOffsets[D_80142320_bossCtl.captureRounds].x;
        c->eyeY = o->posY + D_801422F8_captureEyeOffsets[D_80142320_bossCtl.captureRounds].y;
        c->eyeZ = o->posZ + D_801422F8_captureEyeOffsets[D_80142320_bossCtl.captureRounds].z;
        c->atX = o->posX;
        c->atY = o->posY - 0x80;
        c->atZ = o->posZ;
    }
    if (D_80142320_bossCtl.captureRounds != 0) {
        c->eyeX = (c->eyeX * 7 + c->atX) / 8;
        c->eyeY = (c->eyeY * 7 + c->atY) / 8;
        c->eyeZ = (c->eyeZ * 7 + c->atZ) / 8;
    }
    if (D_80142320_bossCtl.captureCount < 0x32 && D_80142320_bossCtl.captureFrames % 5 == 4) {
        Pad_Vibrate_8001418C(1, 0xC8, 3);
    }
    if (--D_80142320_bossCtl.captureFrames == 0) {
        D_80142320_bossCtl.captureFrames = 16;
        if (--D_80142320_bossCtl.captureRounds == 0) {
            func_800A3820(&va, 0, 16);
            va.vx = D_800EC2A0_player.posX + (s16)D_800EC2A0_player.dir.vx / 16;
            va.vy = D_800EC2A0_player.posY;
            va.vz = D_800EC2A0_player.posZ + (s16)D_800EC2A0_player.dir.vz / 16;
            vb = va;
            Camera_StartCaptureShot_8004BCBC();
            Capture_StartEffects_8006C704(&vb);
            Sound_PlaySE_800878D0(0x6C);
            Camera_Shake_80048A20(1);
            D_80142320_bossCtl.captureFrames = 0xFFFF;
            D_80142320_bossCtl.captureCount = 0;
        }
    }
    if (D_80142320_bossCtl.captureRounds == 0) {
        D_80142320_bossCtl.captureCount++;
        if (D_80142320_bossCtl.captureFrames == 0xFFD3) {
            Game_Transition_8005D130(0x1D, D_800EC410_game.room, D_800EC410_game.entrance);
        } else if (D_80142320_bossCtl.captureFrames == 0xFFD5) {
            D_800E6A7E_zako0Status = 1;
        } else if (D_80142320_bossCtl.captureFrames == 0xFFDF) {
            D_80142320_bossCtl.drawDefeated = 0;
        }
    }
}
