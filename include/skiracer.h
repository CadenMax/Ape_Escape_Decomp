#ifndef SKIRACER_H
#define SKIRACER_H

// MINI1 (the ski minigame): the racers. D_80141E30_racers holds 5 of them, 0x80
// bytes each, indexed by racer id (grid order D_80179D58_gridOrder, ranking
// D_80179D38_rankOrder). Ski_InitRacers_80111CC4 places them,
// Ski_ResetRacer_80111B78 clears them, Ski_UpdateRacer_80112690 runs one per
// frame from Ski_UpdateRacers_80115C48, Ski_CpuSteer_8010EA44 steers the CPU
// ones, Ski_CollideRacers_801167E8 bumps them apart and
// Ski_CompareRacers_80101F3C ranks them. Every 32-bit slot below 0x20 and at
// 0x38/0x3C is an s32, every other slot up to 0x74 16 bits (s16, u16 for flags and gateDist) (from the load and
// store widths in Ski_UpdateRacer_80112690). Evidence: docs/ski.md.

// A racer's loop-sound source, 0x1C bytes: its distance and pan from the camera and its two loop voices (D_80141D80_loopSounds, counted by
// D_801403AC_loopSoundCount). Each racer points at one or two of them
// (Ski_AssignLoopSounds_80112214).
typedef struct SkiLoopSound {
    s32 camDist;            // 0x00 Ski_Dist2D of the racer's camera-relative x / z (Ski_DrawRacer_8011028C, each draw), -1 when raceFlags & 0x200 and at reset; (camDist >> 6) - 8 sets the volume (Ski_PlayRacerSE_8010EE00, Ski_CollideRacers_801167E8)
    s32 prevCamDist;        // 0x04 camDist at the end of the last update; prevCamDist - camDist is added to voice1Pitch (Ski_UpdateRacer_80112690); -1 at reset
    s16 panAngle;           // 0x08 Atan2 of the camera-relative position (Ski_DrawRacer_8011028C), used as the L/R volume split; 0 at reset
    s16 voice0Level;                   // 0x0A eased 1/4 toward (|lateral velocity of ski 0| + |ski 1| - 0x3000) >> 5, 0..0x100; scales voice0 volume and lowers voice0Pitch past 0xC0 (Ski_UpdateRacer_80112690)
    s16 mixDist;            // 0x0C (camDist >> 6) - 8, 0 out of range; Ski_MixLoopSE_80112454 takes the 4 smallest non-zero entries
    s16 voice0VolL;         // 0x0E first loop voice: volume scales, left / right (Snd_SetSEVolScale_80134D18); voice0Level times the pan split
    s16 voice0VolR;         // 0x10
    s16 voice0Pitch;        // 0x12 first loop voice: pitch scale, 0x3E00 - ((voice0Level - 0xC0) << 5)
    s16 voice1VolL;         // 0x14 second loop voice: volume scales, left / right; (push0 + push1) times the pan split
    s16 voice1VolR;         // 0x16
    s16 voice1Pitch;        // 0x18 second loop voice: pitch scale, (prevCamDist - camDist) + pushBoost * 2 + 0xE00 (Ski_UpdateRacer_80112690), cap 0x2000
} SkiLoopSound;

