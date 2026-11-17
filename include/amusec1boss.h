#ifndef AMUSEC1BOSS_H
#define AMUSEC1BOSS_H

// Specter Land room 0x47 (AMUSEC1): the type 0x56 -> 0x39 fight, stage overlay bns.098000
// (ZAKO handlers only: ZakoAI_Type56_Update_8013EE4C, ZakoAI_Type39_Update_8013F7A8).
// These types are only valid inside that overlay: every global here is overlay-local BSS.
// Evidence: docs/specter-land.md ("Room 0x47: types 0x56 -> 0x39").

// {first, last} frame of one animation; a satellite's anims points at an array
// of these (Zako_GetAnimTable_800520C8).
typedef struct Type56AnimRange {
    u16 start;              // 0x0 first frame (SatelliteSetAnim jumps here, SatelliteStepAnim wraps back here)
    u16 end;                // 0x2 last frame
} Type56AnimRange;

// One of type 0x56's satellites: D_80140A60_satellites[5], 0x84 bytes (models
// 0x5F/0x61/0x63 by index % 3). D_80140CF4_satelliteCount of them are used: 3, or 5
// once type 0x56 is below 13 life. D_80140CF8_nextSatellite is the next one to launch.
// The first 0x70 bytes follow the zako header (include/zako.h); the names match.
typedef struct Type56Satellite {
    s32 model;              // 0x00 model header (Zako_SetTypeModel_80052058)
    u8 pad04[0xC];          // 0x04 same bytes as the model slots SkinnedModel.bones/prims (Zako_DrawModel_80051AC4,
                            //      Model_ProjectVerts_80016A80 get this object as its model)
    SVECTOR *verts;         // 0x10 vertex array (SatelliteTrail spawns its effects at vertex 0x5E)
    MATRIX *boneMats;           // 0x14 MATRIX * per bone
    s32 animData;           // 0x18 animation data
    s16 rootTrans[3];       // 0x1C root-bone translation: the target point (Target_Add) and the explosion's hit sphere
    s32 posX;               // 0x24 position (also the start of the collision shape, type 4)
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C
    u8 pad30[0x14];         // 0x30 the shared object layout's CollisionShape slots (moveX .. dir); no access in retail
                            //      or the prototype
    s16 radius;             // 0x44 collision radius (0x50)
    s16 height;             // 0x46 collision height (0x82): its only readers are Collision_GetCenter (centre = posY - height / 2)
                            //      and Collision_PushBodies, as for Zako.height (seen in game)
    s16 attack;             // 0x48 attack word (1)
    s16 collFlags;          // 0x4A collision flags (-0x7EFD)
    u8 pad4C[4];            // 0x4C same bytes as CollisionShape.life (Collision_Set_80071EA4 gets the shape at posX);
                            //      CollisionOwner.collNode (Collision_Set_80071EA4 gets it as the shape's owner)
    u32 contact;            // 0x50 bits 28-31 kind of object touching (0xB = hit by an attack shape, include/collision.h: shot down; 1 = touching Spike: explodes)
    u8 pad54[8];            // 0x54 the shared object layout's CollisionShape slots (unk30/floorObj); no access in
                            //      retail or the prototype
    u16 animFrame;          // 0x5C
    u16 pad5E;              // 0x5E the shared object layout's SkinnedModel slot (animId); no access in retail or the
                            //      prototype
    SVECTOR dir;            // 0x60 facing: type 0x56's while orbiting, turned toward Spike once launched; .pad (0x66) = 3 at Init
    u8 pad68[8];            // 0x68 no access in retail or the prototype
    u8 id;                  // 0x70 index (orbit slot, SatelliteLaunchNext)
    u8 anim;                // 0x71 animation (0 orbit, 1 launched)
    u8 state;               // 0x72 1 orbiting type 0x56, 2 launched at Spike
    u8 size;                // 0x73 drawn scale in tenths (SatelliteDraw); SatelliteEmerge sets 5 - (frames left % 5), 5 adds the collision; 0 = gone
    Type56AnimRange *anims; // 0x74 anim table (Zako_GetAnimTable_800520C8)
    u8 pad78[2];            // 0x78 no access in retail or the prototype
    s8 hasColl;             // 0x7A collision shape and target registered (SatelliteAddCollision)
    u8 pad7B;               // 0x7B no access in retail or the prototype
    s8 unk7C;               // 0x7C SatelliteDraw: while nonzero, counts down with a pulsing tint and a scale; never set in this overlay
    u8 timer;               // 0x7D orbiting: launch delay (id * 0x33); launched: frames until it explodes (0x46)
    s8 loopSE;              // 0x7E looping sound slot (SE 0x70AF; -1 = none)
    u8 pad7F[5];            // 0x7F no access in retail or the prototype
} Type56Satellite;

// Type56Satellite.state, read only while size is not 0 (from the code; a gone satellite keeps its state with size 0).
// Seen in this room's fight scene with the Stun Club put in Spike's hand by a RAM write, Spike placed by hand 300 from
// the clown at load and one swing pressed 30 VSyncs later, then no input, cookies held at 5 by hand, the camera not
// held (three satellites in use). 1 while it circles the clown, 299-301 from it in x / z (93-271 VSyncs from its
// emergence to its launch, and again after it came back), round blue, green and orange shapes with strings round the
// clown in the shots; 2 from its launch for 122-132 VSyncs, from 457-606 away from Spike in x / z down to 144-147 from
// him, then size 0 with its timer not run out (from the code it bursts on touching Spike, and is removed when an attack
// hits it; Spike swung only before the launches), one shape coming down beside Spike's small figure in the shots (seen
// in game). Spike was hurt (player state 0x1D, then 0x1E-0x21) one row after the first launched satellite was gone and
// two rows after the third; the second was gone while he was still in 0x21. What hit him was not told apart.
#define ZAKO_T56_SAT_ORBIT 1
#define ZAKO_T56_SAT_LAUNCHED 2

#endif
