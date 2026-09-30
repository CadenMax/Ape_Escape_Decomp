#include "ctx.h"
#include "game.h"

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
    Vec3s16 unk3C;
} Struct800EC2C4;

typedef struct Struct800EC2A0 {
    u8 pad00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Struct800EC2A0;

typedef struct Struct800F51E0 {
    u8 pad0[0xA0];
    u8 unkA0;
    u8 unkA1;
    u8 unkA2;
} Struct800F51E0;

extern Struct800EC2C4 D_800EC2C4_playerPosX;
extern u8 D_800EC2BC;
extern Game D_800EC410_game;
extern Struct800F51E0 D_800F51E0_gadgets;
extern u8 D_800E69D6_camSlingshotAim;

extern Vec3s16 *Target_FindAlongDir_8007CE5C(void *, Vec3s16 *, s32);
extern void func_80030200(Vec3s16 *, Vec3s16 *);
extern void PlayerShot_Fire_80085700(void *, Vec3s16 *, s32);

void Slingshot_Fire_8007AAF8(void) {
    Vec3s16 sp10;
    Vec3s16 sp18;
    s32 mode;
    Vec3s16 *temp;
    Struct800EC2A0 *p;

    mode = 1;
    switch (D_800F51E0_gadgets.unkA0) {
    case 1:
        if (D_800F51E0_gadgets.unkA1 != 0) {
            mode = 2;
            if (D_800EC410_game.level != 0x20 && D_800EC410_game.gameMode != 0x13) {
                D_800F51E0_gadgets.unkA1--;
            }
        }
        break;
    case 2:
        if (D_800F51E0_gadgets.unkA2 != 0) {
            mode = 3;
            if (D_800EC410_game.level != 0x20 && D_800EC410_game.gameMode != 0x13) {
                D_800F51E0_gadgets.unkA2--;
            }
        }
        break;
    }
    if (D_800E69D6_camSlingshotAim == 1) {
        sp18.x = D_800EC410_game.cameraAt.vx - D_800EC410_game.cameraEye.vx;
        sp18.y = D_800EC410_game.cameraAt.vy - D_800EC410_game.cameraEye.vy;
        sp18.z = D_800EC410_game.cameraAt.vz - D_800EC410_game.cameraEye.vz;
        func_80030200(&sp18, &sp18);
        PlayerShot_Fire_80085700(&D_800EC2BC, &sp18, mode);
    } else {
        temp = Target_FindAlongDir_8007CE5C(&D_800EC2C4_playerPosX, &D_800EC2C4_playerPosX.unk3C, 0x190);
        if (temp != 0) {
            p = (Struct800EC2A0 *)((u8 *)&D_800EC2C4_playerPosX - 0x24);
            sp10.x = temp->x - p->unk24;
            sp10.y = temp->y - p->unk28;
            sp10.z = temp->z - p->unk2C;
            func_80030200(&sp10, &sp10);
            PlayerShot_Fire_80085700((u8 *)&D_800EC2C4_playerPosX - 8, &sp10, mode);
        } else {
            PlayerShot_Fire_80085700((u8 *)&D_800EC2C4_playerPosX - 8, &D_800EC2C4_playerPosX.unk3C, mode);
        }
    }
}
