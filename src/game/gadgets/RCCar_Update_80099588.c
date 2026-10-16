#include "ctx.h"
#include "player.h"
#include "game.h"
#include "pad.h"
#include "rccar.h"

typedef struct Vec8 {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec8;

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

typedef struct Unk8005815CSub {
    s32 x;                              // CollisionShape.x (position)
    s32 y;                              // CollisionShape.y
    s32 z;                              // CollisionShape.z
    s32 moveX;                          // CollisionShape.moveX (velocity)
    s32 moveY;                          // CollisionShape.moveY
    s32 moveZ;                          // CollisionShape.moveZ
    SVECTOR unk18;                      // set to the car's dir here; include/collision.h keeps it as pad18
    s16 radius;                         // CollisionShape.radius (radius)
    s16 height;                         // CollisionShape.height (height)
    s16 unk24;
    s16 flags;                          // CollisionShape.flags (collision flags)
} Unk8005815CSub;

typedef struct Scratch99588 {
    u8 pad0[8];
    u16 colFlags;                       // scratchpad hit record colFlags
    u16 unkA;
    u16 slopeX;                         // scratchpad hit record slopeX
    u16 slopeZ;                         // scratchpad hit record slopeZ
} Scratch99588;

extern RCCar D_800F5AE0_rcCar;
extern Player D_800EC2A0_player;
extern Pad D_800E53E0_pad;
extern Game D_800EC410_game;
extern s32 D_800F5B10_rcCarMoveX;
extern s32 D_800F5B18_rcCarMoveZ;
extern u8 D_800F5B40_rcCarDir[];

extern void Sound_PlaySE_800878D0(s32);
extern s32 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern Unk8005815CSub *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);
extern s32 Room_AreaAt_80079858(s32, s32, s32);
extern s32 Gadget_CanUse_8007CAA8(s32);
extern void RCCar_Remove_8009954C(void);
extern void Effect_SpawnZigzag_80070BD0(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void PlayerShot_Fire_80085700(void *, Vec3s16 *, s32);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern void Vec_TurnTowardXZ_80066CF0(void *, void *, s32);
extern s32 Math_StepToward_800463C4(s32, s32, s32);
extern void memset(void *, s32, s32);

// The RC Car (gadget 7) while it is out: Game_InGame calls it on every non-exit frame
// while D_800F5B50_rcCarActive (= rcCar.active) is set and freezeFlags & 1 is
// clear. It drives D_800F5AE0_rcCar from the right stick (magnitude
// D_800E53E0_pad+0x182, direction +0x19C) with gravity, registers an attack
// shape (Collision_Set type 6) while it moves fast enough, spawns effect 4
// every other frame while its speed is changing, and removes it (effect 0x102,
// SE 0x79) on a floor whose colFlags have bit 0 and type < 4, after 0x1F
// frames in water (area kind 1), or on contact 0xB (which also fires
// PlayerShot_Fire mode 6).
void RCCar_Update_80099588(void) {
    Vec3s16 pos;
    Vec8 shotPos;
    Vec8 tmp;
    Scratch99588 *scr;
    Unk8005815CSub *p;
    s32 y;
    s32 vx;
    s32 vz;
    s32 idx;
    s32 state;
    s32 dx;
    s32 dz;
    s32 nx;
    s32 nz;

    if (D_800F5AE0_rcCar.active == 0) {
        return;
    }
    if (D_800F5AE0_rcCar.moveY < -0xE) {
        D_800F5AE0_rcCar.moveY = -0xE;
    }
    D_800F5AE0_rcCar.moveY += 7;
    if (D_800F5AE0_rcCar.spawnTimer > 0) {
        D_800F5AE0_rcCar.spawnTimer--;
        D_800F5AE0_rcCar.moveX = (s16)D_800EC2A0_player.dir.vx >> 8;
        D_800F5AE0_rcCar.moveZ = (s16)D_800EC2A0_player.dir.vz >> 8;
        return;
    }

    y = Ground_GetHeight_80043420(D_800F5AE0_rcCar.posX, D_800F5AE0_rcCar.posY, D_800F5AE0_rcCar.posZ);
    if (D_800F5AE0_rcCar.posY >= y) {
        scr = (Scratch99588 *)0x1F8003F0;
        D_800F5AE0_rcCar.yAxis.vy = 0x200;
        D_800F5AE0_rcCar.yAxis.vx = -(s16)scr->slopeX;
        D_800F5AE0_rcCar.yAxis.vz = -(s16)scr->slopeZ;
        VectorNormalSS(&D_800F5AE0_rcCar.yAxis, &D_800F5AE0_rcCar.yAxis);
        if (scr->colFlags & 1) {
            idx = (scr->colFlags >> 1) & 7;
            if (idx < 4) {
                if (idx >= 0) {
                    pos.x = D_800F5AE0_rcCar.posX;
                    pos.y = D_800F5AE0_rcCar.posY;
                    pos.z = D_800F5AE0_rcCar.posZ;
                    Effect_Spawn_80069918(0x102, &pos);
                    RCCar_Remove_8009954C();
                    Sound_PlaySE_800878D0(0x79);
                }
            }
        }
    }

    if (Gadget_CanUse_8007CAA8(7) != 0 && D_800EC2A0_player.heldGadget == 7 && D_800EC2A0_player.cookies > 0) {
        if (D_800F5AE0_rcCar.posY >= y) {
            state = D_800EC410_game.playerMode;
            if (state < 4 && state != 0) {
                vx = 0;
                vz = 0;
            } else {
                if (D_800E53E0_pad.rightMag != 0) {
                    Vec_TurnTowardXZ_80066CF0(&D_800E53E0_pad.rightWorld, &D_800F5B40_rcCarDir, 0x155);
                }
                vx = D_800F5AE0_rcCar.dir.vx * D_800E53E0_pad.rightMag / 12288;
                vz = D_800F5AE0_rcCar.dir.vz * D_800E53E0_pad.rightMag / 12288;
            }
            dx = (s16)((Scratch99588 *)0x1F8003F0)->slopeX;
            dz = (s16)((Scratch99588 *)0x1F8003F0)->slopeZ;
            if (dx < -0x200 || dx > 0x200) {
                vx = D_800F5B10_rcCarMoveX + 0xE00 / dx;
            }
            if (dz < -0x200 || dz > 0x200) {
                vz = D_800F5B18_rcCarMoveZ + 0xE00 / dz;
            }
        } else {
            vx = D_800F5AE0_rcCar.moveX;
            vz = D_800F5AE0_rcCar.moveZ;
        }
        if (D_800F5AE0_rcCar.moveX * D_800F5AE0_rcCar.moveX + D_800F5AE0_rcCar.moveZ * D_800F5AE0_rcCar.moveZ >= 0x385) {
            p = Collision_AllocShape_80072280();
            if (p != 0) {
                p->x = D_800F5AE0_rcCar.posX;
                p->y = D_800F5AE0_rcCar.posY - ((s16)D_800F5AE0_rcCar.height / 2);
                p->z = D_800F5AE0_rcCar.posZ;
                p->radius = 0x50;
                p->unk18 = D_800F5AE0_rcCar.dir;
                p->unk24 = 0x22;
                p->flags = 0x201;
                Collision_Set_80071EA4(6, p, &D_800F5AE0_rcCar);
            }
        }
    } else {
        vx = 0;
        vz = 0;
    }

    D_800F5AE0_rcCar.prevArea = D_800F5AE0_rcCar.area;
    D_800F5AE0_rcCar.area = Room_AreaAt_80079858(D_800F5AE0_rcCar.posX, D_800F5AE0_rcCar.posY, D_800F5AE0_rcCar.posZ);
    if ((D_800F5AE0_rcCar.area >> 12) == 1) {
        pos.x = D_800F5AE0_rcCar.posX;
        pos.y = D_800F5AE0_rcCar.posY;
        pos.z = D_800F5AE0_rcCar.posZ;
        if ((D_800F5AE0_rcCar.prevArea >> 12) != (D_800F5AE0_rcCar.area >> 12)) {
            Effect_Spawn_80069918(0x100, &pos);
            Sound_PlaySE_800878D0(0x72);
            D_800F5AE0_rcCar.areaTimer = 0;
        }
        D_800F5AE0_rcCar.areaTimer++;
        if ((s16)D_800F5AE0_rcCar.areaTimer >= 0x1F) {
            Effect_Spawn_80069918(0x102, &pos);
            Sound_PlaySE_800878D0(0x79);
            RCCar_Remove_8009954C();
        } else if ((D_800EC410_game.frame & 7) == 0) {
            Effect_SpawnZigzag_80070BD0(&D_800F5AE0_rcCar.posX, 1, 0, 0x60);
        }
    }

    if ((D_800F5AE0_rcCar.contact >> 28) == 0xB) {
        Sound_PlaySE_800878D0(0x79);
        shotPos.x = D_800F5AE0_rcCar.posX;
        shotPos.y = D_800F5AE0_rcCar.posY;
        shotPos.z = D_800F5AE0_rcCar.posZ;
        Effect_Spawn_80069918(0x102, &shotPos);
        tmp.x = 0;
        tmp.y = 0;
        tmp.z = 0;
        PlayerShot_Fire_80085700(&shotPos, (Vec3s16 *)&tmp, 6);
        RCCar_Remove_8009954C();
    }

    if (D_800F5AE0_rcCar.moveY < -7) {
        D_800F5AE0_rcCar.moveX = (D_800F5AE0_rcCar.moveX + vx) >> 2;
        D_800F5AE0_rcCar.moveZ = (D_800F5AE0_rcCar.moveZ + vz) >> 2;
        return;
    }

    nx = Math_StepToward_800463C4(D_800F5AE0_rcCar.moveX, vx, 4);
    nz = Math_StepToward_800463C4(D_800F5AE0_rcCar.moveZ, vz, 4);
    D_800F5AE0_rcCar.moveX = nx;
    D_800F5AE0_rcCar.moveZ = nz;
    if (((nx != vx) | (nz != vz)) != 0 && (D_800EC410_game.frame & 1) == 0) {
        memset(&tmp, 0, 8);
        tmp.x = D_800F5AE0_rcCar.posX;
        tmp.y = D_800F5AE0_rcCar.posY;
        tmp.z = D_800F5AE0_rcCar.posZ;
        shotPos = tmp;
        Effect_Spawn_80069918(4, &shotPos);
    }
}
