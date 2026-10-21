#include "ctx.h"
#include "player.h"
#include "camera.h"

typedef struct Obj {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[4];
    void *owner;                        // 0x08 collision owner of the projectile's shape (Spike)
    u8 padC[0x12];
    s16 velY;                           // 0x1E projectile velocity y
    u8 pad20[0xA];
    s16 unk2A;
    s16 collFlags;                      // 0x2C flags copied into the projectile's collision shape each frame
} Obj;

typedef struct Vec {
    s16 vx;
    s16 vy;
    s16 vz;
} Vec;

typedef struct Entry {
    s32 shape;                          // 0x00 collision shape of the kind-6 blast
    Obj *proj;                          // 0x04 its projectile (D_800F5440_projectiles slot)
    s32 target;                         // 0x08 lock-on target (SlingLockOn.target), 0 = none
    Vec pos;
    u8 kind;                            // 0x12 shot kind (SHOT_*, include/gadget.h), 7 = spent pellet falling, 0 = free
    u8 timer;                           // 0x13 frame counter of kinds 6 and 7
    u8 pad14[8];
} Entry;

typedef struct Cam {
    u8 pad0[0x260];
    s16 cameraEyeX;                     // 0x260 Game.cameraEye.vx
    s16 cameraEyeY;                     // 0x262 Game.cameraEye.vy
    s16 cameraEyeZ;                     // 0x264 Game.cameraEye.vz
} Cam;

extern Entry D_800BF3C0_playerShots[];
extern CameraCtl D_800E6990_cameraCtl;
extern Cam D_800F4410_gameHi;
extern Player D_800EC2A0_player;

extern Obj *Projectile_Alloc_80084B98(void);
extern void Projectile_SetLife_80084C88(Obj *, s32);
extern void VectorNormalSS(void *, SVECTOR *);
extern void Projectile_Set_80084C18(Obj *, void *, SVECTOR *, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Effect_Spawn_80069918(s32, void *);
extern void Projectile_SetHitEffect_80084D48(Obj *, s32, s32, s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Camera_Shake_80048A20(s32);
extern void Effect_SpawnGlow_8006EDD8(void *, s32, s32, s32);
extern void Projectile_SetTrail_80084C44(Obj *, s32);

s32 PlayerShot_Spawn_80085324(SVECTOR *pos, void *dir, s32 kind, s32 lockOn) {
    SVECTOR v;
    Entry *e;
    Obj *o;
    s32 i;
    s32 da = 0, db = 1; // dead: flow deletes these; they only raise loop.c's insn count so the jump-table address is not hoisted

    e = D_800BF3C0_playerShots;
    for (i = 3; i >= 0; i--, e++) {
        da += db; db += da;
        da += db; db += da;
        da += db; db += da;
        da += db; db += da;
        da += db; db += da;
        da += db; db += da;
        da += db; db += da;
        da += db; db += da;
        da += db; db += da;
        da += db; db += da;
        da += db; db += da;
        da += db; db += da;
        da += db; db += da;
        da += db; db += da;

        if (e->kind != 0) {
            continue;
        }

        o = Projectile_Alloc_80084B98();
        if (o == 0) {
            break;
        }

        e->proj = o;
        e->target = lockOn;
        e->kind = kind;
        Projectile_SetLife_80084C88(o, 0x1E);
        e->pos.vx = pos->vx;
        e->pos.vy = pos->vy;
        e->pos.vz = pos->vz;

        if (D_800E6990_cameraCtl.slingshotAim == 1) {
            e->pos.vx = D_800F4410_gameHi.cameraEyeX;
            e->pos.vz = D_800F4410_gameHi.cameraEyeZ;
            e->pos.vy = D_800F4410_gameHi.cameraEyeY;

            if (kind == 5) {
                e->pos.vy = D_800F4410_gameHi.cameraEyeY + 0x20;
            }
        }

        VectorNormalSS(dir, &v);
        v.vx = v.vx / 20;
        v.vy = v.vy / 20;
        v.vz = v.vz / 20;
        Projectile_Set_80084C18(o, &e->pos, &v, 0);

        switch (kind) {
        case 4:
            Sound_PlaySE_800878D0(0x76);

            if (D_800E6990_cameraCtl.slingshotAim != 1) {
                Effect_Spawn_80069918(0x10B, &e->pos);
            }

            o->unk2A = 0xD04;
            o->collFlags = 0x201;
            Projectile_SetHitEffect_80084D48(o, 0x111, 0x5F, 0x22);
            Pad_Vibrate_8001418C(1, 0x6E, 4);
            break;
        default:
        case 1:
            o->unk2A = 0xD02;
            o->collFlags = 0x201;
            Projectile_SetHitEffect_80084D48(o, 0x111, 0x5F, 0x22);
            Pad_Vibrate_8001418C(1, 0x6E, 4);
            break;
        case 5:
            o->unk2A = 0x836;
            o->collFlags = 0x203;
            Sound_PlaySE_800878D0(0x77);
            Camera_Shake_80048A20(0);
            Pad_Vibrate_8001418C(1, 0xF0, 5);
            Projectile_SetHitEffect_80084D48(o, 4, 0x79, 0x79);
            Projectile_SetLife_80084C88(o, 0x1E);
            o->velY -= 0x20;
            break;
        case 2:
            o->unk2A = 0xE36;
            o->collFlags = 0x203;
            Projectile_SetHitEffect_80084D48(o, 4, 0x79, 0x79);
            Pad_Vibrate_8001418C(1, 0x6E, 4);
            break;
        case 3:
            o->unk2A = 0xF24;
            o->collFlags = 0x202;
            Projectile_SetHitEffect_80084D48(o, 0x112, 0x4F, 0x4F);

            if (lockOn != 0) {
                o->velY = -0x3C;
                Projectile_SetLife_80084C88(o, 0x5A);
            }

            Pad_Vibrate_8001418C(1, 0x6E, 4);
            break;
        case 6:
            o->unk2A = 0xE36;
            o->collFlags = 0x203;
            Projectile_SetHitEffect_80084D48(o, 0, 0xFF, 0xFF);
            e->timer = 0;
            Effect_SpawnGlow_8006EDD8(pos, 0, 0x1D6, 0);
            break;
        }

        if (D_800E6990_cameraCtl.slingshotAim != 1) {
            Projectile_SetTrail_80084C44(o, 0);
        }

        o->owner = &D_800EC2A0_player;
        o->unk3 = 2;
        return 1;
    }

    return 0;
}
