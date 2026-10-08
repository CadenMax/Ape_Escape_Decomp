#ifndef SPECTERRIDE_H
#define SPECTERRIDE_H

// Module-local types of the Specter Land ride module (bns 09C000, rooms 0x48-0x4C).
// The ride car itself is in include/ridecar.h. Evidence: docs/specter-land.md.

// A looping sound effect the ride keeps: D_801434C0_rideLoopSE_50AD (SE 0x50AD), D_801434C4_rideLoopSE_50AE
// (SE 0x50AE) and D_801434C8_boardSE (SE 0xAC). The two 0x50AD/0x50AE loops start when the player
// boards, run for the whole ride and stop at obstacles and at the end (probably the car's running
// noise). SpecterLand_RideInit_8013FC00 and Gimmick_RideTripInit_80140AC4 reset those two loops
// (handle -1, active 0); boardSE is not reset there.
typedef struct RideSndLoop {
    s16 handle;             // 0x00 handle from Sound_PlayLoopedTracked_80088590 (Sound_PlayLooped_800879B8 for 0xAC); -1 = none
    s16 active;             // 0x02 1 while playing; Gimmick_RideObstacleUpdate (and SpecterLand_RideStep) test it before
                            //      Sound_StopLoop_800881A8; SpecterLand_RideStopSounds_801402F8 stops without testing
} RideSndLoop;

// One of the 16 pieces a type-0x60 container breaks into: D_80142C40_type60Debris[16], 0x88
// bytes each. ZakoAI_Type60_InitDebris_8013F380 loads model 0xB5 into each (Zako_LoadModel /
// Zako_GetAnimTable, so the start is the model header the zako slots have too, include/zako.h),
// ZakoAI_Type60_BurstDebris_8013F418 throws them from the container and
// ZakoAI_Type60_UpdateDebris_8013F618 (a zako frame hook) moves and draws them.
// bns.050800's D_80141950_type40Debris has the same layout (local structs, scale 0x84, floor 0x86).
// include/zakoshots.h ZakoType57Debris (bns.062800) stores scale at 0x86 and writes posY-0x32 to
// 0x84, but has no floor bounce, so 0x84 is never read.
typedef struct ZakoDebris {
    u8 pad00[0x14];         // 0x00 model header (Zako_SetTypeModel_80052058)
    void *boneMats;         // 0x14 the matrix UpdateDebris rotates (func_80030FC0) and scales (func_80030E80); Zako's boneMats offset
    u8 pad18[0xC];
    s32 posX;               // 0x24 position (passed to Obj_IsOffscreen_80051430 as &posX)
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C
    u8 pad30[0x2C];
    s16 unk5C;              // 0x5C cleared at init (Zako's animFrame offset)
    u8 pad5E[2];
    s16 unk60;              // 0x60 cleared at init
    s16 unk62;              // 0x62 cleared at init
    s16 unk64;              // 0x64 0x1000 at init
    s16 unk66;              // 0x66 3 at init
    u8 pad68[8];
    s16 velX;               // 0x70 added to posX each frame; a random -16..15 at the burst
    s16 velY;               // 0x72 added to posY; +7 per frame, halved and negated on hitting floorY
    s16 velZ;               // 0x74 added to posZ
    s16 spinX;              // 0x76 added to rotX each frame (mod 4096)
    s16 spinY;              // 0x78 added to rotY
    s16 spinZ;              // 0x7A added to rotZ
    s16 rotX;               // 0x7C rotation angles (&rotX is the SVECTOR for func_80030FC0)
    s16 rotY;               // 0x7E
    s16 rotZ;               // 0x80
    u8 owner;               // 0x82 the container's zako slot (no reader found)
    u8 life;                // 0x83 frames left: 30 at the burst, -1 per frame; 0 = inactive
    s16 scale;              // 0x84 matrix scale: 4096 / (i % 4 + 1)
    s16 floorY;             // 0x86 bounce height: the container's posY - 50
} ZakoDebris;

#endif
