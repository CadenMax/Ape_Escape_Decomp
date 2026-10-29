#ifndef RCCAR_H
#define RCCAR_H

// The RC Car (gadget 7): the single object D_800F5AE0_rcCar, 0x7C bytes (the
// last field used is the u16 at 0x7A; the next symbol, D_800F5B60_cutsceneReq, starts at
// +0x80). RCCar_Spawn_80099440 creates it, RCCar_Update_80099588 drives it,
// RCCar_Draw_80099BC0 draws it and RCCar_Remove_8009954C removes it. The first 0x60
// bytes are the object header shared with the player (include/player.h) and
// the monkeys (include/monkey.h); the names there match where the car uses the slot, and the
// slots it never uses are unkXX (runtime: experiments/runtime/evidence/exp-rccar-header-slots*.json). Several fields are
// also reached through absolute aliases, which stay as they are:
// D_800F5B04_rcCarPosX = posX, D_800F5B10_rcCarMoveX = moveX, D_800F5B18_rcCarMoveZ = moveZ, D_800F5B38_rcCarFloorObj = floorObj,
// D_800F5B40_rcCarDir = dir, D_800F5B50_rcCarActive = active. Evidence: docs/rc-car.md.
typedef struct RCCar {
    s32 unk00;                  // 0x00 player-header slot, unused by the car: no access while it spawns and drives
                                //      (runtime evidence/exp-rccar-header-slots*.json); none in the 1999 prototype
                                //      either
    u8 pad04[0xC];              // 0x04 the shared object layout's SkinnedModel slots (colours/prims/bones); no access
                                //      in retail or the 1999 prototype
    u8 *unk10;                  // 0x10 unused by the car (same evidence as unk00); none in the 1999 prototype either
    s32 unk14;                  // 0x14 unused by the car (same evidence as unk00); none in the 1999 prototype either
    s32 unk18;                  // 0x18 unused by the car (same evidence as unk00); none in the 1999 prototype either
    s16 unk1C[3];               // 0x1C unused by the car (same evidence as unk00); none in the 1999 prototype either
    s32 posX;               // 0x24 position (also the start of the collision shape, alias D_800F5B04_rcCarPosX)
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C
    s32 moveX;              // 0x30 velocity: stick * dir, eased by Math_StepToward_800463C4 (alias D_800F5B10_rcCarMoveX)
    s32 moveY;              // 0x34 +7 per frame (gravity), floored at -0xE
    s32 moveZ;              // 0x38 (alias D_800F5B18_rcCarMoveZ)
    SVECTOR unk3C;              // 0x3C never written; only read inside Collision_Update's whole-shape copy to
                                //      D_800B2198_collisionPrev (runtime evidence/exp-rccar-header-slots*.json); none
                                //      in the 1999 prototype either
    s16 radius;                 // 0x44 collision radius (0x40 at spawn)
    s16 height;             // 0x46 collision height (0x40 at spawn); RCCar_Update places its attack collision shape at posY - height / 2
    s16 unk48;              // 0x48 none in the 1999 prototype either
    s16 unk4A;                  // 0x4A shape-flags slot: never written for the car; only read inside Collision_Update's
                                //      whole-shape copy (same evidence); none in the 1999 prototype either
    s16 collNode;           // 0x4C collision node index (Collision_Set)
    s16 collLife;               // 0x4E collision-shape life (CollisionShape.life, shape+0x2A): Collision_Set writes 0 for the type-2 car shape; unused by the car
    u32 contact;            // 0x50 bits 28-31 kind of object touching (0xB = hit: the car blows up)
    u8 pad54[4];            // 0x54 inside the collision shape (CollisionShape.unk30, the shape starts at posX): read
                            //      only by Collision_Update_800724DC's whole-shape copy for the RC Car (type 2); none
                            //      in the 1999 prototype either
    s16 floorObj;               // 0x58 room object under the car (-1 = none; Collision_FindObjUnder, alias D_800F5B38_rcCarFloorObj)
    u16 pad5A;                  // 0x5A inside the collision shape (CollisionShape bytes 0x36-0x37, the padding after floorObj; the shape starts at posX):
                                //      read only by Collision_Update_800724DC's whole-shape copy for the RC Car (type
                                //      2); none in the 1999 prototype either
    u16 unk5C;                  // 0x5C unused by the car (same evidence as unk00); none in the 1999 prototype either
    u16 pad5E;                  // 0x5E the shared object layout's SkinnedModel slot (animId); no access in retail or
                                //      the 1999 prototype
    SVECTOR dir;            // 0x60 facing direction (the player's at spawn, turned by the right stick; alias D_800F5B40_rcCarDir)
    SVECTOR yAxis;             // 0x68 the model's Y axis (world down at rest; y grows down): the ground normal (-slopeX, 0x200, -slopeZ) normalised
    s32 active;             // 0x70 1 while the car is out (alias D_800F5B50_rcCarActive)
    u16 prevArea;           // 0x74 last frame's area
    u16 area;               // 0x76 Room_AreaAt_80079858(pos); area kind (>> 12) 1 = water
    s16 spawnTimer;         // 0x78 10 at spawn; while > 0 the car is not driven and cannot be re-spawned
    u16 areaTimer;          // 0x7A frames in an area of kind 1; the car blows up at 0x1F
} RCCar;

// src/game/gadgets/rc_car.c
extern void RCCar_Spawn_80099440(s32 x, s32 y, s32 z);
extern void RCCar_Remove_8009954C(void);
extern void RCCar_Update_80099588(void);
extern void RCCar_Draw_80099BC0(void);
extern void RCCar_DrawRemote_80099D24(void);

// Globals other files use too. One defined in C is defined in the file that owns it; the rest live in the image's disassembly.
extern RCCar D_800F5AE0_rcCar;
extern s32 D_800F5B50_rcCarActive;

#endif
