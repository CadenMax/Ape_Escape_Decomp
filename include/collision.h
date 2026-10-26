#ifndef COLLISION_H
#define COLLISION_H

// The collision node list. Evidence: docs/engine.md.
//
// D_800BBE60_collisionNodes[256] is the node pool (Collision_Init_80071D9C clears it). Collision_Set_80071EA4
// takes a free node (Collision_AllocNode_8007203C) and appends it to the active list D_800B21B8_collisionHead ..
// D_800B21BC_collisionTail; Collision_Remove_80072078(shape) unlinks it again. Collision_Update_800724DC (called by Game_InGame on non-exit frames unless playerMode is 8 or 0xD or freezeFlags & 1) walks
// the list and runs the test for each node's type.

// A collision shape (0x38 bytes; Collision_Update_800724DC copies one whole to D_800B2198_collisionPrev).
// For the player, the monkeys and the RC Car it is the object itself from +0x24 (posX) on, so an object's
// collNode (+0x4C) is the shape's `node` and its contact word (+0x50) the shape's `contact`
// (include/rccar.h has the same fields at +0x24 .. +0x58).
typedef struct CollisionShape {
    s32 x;                  // 0x00 position (Collision_GetCenter_80077C88 derives the centre from it and the type)
    s32 y;                  // 0x04
    s32 z;                  // 0x08
    s32 moveX;              // 0x0C velocity
    s32 moveY;              // 0x10
    s32 moveZ;              // 0x14
    SVECTOR dir;            // 0x18 the attack's unit direction (the hitter's facing / travel direction), written by the shape's
                            //      owner; Zako_ApplyKnockback_8005242C knocks the hit monkey back along it, DashHoop_Update_800987C0
                            //      pushes Spike along it
    s16 radius;             // 0x20 radius (types 16 ring: the ring radius)
    s16 height;             // 0x22 height (type 16 ring: the ring's half width)
    s16 attack;              // 0x24 read in a different role per type: the item id for Item_Collect_80078A78 (type 9,
                            //      Item_CheckPickup_80078918); otherwise shifted << 12 into the contact word of the shape it
                            //      touches (Collision_SphereVsBodies_80077F48, Collision_UpdateAttack_800780E8,
                            //      Collision_RingVsPlayer_80077D78); stage modules
                            //      read it through Collision_GetShape_800721D0
    s16 flags;              // 0x26 bit 14 = type-8 attacks ignore this type-3 body (Collision_UpdateAttack_800780E8); bit 15 = moves the player /
                            //      RC Car it pushes (set by Collision_Set_80071EA4 for type 3, read by Collision_PushBodies_8007780C)
    s16 node;               // 0x28 the node's index (the owner's collNode)
    u16 life;               // 0x2A frames an attack shape lives (types 6-8, 12-17: 1 at Collision_Set, counted down
                            //      each frame, freed at 0); 0 for a body
    u32 contact;            // 0x2C 0 each frame, else (hitter type << 28) | hitter node; 0xB = hit by an attack
    s32 unk30;              // 0x30
    s16 floorObj;           // 0x34 room object under it (Collision_FindObjUnder_80079328); -1 each frame for types 1/2
    u8 pad36[2];            // 0x36
} CollisionShape;

// The head of an object that keeps one hit sphere near the player (the twin AddHitSphere functions of the boss
// modules: TVTower_AddAttackShape_8013D3EC, FinalGet_AddHitSphere_8013D1FC, SpecterLand_Room56Boss_AddHitSphere_8013D33C,
// ZakoAI_Type6C_BeamHitSphere_8013DB34): the shape, 0 while the player is far, and the position it is placed at.
typedef struct HitSphereObj {
    CollisionShape *shape;  // 0x0 from Collision_AllocShape_80072280; 0 when the player is out of range
    s16 x;                  // 0x4 position, copied into the shape each frame
    s16 y;                  // 0x6
    s16 z;                  // 0x8
} HitSphereObj;

// The owner object a node points back to (the player, a monkey, the RC Car...): only the fields the
// collision code touches.
typedef struct CollisionOwner {
    u8 pad00[0x4C];
    s16 collNode;           // 0x4C index of its node (Collision_Set_80071EA4 for types 1-5)
    u8 pad4E[2];
    u32 contact;            // 0x50 bits 28-31 kind of object touching it
} CollisionOwner;

// A collision node: D_800BBE60_collisionNodes[256], 0x14 bytes each; D_800B21B8_collisionHead is the first
// active one. Types: 1 player, 2 RC Car, 3-5 pushing bodies (Collision_PushBodies_8007780C), 6-8 / 12-15
// attacks (Collision_UpdateAttack_800780E8), 9 item pickup (Item_CheckPickup_80078918), 10/11 inert,
// 16 ring vs player (Collision_RingVsPlayer_80077D78), 17 sphere vs bodies (Collision_SphereVsBodies_80077F48).
typedef struct CollisionNode {
    s16 type;               // 0x00 node type (1 player, 2 RC Car, 3-5 bodies, 6-8/12-17 attacks, 9 item, 10/11 inert), -1 = free
    s16 id;                 // 0x02 index in D_800BBE60_collisionNodes (set by Collision_AllocNode_8007203C), -1 = free
    CollisionShape *shape;  // 0x04 the shape (Collision_Remove_80072078 finds the node by it)
    CollisionOwner *owner;  // 0x08 the owning object or 0
    struct CollisionNode *next; // 0x0C next active node
    struct CollisionNode *prev; // 0x10 previous active node
} CollisionNode;

extern CollisionShape *Collision_AllocShape_80072280(void);
extern s32 Collision_GetType_80072214(s32);

#endif
