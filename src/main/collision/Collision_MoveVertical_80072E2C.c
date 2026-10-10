#include "ctx.h"
#include "player.h"
#include "game.h"
#include "rccar.h"

typedef struct {
    s32 x;                              // CollisionShape.x
    s32 y;                              // CollisionShape.y
    s32 z;                              // CollisionShape.z
    s32 moveX;                          // CollisionShape.moveX
    s32 moveY;                          // CollisionShape.moveY
    s32 moveZ;                          // CollisionShape.moveZ
    s32 unk18;
    s32 unk1C;
    u16 unk20;
    u16 height;                         // CollisionShape.height
    s32 unk24;
    s32 unk28;
    s32 contact;                        // CollisionShape.contact
} Struct72E2C;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} ScratchA;

typedef struct {
    s16 source;                         // 0x00 -1 no floor node or room object found (Ground_GetHeight_80043420 resets it; it is left as 0/1 when the heightmap beats the one found), 0 floor node, 1 room object (Ground_FindFloor_8004D8E0)
    s16 unk2;
    u16 shape;                          // 0x04 shape word
} ScratchB;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern RCCar D_800F5AE0_rcCar;
extern Struct72E2C *D_800B2198_collisionPrev;

extern void Player_SetState_80064268(s32 arg0);
extern void Sound_PlaySE_800878D0(s32);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern s32 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);
extern void Cd_PlayXA_80011F6C(s32);
extern void RCCar_Remove_8009954C(void);
extern void Player_Damage_8005E720(s32);

s32 Collision_MoveVertical_80072E2C(Struct72E2C *shape, s32 ownerType, s32 arg2) {
    ScratchB *groundInfo = (ScratchB *)0x1F8003F0;
    ScratchA *spA = (ScratchA *)0x1F8000F0;
    Vec3s pos;
    s32 ground;
    s32 y;
    s32 dy;
    u16 surface;

    D_800EC410_game.skipAreaFloor = 1;
    ground = Ground_GetHeight_80043420(shape->x, (shape->y + shape->moveY) - ((s16)shape->height / 2), shape->z);
    spA->unkC = ground;
    y = shape->y;
    dy = shape->moveY;
    if (ground < y + dy) {
        shape->moveY = ground - y;
        shape->y = spA->unkC;
    } else {
        shape->y = y + (dy + arg2);
    }

    if (shape->y - D_800B2198_collisionPrev->y < -0xFF) {
        shape->x = D_800B2198_collisionPrev->x;
        shape->y = D_800B2198_collisionPrev->y;
        shape->z = D_800B2198_collisionPrev->z;
        shape->moveZ = 0;
        shape->moveX = 0;
        shape->moveY = D_800B2198_collisionPrev->moveY;
        if (ownerType == 1) {
            surface = 0;
            if (groundInfo->source == ownerType) {
                surface = groundInfo->shape & 0xFF;
            }
            if (shape->contact != 0 && (D_800EC2A0_player.stateFlags & 0xF0) != 0xE0 &&
                D_800EC2A0_player.state != 0x23 && D_800EC2A0_player.state != 0x4A &&
                D_800EC2A0_player.state != 0x2D && surface != 0x24 && surface != 0x25 &&
                D_800EC410_game.room != 0x44) {
                if (D_800EC410_game.level != 0x20) {
                    Player_Damage_8005E720(5);
                } else {
                    Player_SetState_80064268(0x22);
                    if (D_800EC410_game.frame & 1) {
                        Cd_PlayXA_80011F6C(0xD);
                    } else {
                        Cd_PlayXA_80011F6C(0xF);
                    }
                }
            }
        } else if (ownerType == 2) {
            RCCar_Remove_8009954C();
            Sound_PlaySE_800878D0(0x79);
            pos.x = D_800F5AE0_rcCar.posX;
            pos.y = D_800F5AE0_rcCar.posY;
            pos.z = D_800F5AE0_rcCar.posZ;
            Effect_Spawn_80069918(0x102, &pos);
        }
    }
    return 0;
}

//  PAL runtime evidence (Ancient Plain, 2026-09-10): a write watchpoint at
// 0x800EC2C8 reached this function with s0=0x800EC2C4. The idle control hit
// 0x80072EE0 (the shape->y = spA->unkC store); an R1 jump also hit 0x80072EEC
// (the y + dy + arg2 assignment). This supports a vertical-position role
// for this invocation, not a name for the whole function or every caller.
// See experiments/runtime/README.md and its recorded jump evidence.
//
