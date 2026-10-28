#ifndef ZAKOSHOTS_H
#define ZAKOSHOTS_H

// Per-type projectile and effect pools of the BNS stage overlays. A zako type
// that fires shots or scatters pieces keeps a small overlay-local pool, with a
// FindFree function that scans it from the top down for a slot whose "live"
// field is 0, and (usually) a frame hook (Zako_AddFrameHook_800575A8) that
// moves every live slot. The same zako type has the same pool layout in every
// overlay that carries it. Evidence: docs/zako.md, "Per-type pools".

// One shot of zako type 0x42 (Specter's Factory 078000 D_80141738_type42Shots,
// TV Tower 082800 D_80144640_type42Shots), 4 slots of 0x14 bytes.
// ZakoAI_Type42_FireShot fills a slot, ZakoAI_Type42_UpdateShots moves it.
typedef struct ZakoType42Shot {
    s16 x;                  // 0x00 position
    s16 y;                  // 0x02
    s16 z;                  // 0x04
    s16 vx;                 // 0x06 velocity, added to the position every frame
    s16 vy;                 // 0x08
    s16 vz;                 // 0x0A
    s16 timer;              // 0x0C frames alive; 0 = free (FindFreeShot, InitShots clears it), FireShot sets 1
    s16 owner;              // 0x0E slot of the firing zako (D_800E6A20_zako index)
    s16 gravity;            // 0x10 added to vy every frame: 0 aimed straight at Spike, 1 lob at long range, 2 fixed lob (FireShot mode 0)
    u8 pad12[2];            // 0x12 no access in retail or the 1999 prototype
} ZakoType42Shot;

// One shot of the type-0x28 pop-up shooter (Dinosaur Valley 033000 D_801411A0_type28Shots,
// Dexter's Island 06B800 D_801440F0_type28Shots), 8 slots of 0x14 bytes.
// ZakoAI_Type28_FireShot fills a slot, ZakoAI_Type28_UpdateShots moves it.
typedef struct ZakoType28Shot {
    s16 x;                  // 0x00 position
    s16 y;                  // 0x02
    s16 z;                  // 0x04
    s16 vx;                 // 0x06 velocity (FireShot: rcos(heading)/48, vz rsin(heading)/48, vy -0x28); UpdateShots adds 4 to vy per frame
    s16 vy;                 // 0x08
    s16 vz;                 // 0x0A
    s16 timer;              // 0x0C frames alive; 0 = free
    s16 owner;              // 0x0E slot of the firing zako
    u8 pad10[4];            // 0x10 never accessed (InitShots' local type called it an s32); none in the 1999 prototype
                            //      either
} ZakoType28Shot;

// One shot of the type-0x26 pop-up shooter (the same design as type 0x28;
// Icicle Cave 050800 D_801421D0_type26Shots, Monkey Hot Springs 056000 D_801412E0_type26Shots), 8 slots of 0x14 bytes.
// ZakoAI_Type26_SpawnShot fills a slot, ZakoAI_Type26_UpdateShots(self) moves
// the shots whose owner is self.
typedef struct ZakoType26Shot {
    s16 x;                  // 0x00 position
    s16 y;                  // 0x02
    s16 z;                  // 0x04
    s16 vx;                 // 0x06 velocity (SpawnShot: rcos(heading)/48, vz rsin(heading)/48, vy -0x28); UpdateShots adds 4 to vy per frame
    s16 vy;                 // 0x08
    s16 vz;                 // 0x0A
    s16 timer;              // 0x0C frames alive; 0 = free
    s16 owner;              // 0x0E slot of the firing zako
    u8 pad10[4];            // 0x10 never accessed; none in the 1999 prototype either
} ZakoType26Shot;

