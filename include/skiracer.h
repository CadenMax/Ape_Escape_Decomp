#ifndef SKIRACER_H
#define SKIRACER_H

// MINI1 (the ski minigame): the racers. D_80141E30_racers holds 5 of them, 0x80
// bytes each, indexed by racer id (grid order D_80179D58_gridOrder, ranking
// D_80179D38_rankOrder). Ski_InitRacers_80111CC4 places them,
// Ski_ResetRacer_80111B78 clears them, func_80112690 (still open) runs one per
// frame from Ski_UpdateRacers_80115C48, Ski_CpuSteer_8010EA44 steers the CPU
// ones, Ski_CollideRacers_801167E8 bumps them apart and
// Ski_CompareRacers_80101F3C ranks them. Every 32-bit slot below 0x20 and at
// 0x38/0x3C is an s32, every other slot up to 0x74 an s16 (from the load and
// store widths in func_80112690). Evidence: docs/ski.md.

// A loop-sound listener entry, 0x1C bytes (D_80141D80_listeners, counted by
// D_800BCE74_listenerCount). Each racer points at one or two of them
// (Ski_AssignListeners_80112214).
typedef struct SkiListener {
    s32 unk0;               // 0x00 distance-like: (unk0 >> 6) - 8 sets the volume (Ski_PlayRacerSE_8010EE00); -1 at reset
    s32 unk4;               // 0x04 -1 at reset
    s16 unk8;               // 0x08 L/R balance added to one side's distance; 0 at reset
    s16 unkA;               // 0x0A
    s16 unkC;               // 0x0C Ski_MixLoopSE_80112454 takes the 4 smallest non-zero entries
    s16 unkE;               // 0x0E first loop voice: volume scales (Snd_SetSEVolScale_80134D18)
    s16 unk10;              // 0x10
    s16 unk12;              // 0x12 first loop voice: pitch scale
    s16 unk14;              // 0x14 second loop voice: volume scales
    s16 unk16;              // 0x16
    s16 unk18;              // 0x18 second loop voice: pitch scale
    u8 pad1A[2];
} SkiListener;

typedef struct SkiRacer {
    s32 x;                  // 0x00 position, fixed point (>> 10 = course units)
    s32 z;                  // 0x04
    s32 y;                  // 0x08 height (grid Y << 8; the cameras use y * 4)
    s32 velX;               // 0x0C velocity (Ski_CollideRacers_801167E8)
    s32 velZ;               // 0x10
    s32 unk14;              // 0x14 0 at reset
    s32 heading;            // 0x18 facing angle << 6 (grid angle << 6), used by the cameras
    s32 unk1C;              // 0x1C 0 at reset
    s16 unk20;              // 0x20 copied from unk66 by Ski_CpuSteer_8010EA44
    s16 unk22;              // 0x22 copied from unk68 by Ski_CpuSteer_8010EA44
    s16 angle0;             // 0x24 angle offset eased toward angleTarget0 (Ski_CpuSteer); the cameras turn off heading by (angle0 + angle1) << 6; probably one ski's angle
    s16 angle1;             // 0x26 angle offset eased toward angleTarget1; the CPU pushes the two targets in opposite directions, probably the other ski
    s16 unk28;              // 0x28
    s16 unk2A;              // 0x2A
    s16 unk2C;              // 0x2C eased toward unk6A by Ski_CpuSteer_8010EA44
    s16 unk2E;              // 0x2E
    s16 unk30;              // 0x30
    s16 unk32;              // 0x32
    u16 flags;              // 0x34 0x4000 finished, 0x2000 race called (set on unfinished racers once the rank-0 racer finished, or rank 2 when not raceFlags & 0x400; Ski_UpdateRanking), 0x100 no rumble, & 0xF camera mode (Ski_UpdateCamera); 1 at reset
    u8 pad36[2];
    s32 unk38;              // 0x38 set to y at the start
    s32 unk3C;              // 0x3C 0 at reset
    s16 unk40;              // 0x40
    s16 unk42;              // 0x42
    s16 unk44;              // 0x44
    s16 unk46;              // 0x46
    s16 unk48;              // 0x48
    s16 unk4A;              // 0x4A
    s16 bumpTimer;          // 0x4C 8 after a racer-racer bump, counts down; no bump sound or push while set
    s16 unk4E;              // 0x4E ranked as lap + unk4E (Ski_CompareRacers_80101F3C); -1 at reset
    s16 lap;                // 0x50 current lap (the HUD prints lap + 1); -2 for racers not in the race
    s16 unk52;              // 0x52
    s16 unk54;              // 0x54
    s16 raceTime[2];        // 0x56 running race clock: [0] seconds (cap 2000), [1] 1/1600 s (+0x20 per frame, carries at 0x640); frozen at the finish, compared by Ski_CompareTime_8011ED9C
    s16 unk5A;              // 0x5A course node set at the start (the last node on the grid, else the next node)
    s16 node;               // 0x5C course node index (indexes D_800BCF3C_nodeCamIdx); second rank key
    u16 unk5E;              // 0x5E third rank key
    s16 unk60;              // 0x60
    s16 angleTarget0;       // 0x62 target of angle0
    s16 angleTarget1;       // 0x64 target of angle1
    s16 unk66;              // 0x66
    s16 unk68;              // 0x68
    s16 unk6A;              // 0x6A target of unk2C (CPU racers add a sine wobble)
    s16 unk6C;              // 0x6C phase, += unk6E each frame (& 0xFFF)
    s16 unk6E;              // 0x6E phase step, random 4..35 at reset
    s16 unk70;              // 0x70
    s16 character;          // 0x72 character id (the racer id, or the player's pick)
    s16 unk74;              // 0x74
    u8 pad76[2];
    SkiListener *listeners[2]; // 0x78 loop-sound listener entries (Ski_AssignListeners_80112214)
} SkiRacer;

#endif
