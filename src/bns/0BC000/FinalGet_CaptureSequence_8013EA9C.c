#include "ctx.h"
#include "player.h"
#include "game.h"

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 pad10[2];
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Cam;

typedef struct {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[5];
    u8 unk9;
    u16 unkA;
    u16 unkC;
} State;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x60 - 0x30];
    u16 unk60;
    s16 pad62;
    u16 unk64;
} Obj;

typedef struct {
    u16 x, y, z, pad;
} Off;

extern State D_80142320_bossCtl;
extern Obj D_80142338_boss;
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
    Obj *o = &D_80142338_boss;

    if (D_80142320_bossCtl.unkA == 16) {
        o->unk24 = D_800EC2A0_player.posX + (((u16)D_800EC2A0_player.dir.vx << 16) >> 20);
        o->unk28 = D_800EC2A0_player.posY;
        o->unk2C = D_800EC2A0_player.posZ + (((u16)D_800EC2A0_player.dir.vz << 16) >> 20);
        sv.vx = o->unk24;
        sv.vy = o->unk28;
        sv.vz = o->unk2C;
        Effect_Spawn_80069918(0x113, &sv);
        Effect_SpawnRings_800702E4(&sv, D_80142250_captureRings, 1, 0, 0);
        Effect_SpawnRings_800702E4(&sv, D_80142250_captureRings + 0x54, 2, 3, 0);
        Camera_Shake_80048A20(0);
        Sound_PlaySE_800878D0(0x36);
        Sound_PlaySE_800878D0(0x39);
        Sound_PlaySE_800878D0(0x3B);
        Sound_PlaySE_800878D0(0x6C);
        c->unkA = o->unk24 + D_801422F8_captureEyeOffsets[D_80142320_bossCtl.unk9].x;
        c->unkC = o->unk28 + D_801422F8_captureEyeOffsets[D_80142320_bossCtl.unk9].y;
        c->unkE = o->unk2C + D_801422F8_captureEyeOffsets[D_80142320_bossCtl.unk9].z;
        c->unk12 = o->unk24;
        c->unk14 = o->unk28 - 0x80;
        c->unk16 = o->unk2C;
    }
    if (D_80142320_bossCtl.unk9 != 0) {
        c->unkA = (c->unkA * 7 + c->unk12) / 8;
        c->unkC = (c->unkC * 7 + c->unk14) / 8;
        c->unkE = (c->unkE * 7 + c->unk16) / 8;
    }
    if (D_80142320_bossCtl.unkC < 0x32 && D_80142320_bossCtl.unkA % 5 == 4) {
        Pad_Vibrate_8001418C(1, 0xC8, 3);
    }
    if (--D_80142320_bossCtl.unkA == 0) {
        D_80142320_bossCtl.unkA = 16;
        if (--D_80142320_bossCtl.unk9 == 0) {
            func_800A3820(&va, 0, 16);
            va.vx = D_800EC2A0_player.posX + (s16)D_800EC2A0_player.dir.vx / 16;
            va.vy = D_800EC2A0_player.posY;
            va.vz = D_800EC2A0_player.posZ + (s16)D_800EC2A0_player.dir.vz / 16;
            vb = va;
            Camera_StartCaptureShot_8004BCBC();
            Capture_StartEffects_8006C704(&vb);
            Sound_PlaySE_800878D0(0x6C);
            Camera_Shake_80048A20(1);
            D_80142320_bossCtl.unkA = 0xFFFF;
            D_80142320_bossCtl.unkC = 0;
        }
    }
    if (D_80142320_bossCtl.unk9 == 0) {
        D_80142320_bossCtl.unkC++;
        if (D_80142320_bossCtl.unkA == 0xFFD3) {
            Game_Transition_8005D130(0x1D, D_800EC410_game.room, D_800EC410_game.entrance);
        } else if (D_80142320_bossCtl.unkA == 0xFFD5) {
            D_800E6A7E_zako0Status = 1;
        } else if (D_80142320_bossCtl.unkA == 0xFFDF) {
            D_80142320_bossCtl.unk3 = 0;
        }
    }
}