typedef struct SkiRacer {
    s32 x;                  // 0x00 position, fixed point (>> 10 = course units)
    s32 z;                  // 0x04
    s32 y;                  // 0x08 height (grid Y << 8; the cameras use y * 4)
    s32 velX;               // 0x0C velocity (Ski_CollideRacers_801167E8)
    s32 velZ;               // 0x10
    s32 velY;               // 0x14 vertical velocity: y += velY * 6 / 5 in the air, += 0xC0 per frame (gravity, cap 0x1333), reset on landing; 0 at reset
    s32 heading;            // 0x18 facing angle << 6 (grid angle << 6), used by the cameras
    s32 headingVel;         // 0x1C on the ground this frame's heading change; in the air eased toward the turn term and heading += headingVel * 6 / 5; 0 at reset
    s16 push0;              // 0x20 left-stick push 0..0x40 (0 when pulled back), scales the thrust along angleSmooth0; CPU racers: copied from cpuPush0 by Ski_CpuSteer_8010EA44
    s16 push1;              // 0x22 the same from the right stick, thrust along angleSmooth1; CPU racers: copied from cpuPush1
    s16 angle0;             // 0x24 angle offset eased toward angleTarget0 (Ski_CpuSteer), or for the player toward the left-stick angle (Ski_UpdateRacer); the cameras turn off heading by (angle0 + angle1) << 6
    s16 angle1;             // 0x26 angle offset eased toward angleTarget1; the CPU pushes the two targets in opposite directions
    s16 angleSmooth0;       // 0x28 eased 1/4 toward angle0; the ski direction used for thrust and drag
    s16 angleSmooth1;       // 0x2A eased 1/4 toward angle1
    s16 skiSpread;                  // 0x2C how far apart the skis are (in game: 0 = skis together, 0x180 = a wide straddle), eased toward skiSpreadTarget (Ski_CpuSteer_8010EA44, 1/8 + 8); the player's target comes from the stick, clamp 0x180; render record +0x16 = unk2C + 0x60 bends the pose and sets the ski-quad width
    s16 pushBoostCharge;                  // 0x2E += (0x90 - skiSpread) / 2 while push0 + push1 >= 0x20, decays 1/64; >= 0xC80 with both pushes > 0x30 raises pushBoost; also divides the drag
    s16 pushBoost;                  // 0x30 bit 0x8000 = active: multiplies both pushes by 1 + (pushBoost & 0x7FFF) / 512; +3 per frame while charged, at 0x100 becomes 0x8100 (SE 0x13 + rumble), -2 per frame; Ski_CpuSetTargets_8010CD7C zeroes it
    s16 pushBoostPulse;                  // 0x32 0x200 when pushBoost goes active, 0x100 at random while active, -0x10 per frame; drives the rumble and is subtracted in the render record
    u16 flags;              // 0x34 0x4000 finished, 0x2000 race called (set on unfinished racers once the rank-0 racer finished, or rank 2 when not raceFlags & 0x400; Ski_UpdateRanking), 0x100 no rumble, 0x1 on the ground; 1 at reset
    s32 ySpring;                  // 0x38 follows y through ySpringVel, clamped to y +- 0x2000; y at the start; render record +0x10 = ySpring - y
    s32 ySpringVel;                  // 0x3C the velocity ySpring follows y through; its change drives a rumble; 0 at reset
    s16 groundSlope0;                  // 0x40 cell-average height minus the height sampled along heading - angleSmooth0, eased 1/8 (groundSlope1: heading - angleSmooth1, groundSlopeAcross: heading + 0x100, sideways); render record +0x24..+0x28 feed the pose (Ski_DrawRacer_8011028C)
    s16 groundSlope1;              // 0x42
    s16 groundSlopeAcross;              // 0x44
    s16 unk46;              // 0x46 set 0 by Ski_ResetRacer_80111B78; nothing reads it
    s16 lateralVel;                  // 0x48 += lateral velocity across both skis (0x1000 dead zone) >> 4, decays 1/8, clamp +-0x2000; the CPU corrects its turn by it (Ski_CpuSetTargets_8010CD7C); render record +0x2A
    s16 wallHitTimer;       // 0x4A 0x40 after a wall collision, -1 per frame; walls tested again below 0x3D, hit SE 0x11 only below 0x30; fades both pushes while >= 0x1F
    s16 bumpTimer;          // 0x4C 8 after a racer-racer bump, counts down; no bump sound or push while set
    s16 lapLineNet;             // 0x4E net crossings of the lap line (D_80140478_startLineX segment, tested when gate goes last <-> 0 inside its extent): +1 forward, -1 back (only when D_8014050A_countdown == 0, min -0x40); > 0 -> 0 and lap++; ranked as lap + lapLineNet; -1 at reset
    s16 lap;                // 0x50 current lap (the HUD prints lap + 1); -2 for racers not in the race
    s16 lapSeconds;         // 0x52 lap clock seconds (cap 0x7D0), reset each lap; compared with the lap records D_80179D68_fastestLapTimes / D_80179C18_record2Times
    s16 lapTicks;           // 0x54 +0x20 per frame, carries into lapSeconds at 0x640
    s16 raceTime[2];        // 0x56 running race clock: [0] seconds (cap 2000), [1] 1/1600 s (+0x20 per frame, carries at 0x640); frozen at the finish, compared by Ski_CompareTime_8011ED9C
    s16 cpuNode;            // 0x5A the CPU planner's course node (D_801404A8_courseNodes, advanced to ->next by Ski_CpuSetTargets_8010CD7C); set at the start (the last node on the grid, else the next node)
    s16 gate;               // 0x5C last gate line passed: index into D_80140474_gates (D_80140470_gateCount lines across the course),
                            //      +1 as the racer crosses the next line, -1 when back behind the current one; whose byte +0xA gives the
                            //      camera point (Ski_UpdateCamera); second rank key. Runtime: all 268 forward steps in a race were line crossings
                            //      (evidence/exp-ski-gates.json.gz)
    u16 gateDist;               // 0x5E signed distance past the current gate line: (pos - gate) cross gate direction >> 10, set when the node search moves; third rank key (Ski_CompareRacers_80101F3C)
    s16 gateSearchOfs;          // 0x60 0 while inside the current gate's extent, else the gate offset being tried (+1, -1, +2, -2 ...); setting it sets flags 0x200; reset to 0 when a gate is found
    s16 angleTarget0;       // 0x62 target of angle0
    s16 angleTarget1;       // 0x64 target of angle1
    s16 cpuPush0;           // 0x66 the CPU planner's left push (Ski_CpuSetTargets_8010CD7C), copied to push0 by Ski_CpuSteer_8010EA44
    s16 cpuPush1;           // 0x68 the same for push1
    s16 skiSpreadTarget;                  // 0x6A skiSpread is eased toward it (Ski_CpuSteer_8010EA44); CPU racers set it from the planned speed or 0x180 (Ski_CpuSetTargets_8010CD7C)
    s16 wobblePhase;        // 0x6C += wobbleStep each frame (& 0xFFF); its sine varies the CPU's planned speed and push limit (Ski_CpuSetTargets)
    s16 wobbleStep;         // 0x6E step of wobblePhase, random 4..35 at reset
    s16 wrongWayTimer;      // 0x70 +1 per frame while the wrong-way test holds, -0xA otherwise; at 0x79 shows D_801398C8_strWrongWay ("\x18WRONG WAY") and drops to 0x38; SE 7 at 0x68 / 0x78
    s16 character;          // 0x72 character id (the racer id, or the player's pick)
    s16 rumbleCounter;                  // 0x74 with bit 0x8000 it counts thrust-rumble frames (cap 0x5A); without it, frames with pushes < 0x10, setting flags 0x100 (no rumble) after 0xFA
    SkiLoopSound *loopSounds[2]; // 0x78 the racer's loop-sound sources; both point at the same entry except for the two grid-order racers when raceFlags & 0x400 (Ski_AssignLoopSounds_80112214)
} SkiRacer;

