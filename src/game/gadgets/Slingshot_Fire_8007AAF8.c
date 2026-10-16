#include "ctx.h"
#include "game.h"
#include "gadget.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

typedef struct Struct800EC2C4 {
    s32 x;
    s32 y;
    s32 z;
    u8 pad0C[0x30];
    Vec3s16 dir;                        // Player.dir (+0x60)
} Struct800EC2C4;

typedef struct Struct800EC2A0 {
    u8 pad00[0x24];
    s32 posX;                           // Player.posX
    s32 posY;                           // Player.posY
    s32 posZ;                           // Player.posZ
} Struct800EC2A0;

extern Struct800EC2C4 D_800EC2C4_playerPosX;
extern u8 D_800EC2BC_playerRootTrans;
extern Game D_800EC410_game;
extern Gadgets D_800F51E0_gadgets;
extern u8 D_800E69D6_camSlingshotAim;

extern Vec3s16 *Target_FindAlongDir_8007CE5C(void *, Vec3s16 *, s32);
extern void VectorNormalSS(Vec3s16 *, Vec3s16 *);
extern void PlayerShot_Fire_80085700(void *, Vec3s16 *, s32);

void Slingshot_Fire_8007AAF8(void) {
    Vec3s16 toTarget;
    Vec3s16 aimDir;
    s32 mode;
    Vec3s16 *target;
    Struct800EC2A0 *p;

    mode = SHOT_NORMAL;
    switch (D_800F51E0_gadgets.slingAmmoType) {
    case 1:
        if (D_800F51E0_gadgets.slingAmmoFlash != 0) {
            mode = SHOT_FLASH;
            if (D_800EC410_game.level != 0x20 && D_800EC410_game.gameMode != 0x13) {
                D_800F51E0_gadgets.slingAmmoFlash--;
            }
        }
        break;
    case 2:
        if (D_800F51E0_gadgets.slingAmmoGuided != 0) {
            mode = SHOT_GUIDED;
            if (D_800EC410_game.level != 0x20 && D_800EC410_game.gameMode != 0x13) {
                D_800F51E0_gadgets.slingAmmoGuided--;
            }
        }
        break;
    }
    if (D_800E69D6_camSlingshotAim == 1) {
        aimDir.x = D_800EC410_game.cameraAt.vx - D_800EC410_game.cameraEye.vx;
        aimDir.y = D_800EC410_game.cameraAt.vy - D_800EC410_game.cameraEye.vy;
        aimDir.z = D_800EC410_game.cameraAt.vz - D_800EC410_game.cameraEye.vz;
        VectorNormalSS(&aimDir, &aimDir);
        PlayerShot_Fire_80085700(&D_800EC2BC_playerRootTrans, &aimDir, mode);
    } else {
        target = Target_FindAlongDir_8007CE5C(&D_800EC2C4_playerPosX, &D_800EC2C4_playerPosX.dir, 0x190);
        if (target != 0) {
            p = (Struct800EC2A0 *)((u8 *)&D_800EC2C4_playerPosX - 0x24);
            toTarget.x = target->x - p->posX;
            toTarget.y = target->y - p->posY;
            toTarget.z = target->z - p->posZ;
            VectorNormalSS(&toTarget, &toTarget);
            PlayerShot_Fire_80085700((u8 *)&D_800EC2C4_playerPosX - 8, &toTarget, mode);
        } else {
            PlayerShot_Fire_80085700((u8 *)&D_800EC2C4_playerPosX - 8, &D_800EC2C4_playerPosX.dir, mode);
        }
    }
}