// One shot of the type-0x1A stack segment (Dark Ruins 03E000 D_80141418_type1AShots),
// 32 slots of 0x14 bytes. ZakoAI_Type1A_SpawnShot fills a slot,
// ZakoAI_Type20_UpdateShots (frame hook of the type-0x20 stack) moves it and
// draws it as smoke (Effect_SpawnPuff_8006D5A8 takes the slot as its position).
typedef struct ZakoType1AShot {
    s16 x;                  // 0x00 position
    s16 y;                  // 0x02
    s16 z;                  // 0x04
    s16 unk06;              // 0x06 no access in retail or the 1999 prototype
    s16 vx;                 // 0x08 velocity, added to the position every frame
    s16 vy;                 // 0x0A
    s16 vz;                 // 0x0C
    s16 unk0E;              // 0x0E no access in retail or the 1999 prototype
    s8 life;                // 0x10 frames left (SpawnShot sets 6); 0 = free
    s8 unk11;               // 0x11 no access in retail or the 1999 prototype
    s8 owner;               // 0x12 slot of the firing zako (ZakoAI_Type20_ShotHitTest adds its hit sphere to it)
    s8 unk13;               // 0x13 no access in retail or the 1999 prototype
} ZakoType1AShot;

// One puff of the type-0x6B shooter (Specter Land 0A3000 D_80144A28_type6BPuffs),
// 8 slots of 0x14 bytes; the same layout as ZakoType1AShot. ZakoAI_Type6B_SpawnPuff
// fills a slot, ZakoAI_Type6B_UpdatePuffs moves it and draws it
// (Effect_SpawnPuffStill_8006D5C8).
typedef struct ZakoType6BPuff {
    s16 x;                  // 0x00 position
    s16 y;                  // 0x02
    s16 z;                  // 0x04
    s16 unk06;              // 0x06 no access in retail or the 1999 prototype
    s16 vx;                 // 0x08 velocity, added to the position every frame
    s16 vy;                 // 0x0A
    s16 vz;                 // 0x0C
    s16 unk0E;              // 0x0E no access in retail or the 1999 prototype
    s8 life;                // 0x10 frames left (SpawnPuff sets 8); 0 = free
    s8 unk11;               // 0x11 no access in retail or the 1999 prototype
    s8 owner;               // 0x12 slot of the emitting zako (ZakoAI_Type6B_PuffHitTest adds its hit sphere to it)
    s8 hurts;               // 0x13 nonzero: UpdatePuffs runs the hit test (ZakoAI_Type6B_EmitPuff passes 1 except in anim 5)
} ZakoType6BPuff;

// One piece of the type-0x57 zako's death burst (Trick
// Castle 062800 D_80145280_type57Debris), 20 slots of 0x88 bytes. Each piece is
// a model object (the header shared with Zako, include/zako.h) plus its own
// motion. ZakoAI_Type57_InitDebris loads models 0xA1/0xA2, ZakoAI_Type57_BurstDebris
// scatters the pieces, ZakoAI_Type57_UpdateDebris (frame hook) moves and draws them.
typedef struct ZakoType57Debris {
    u8 pad00[0x14];         // 0x00 same bytes as the model slots SkinnedModel.bones/colours/model/prims/verts
                            //      (Model_DrawEnvOrLit_80016EDC, Model_ProjectVerts_80016A80 get this object as its
                            //      model)
    MATRIX *boneMats;           // 0x14 MATRIX * (rotated by rotX..Z, scaled by scale)
    u8 pad18[0xC];          // 0x18 the shared object layout's SkinnedModel slots (anim/rootTrans); no access in retail
                            //      or the 1999 prototype
    s32 posX;               // 0x24 position
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C
    u8 pad30[0x2C];         // 0x30 the shared object layout's CollisionShape slots (moveX .. floorObj); no access in
                            //      retail or the 1999 prototype
    s16 animFrame;              // 0x5C animation frame posed by Model_PoseBones_800157A0 (InitDebris sets 0); the offset of Zako.animFrame
    u8 pad5E[2];                // 0x5E the shared object layout's SkinnedModel slot (animId); no access in retail or
                                //      the 1999 prototype
    SVECTOR unk60;          // 0x60 InitDebris sets (0, 0, 0x1000, 3) (Zako's dir offset); no reader
    u8 pad68[8];            // 0x68 no access in retail or the 1999 prototype
    s16 velX;               // 0x70 velocity; UpdateDebris adds 7 to velY per frame
    s16 velY;               // 0x72
    s16 velZ;               // 0x74
    s16 spinX;              // 0x76 added to rotX..Z per frame (mod 0x1000)
    s16 spinY;              // 0x78
    s16 spinZ;              // 0x7A
    s16 rotX;               // 0x7C rotation angles (RotMatrixYXZ)
    s16 rotY;               // 0x7E
    s16 rotZ;               // 0x80
    u8 owner;               // 0x82 slot of the zako that burst; never read
    u8 life;                // 0x83 frames left (BurstDebris sets 0x1E); 0 = not drawn
    s16 floorY;                 // 0x84 y the piece bounces on: BurstDebris sets the zako's posY - 0x32 (062800's UpdateDebris never reads it; 06B800's clamps posY to it and halves and reverses velY)
    s16 scale;              // 0x86 model scale ((i % 3 + 2) << 12)
} ZakoType57Debris;

