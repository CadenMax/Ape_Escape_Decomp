#ifndef RIDECAR_H
#define RIDECAR_H

// The Specter Land ride car (bns 09C000, room-object kind 13): the single main-EXE object
// D_800E7940_rideCar, 0x40 bytes (the next symbol, D_800E7980_viewMatrix, starts at +0x40;
// nothing past 0x3B is touched). SpecterLand_RideUpdate_8013FE4C places the car's model,
// and Spike while he rides, at pathNodes[obj->unk22] plus the offsets here;
// SpecterLand_RideInit_8013FC00 clears it and SpecterLand_RideReadMarkers_801409E8 fills
// the marker fields. Two fields have absolute aliases, which stay as they are:
// D_800E7948_rideCarOffY = offY, D_800E7958_rideCarPitch = pitch. Not related to the RC car (include/rccar.h).
// The ride the game's help text calls the "Terror Coaster" (PAL .bin 0x2A5967): its letter (message 27) is
// the MessageObj of room 0x48, the ride's first room (Mechanism_RideTrip boarding). The letter says to jump off
// with the jump button or crash (0x2A59A3 / 0x2A59D3). The code only shows a jump press while riding making
// the car hop, not leaving the ride. The crash is Mechanism_RideObstacleUpdate_801415E0's Game_Transition(0xA) (rooms
// 0x49 / 0x4A obstacles, with no cookies left); SpecterLand_RideFall_801408CC never ran (seen in PCSX-Redux, in-game tests round 14).
// Evidence: docs/specter-land.md.
typedef struct RideCar {
    s32 offX;               // 0x00 x offset from the path node (RideUpdate adds the low 16 bits)
    s32 offZ;               // 0x04 z offset
    s32 offY;               // 0x08 y offset: < 0 while hopping (-0x80 at the hop); an obstacle hits while >= -0xFF (alias D_800E7948_rideCarOffY)
    s32 driftX;             // 0x0C added / 2 to offX each frame while falling (RideFall / RideFallStep); only ever cleared
    s32 driftZ;             // 0x10 added / 2 to offZ
    s32 velY;               // 0x14 vertical speed: -0x80 at a hop, +0x10 per frame; also rolls the car (velY * 30 / 128 degrees)
    s32 pitch;              // 0x18 pitch angle when nonzero; also squashes the car's matrix (alias D_800E7958_rideCarPitch); only ever cleared
    s32 branchState;           // 0x1C -1 on the main track, 0 on the branch track (RideStep)
    s32 branchStart;        // 0x20 'P' marker: a hop within 15 nodes after this node counter takes the branch
    s32 branchReturn;       // 0x24 'P' marker: node the branch's end returns to
    s32 branchNode;         // 0x28 'P' marker: first node of the branch
    s32 markS;              // 0x2C 'S' marker value (no reader found)
    s32 markE;              // 0x30 'E' marker value (0xFFFF = none; no reader found)
    s32 prevDist;           // 0x34 last frame's node-to-node distance (SE 0x50AD pitch)
    s32 dist;               // 0x38 node-to-node distance this frame
    u8 pad3C[4];            // 0x3C no access in retail or the 1999 prototype
} RideCar;

#endif