// SkiRacer.flags, code-proof: set only when the racer's lap count reaches the course laps (Ski_UpdateRacer_80112690), and the
// first key of Ski_CompareRacers_80101F3C ("finished flag 0x4000 then race time", verified.tsv codeproof). The other
// bits stay numbers.
#define SKI_RACER_FINISHED 0x4000
// Round 26 (experiments/runtime/evidence/exp-r26-ski-idle: the deciding-race scene, no RAM write, no pad input, 1,800
// VSyncs, one record row per VSync, every racer's flags, y and velY recorded): on each of the four CPU racers, over
// every two consecutive rows with 0x1 clear (507 pairs) velY grew by exactly 0xC0, the code's in-air gravity step; over
// rows with it set, 10 of 6,426 pairs. From the code: set when the racer's height meets the ground, which also resets
// velY. The player's racer (no input; its y unchanged) read 0x101 throughout. 0x200 stays a number (0x100: round 27,
// below).
#define SKI_RACER_ON_GROUND 0x1
// Round 27 (experiments/runtime/evidence/exp-r27-ski-push: the same scene, one record row per VSync, rows from 6 to
// 1505): both sticks held up from VSync 30 to 700 of the run (record rows 36-705) by writing 0 to the stick bytes ly and
// ry of MINI1's own pad buffer (D_80179BD0_padBufs[0]) at pc 0x8011FBA4, inside Ski_StartFrame_8011FADC just before it
// reads them, each frame; no other input and no other RAM write. The player racer's push0 / push1 read 16 to 64 over rows
// 36-705 and 0 from 706. 0x100 was set from the first row to 35 (rumbleCounter 250), clear from 36 (the first row with a
// push) to 955, and set again at 956, after rumbleCounter had counted 1 to 250 over rows 706-955 with no push. From
// the code it turns off the racer's rumble. 0x200 (set on leaving the current gate segment, code) was not seen on any
// racer.
#define SKI_RACER_PUSH_IDLE 0x100

#endif