// The collision shape on the type-7 walker's back (Frozen Ocean 04B800
// D_80140B80_type07BackCollider, 0x38 bytes up to D_80140BB8_type07BackTarget).
// ZakoAI_Type07_Init registers it (Collision_Set_80071EA4 kind 4),
// ZakoAI_Type07_UpdateBackTarget keeps it between the walker's attach points,
// and only hits on it cost the walker life (ZakoAI_Type07_CheckBackHit). The
// offsets match the shape at posX of an object header (docs/zako.md: radius
// is shape+0x20, attack +0x24, collFlags +0x26, the life counter +0x2A, contact +0x2C).
typedef struct ZakoType07Collider {
    s32 x;                  // 0x00 centre (also the base of the type-0x1B rider, ZakoAI_Type1B_RideHost)
    s32 y;                  // 0x04
    s32 z;                  // 0x08
    u8 pad0C[0x14];         // 0x0C no access in retail or the 1999 prototype
    s16 radius;             // 0x20 0x96
    s16 height;             // 0x22 0x12C (Zako_DebugDrawBox_800590EC draws radius x height)
    s16 attack;             // 0x24 0
    s16 collFlags;          // 0x26 0x8103: solid, push knockback, table index 3
    u8 pad28[4];            // 0x28 same bytes as CollisionShape.life (Collision_Set_80071EA4 gets it as the shape)
    u32 contact;            // 0x2C bits 28-31 kind of contact (0xB = hit by an attack shape), bits 12-27 the attack word,
                            //      low 12 bits the other node's index
    u8 pad30[8];            // 0x30 no access in retail or the 1999 prototype
} ZakoType07Collider;

// A ZAKO shot model (0x70 bytes): the D_<addr>_type16ShotModel / type26 / type28 records and the type 0x3F / 0x42
// shell models (D_<addr>_type42ShellModel ...) of the stage overlays (one or an array per overlay). It is laid out like
// the head of a Zako (include/zako.h) and the overlays pass it to the Zako model functions (Zako_SetTypeModel_80052058,
// Zako_GetAnimTable_800520C8) as a Zako *; the names are Zako's.
typedef struct ShotModel {
    u8 pad00[0x14];         // 0x00 same bytes as Zako.model/verts (Zako_SetTypeModel_80052058 gets it as a Zako); the
                            //      model slots SkinnedModel.bones/colours/model/prims/verts
                            //      (Model_DrawEnvOrLit_80016EDC, ZakoAI_Type26_BindShotModel_8013DF78 get this object
                            //      as its model)
    MATRIX *boneMats;           // 0x14 MATRIX * per bone (Zako.boneMats)
    u8 pad18[0xC];          // 0x18 same bytes as Zako.animData (Zako_GetAnimTable_800520C8 gets it as a Zako); the
                            //      model slot SkinnedModel.anim (ZakoAI_Type26_BindShotModel_8013DF78 gets this object
                            //      as its model)
    s32 posX;               // 0x24 position (Zako.posX)
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C
    u8 pad30[0x2C];         // 0x30 the shared object layout's CollisionShape slots (moveX .. floorObj); no access in
                            //      retail or the 1999 prototype
    u16 animFrame;          // 0x5C (Zako.animFrame)
    u16 pad5E;              // 0x5E the shared object layout's SkinnedModel slot (animId); no access in retail or the
                            //      1999 prototype
    SVECTOR dir;            // 0x60 facing (Zako.dir): the shot's velocity, normalised by VectorNormalSS
    u8 pad68[8];            // 0x68 no access in retail or the 1999 prototype
} ShotModel;

#endif
