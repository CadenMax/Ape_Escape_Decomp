#ifndef BOXER_H
#define BOXER_H

// A boxer in Specter Boxing (MINI2.EXE): D_80146380_boxers[2], 0x828 bytes each
// (player 1 at 0x80146380, player 2 at 0x80146BA8). Boxing_InitBoxers_801053FC
// sets both up, Boxing_UpdateBoxers_80108668 runs them each frame (the sticks or
// Boxing_CpuControl_80112378, then Boxing_UpdateBoxer_80108468, then the
// glove/glove and glove/headPoint hit tests), Boxing_DrawBoxer_80101620 draws one.
// The training target is a boxer too, with id 0x14 or more.
// Absolute aliases that stay as they are: D_80146BA8_boxer2 = D_80146380_boxers[1],
// D_80146722_boxer1Id = D_80146380_boxers[0].id, D_80146BB0_boxer2Facing = D_80146380_boxers[1].facing.
// Fields are named only where a caller or docs/boxing.md shows the meaning; the
// rest keep their offset name. Evidence: docs/boxer.md.

// One AI parameter set: an entry of the table at 0x8012EB84 (func_8012EB84),
// picked by Boxing_InitCpuParams_8011311C and read by Boxing_CpuControl_80112378.
typedef struct BoxerCpuParams {
    s16 punchEaseShift;     // 0x00 shift easing stick[i] toward the punch direction while cpuPunchTimer[i] runs; 0 = snap
    s16 guardEaseShift;     // 0x02 shift easing the sticks toward the guard targets when no punch runs
    s16 punchChance[2];     // 0x04 per glove: (rand & 0x1FF) < punchChance[i] starts cpuPunchTimer[i] = 0x240 (only while cpuTimer & 0x4000 is clear)
    u16 guardStickY;            // 0x08 stick-Y guard target is -guardStickY (minus the 0x2000 weave); 0x40 - guardStickY caps the dodge
    u16 unkA;               // 0x0A 0 in all four table sets; none in the prototype either
    u16 timerReload;        // 0x0C Boxer.cpuTimer reload at init, while down, and when the running value had 0x8000 set (sets 0/1: 0x61E0 = no punches + weave, 0x1E0 frames)
    u16 timerReloadAlt;     // 0x0E Boxer.cpuTimer reload when the running value had 0x8000 clear, so the two alternate (sets 0/1: 0x8168)
    s16 repunchChance;      // 0x10 when cpuPunchTimer[i] runs out, (rand & 0x1FF) < repunchChance re-arms the same glove (0x240)
    s16 otherGloveChance;   // 0x12 (rand & 0x1FF) < otherGloveChance starts the other glove's punch (cpuPunchTimer[i ^ 1] = 0x240)
    u8 pad14[4];            // 0x14 file data: no code reads it, in retail or the prototype
    s16 downSpinBase;       // 0x18 while downTimer is set, the stick angle advances by (downSpinBase + (downSpinRandMask & rand)) * 6 / 5 per frame
    u16 downSpinRandMask;   // 0x1A mask ANDed with Boxing_Rand_80111D38, added to downSpinBase
    u8 pad1C[4];            // 0x1C file data: no code reads it, in retail or the prototype
} BoxerCpuParams;

// A textured quad as Boxing_InitBoxerPrims_80104FF0 fills it (a POLY_FT4 with
// the xy pairs as words and the uv bytes split out).
typedef struct BoxerFT4 {
    u32 tag;                // 0x00
    u8 r0;                  // 0x04
    u8 g0;                  // 0x05
    u8 b0;                  // 0x06
    u8 code;                // 0x07
    s32 xy0;                // 0x08
    u8 u0, v0;              // 0x0C
    u16 clut;               // 0x0E
    s32 xy1;                // 0x10
    u8 u1, v1;              // 0x14
    u16 tpage;              // 0x16
    s32 xy2;                // 0x18
    u8 u2, v2;              // 0x1C
    u16 pad2;               // 0x1E the GPU packet's unused uv halfword (POLY_FT4 pad); sent to the GPU with the packet
    s32 xy3;                // 0x20
    u8 u3, v3;              // 0x24
    u16 pad3;               // 0x26 the GPU packet's unused uv halfword (POLY_FT4 pad); sent to the GPU with the packet
} BoxerFT4;

// A DR_MODE, set up by SetDrawMode.
typedef struct BoxerDrMode {
    u32 tag;                // 0x0
    u32 code[2];            // 0x4
} BoxerDrMode;

// A TILE; the length byte is stored as a bitfield by Boxing_InitBoxerPrims_80104FF0.
typedef struct BoxerTile {
    u32 addr : 24;          // 0x0
    u32 len : 8;            // 0x3
    u8 r0;                  // 0x4
    u8 g0;                  // 0x5
    u8 b0;                  // 0x6
    u8 code;                // 0x7
    s16 x0;                 // 0x8
    s16 y0;                 // 0xA
    s16 w;                  // 0xC
    s16 h;                  // 0xE
} BoxerTile;

typedef struct Boxer {
    u16 flags;              // 0x000 BOXER_FLAG_*; 0x80 set at init (Boxing_InitBoxerPrims)
    s16 x;                  // 0x002 position
    s16 y;                  // 0x004
    s16 z;                  // 0x006
    s16 facing;             // 0x008 yaw; Boxing_PoseFromIK_8010AD80 builds bodyMat from it
    s16 stickOutLX;         // 0x00A stick after clamp to length 0x40, stun damping and (y) peak hold; x 0xBC / 0x94 = glove target (Boxing_UpdateBoxerControl_801067FC); from stick[0]
    s16 stickOutLY;         // 0x00C the same from stick[1]
    s16 stickOutRX;         // 0x00E the same from stick[2]
    s16 stickOutRY;         // 0x010 the same from stick[3]
    s32 leftGloveX;         // 0x014 left glove offset in body space, << 8 (pose[8] gets / 256), not a world position: chases stickOutLX * 0xBC through leftGloveVelX, clamped to radius 0x6500; hypot(leftGloveX, leftGloveZ) = the glove's reach, used in the glove/headPoint hit strength (Boxing_UpdateBoxers_80108668)
    s32 leftGloveZ;         // 0x018 the same on the Z axis (from stickOutLY); > 0x4000 = extended (Boxing_CpuControl_80112378)
    s32 rightGloveX;        // 0x01C right glove offset in body space, << 8, the same (stickOutRX * 0x94; pose[9])
    s32 rightGloveZ;        // 0x020
    s32 leftGloveVelX;      // 0x024 left glove velocity: eased toward (target - leftGlove), then leftGloveX += leftGloveVelX * 3 / 10 each frame; glove/glove clashes overwrite it and hits kick it
    s32 leftGloveVelZ;      // 0x028
    s32 rightGloveVelX;     // 0x02C right glove velocity, the same
    s32 rightGloveVelZ;     // 0x030
    s16 headSwayX;          // 0x034 head sway spring: each frame headSwayVel -= sway / 32, then sway += headSwayVel - sway / 32; added to pose[5] (Boxing_UpdateBoxerControl_801067FC, Boxing_UpdateTrainingTarget_8010806C)
    s16 headSwayY;          // 0x036
    s16 headSwayZ;          // 0x038
    s16 headSwayVelX;       // 0x03A set from the hit vector in head space by Boxing_ApplyHeadHit_80108280
    s16 headSwayVelY;       // 0x03C
    s16 headSwayVelZ;       // 0x03E
    s16 clashCooldown[2];   // 0x040 per glove, 0x13 after a glove/glove clash
    s16 hitCooldown[2];     // 0x044 per glove, 3 after a glove/headPoint hit
    s16 hitsTaken;          // 0x048 +1 per hit landed on this boxer
    s32 health;             // 0x04C 0x4000 = full; a knock-down when it or maxHealth goes below 0 (both clamp to 0 unless gameFlags & 0x200)
    s32 maxHealth;          // 0x050 health regenerates up to this; it regenerates toward 0x4000
    MATRIX bones[14];       // 0x054 bone matrices (Boxing_PoseFromAnim_8010A720, Boxing_PoseFromIK_8010AD80); 2 = the head (seen in game: moving bones[2] at draw time moves only the head on both boxers; Boxing_ApplyHeadHit_80108280 reads its rotation), 5 / 6 = gloves, 11 / 12 = feet
    SVECTOR pose[17];       // 0x214 pose input for Boxing_PoseFromIK_8010AD80 (joint angles and IK targets); pose[0] = root rotation, pose[1] = root offset
    MATRIX bodyMat;         // 0x29C yaw rotation of the body
    MATRIX bodyMatInv;      // 0x2BC its transpose (world to body space)
    SVECTOR headPoint[2];   // 0x2DC bones[2] plus D_8012CE34_bodyPointOffsets[0] [this frame, last frame] (Boxing_UpdateBodyPoints_8010B960); the opponent's glove hits on it cost health; bone 2 is the head (runtime, see bones)
    SVECTOR glove[2][2];    // 0x2EC glove hit points [left, right][this frame, last frame]
    SVECTOR rootPos;        // 0x30C bones[0] translation
    SVECTOR feet[2];        // 0x314 x / z under bones 11 / 12; the shadows are drawn here
    s16 stunTimer;          // 0x324 set after a hard hit
    s16 stunLevel;          // 0x326 slows the sticks and drives the vibration
    s16 downTimer;          // 0x328 0x226 on a knock-down, counts down; -1 = counted out
    s16 damageBuildup;      // 0x32A +h*16 per hit while not down, decays while up, +bonus at the knock-down, drains while down (get up below 0)
    s16 knockdownBuildup;   // 0x32C damageBuildup at the knock-down; picks fall anim 4 (< 0x4268) or 5 (Boxing_UpdateDowned_8010559C)
    s16 knockdowns;         // 0x32E +1 per knock-down
    s16 unk330;             // 0x330 set 0 by Boxing_ResetBoxerState_80104DC8; nothing reads it
    s32 downAnimClock;             // 0x334 0 at a knock-down, += clamp(damageBuildup >> 9, 8, 0x40) per frame while down (Boxing_UpdateBoxer_80108468), read only as the frame of anim 2 (downAnimClock * 1.5)
    s16 unk338;             // 0x338 fallVelX-blowPose4Z: the knock-down fall, set from the blow's direction
                            //      (Boxing_UpdateBoxers_80108668) and run by Boxing_UpdateDowned_8010559C; the first
                            //      halfword itself: no access in retail or the prototype
    s16 fallVelX;           // 0x33A fall velocity of pose[1] (root offset): decays 1 / 32, pose[1] += fallVel / 16, zeroed on landing
    s16 fallVelY;           // 0x33C += 0x14 per frame (gravity), bounces (-v / 2 + 4) when pose[1].vy > 0
    s16 fallVelZ;           // 0x33E
    s16 unk340;             // 0x340 the unused first halfword of a 4-halfword knock-down fall group (see unk338); no
                            //      access in retail or the prototype
    s16 pose12VelX;             // 0x342 knock-down fall: -= /16 from pose[12].vx and pose[10].vx; decays 1/16; zeroed on landing (named by the pose component it moves, not a world axis; which joint is open)
    s16 pose12VelZ;             // 0x344 knock-down fall: pose[12].vz -= (pose12VelZ - fallVelY) / 16; +0x10 per frame; bounces -v/2+4 when pose[12].vz reaches pose[1].vy (named by the pose component it moves, not a world axis; which joint is open)
    s16 pose12VelY;             // 0x346 knock-down fall: -= /16 from pose[12].vy and pose[10].vy; seeded from fallVelZ; zeroed on landing (named by the pose component it moves, not a world axis; which joint is open)
    s16 unk348;             // 0x348 the unused first halfword of a 4-halfword knock-down fall group (see unk338); no
                            //      access in retail or the prototype
    s16 pose13VelX;             // 0x34A knock-down fall: the same as pose12VelX for pose[13] / pose[11] (named by the pose component it moves, not a world axis; which joint is open)
    s16 pose13VelZ;             // 0x34C knock-down fall: the same as pose12VelZ for pose[13] (named by the pose component it moves, not a world axis; which joint is open)
    s16 pose13VelY;             // 0x34E knock-down fall: the same as pose12VelY for pose[13] / pose[11] (named by the pose component it moves, not a world axis; which joint is open)
    s16 unk350;             // 0x350 the unused first halfword of a 4-halfword knock-down fall group (see unk338); no
                            //      access in retail or the prototype
    s16 pose8VelX;              // 0x352 knock-down fall: pose[8].vx += pose8VelX / 16 (pose[8] takes the left glove), decays 1/16 (named by the pose component it moves, not a world axis; which joint is open)
    s16 pose8VelZ;              // 0x354 knock-down fall: pose[8].vz -= (pose8VelZ - pose23VelY / 2) / 16; +0x10 per frame; bounces when pose[8].vz < pose[1].vy - 0x10 (named by the pose component it moves, not a world axis; which joint is open)
    s16 pose8VelY;              // 0x356 knock-down fall: pose[8].vy += pose8VelY / 16, decays 1/16 (named by the pose component it moves, not a world axis; which joint is open)
    s16 unk358;             // 0x358 the unused first halfword of a 4-halfword knock-down fall group (see unk338); no
                            //      access in retail or the prototype
    s16 pose9VelX;              // 0x35A knock-down fall: the same as pose8VelX for pose[9] (right glove) (named by the pose component it moves, not a world axis; which joint is open)
    s16 pose9VelZ;              // 0x35C knock-down fall: the same as pose8VelZ for pose[9] (named by the pose component it moves, not a world axis; which joint is open)
    s16 pose9VelY;              // 0x35E knock-down fall: the same as pose8VelY for pose[9] (named by the pose component it moves, not a world axis; which joint is open)
    s16 unk360;             // 0x360 the unused first halfword of a 4-halfword knock-down fall group (see unk338); no
                            //      access in retail or the prototype
    s16 fallAngle;          // 0x362 Boxing_Atan2_80110B90 of the knock-down blow (vx, |vz|); pose[0].vy (root rotation) eases toward it while down, and Boxing_UpdateBoxer_80108468 passes it to Boxing_PoseFromAnim_8010A720 as the angle
    s16 pose23VelY;                 // 0x364 moves pose[2].vy / pose[3].vy during the fall (+0x20 per frame, bounce when their sum < -0x1F); also feeds pose[4].vx and pose8VelZ/pose9VelZ; too many consumers for a pose-component name
    s16 unk366;             // 0x366 -(c * 4400) / 256 in the knockdown setup of Boxing_UpdateBoxers_80108668 (next to pose23VelY's -(c * 4000) / 256); nothing reads it
    s16 blowPose4Z;                 // 0x368 blow angle * c / 2 at the knock-down, decays 1/32, pose[4].vz = angdiff(0, blowPose4Z) >> 4
    s16 gloveGapSum;            // 0x36A += hypot(stick target - glove offset) >> 12 per glove per frame (damped when the glove is further out than its target), -2 per frame, clamped 0..0x6000, doubled at a knock-down
    s16 gloveGapLevel;          // 0x36C (gloveGapSum - 0x1000) >> 8, doubled-minus-0x10 above 0x10, 0 below; divides the get-up drain and maxHealth regen, picks the KO-win script (0 / > 0 / >= 0x21)
    s16 phase;                  // 0x36E += phaseStep each frame and copied to pose[16].vz; sinTable[(phase >> 2) & 0x3FF] sets the lowHealthEffect brightness
    s16 phaseStep;              // 0x370 per-frame step of phase: eased to 0x100 when maxHealth < 0x1800 else 0x40; while down to clamp(damageBuildup >> 6, 0x40, 0x100)
    s16 stickSpin[2];       // 0x372 per stick: += |stickAngleVel|, decays 1 / 8; stickSpin[0] + stickSpin[1] speeds the get-up drain of damageBuildup
    s16 stickAngle[2];      // 0x376 per stick (left, right): last frame's Atan2 of the stick pair
    s16 stickAngleVel[2];   // 0x37A per stick: angle delta * stick length / 128, smoothed 7 / 8
    s16 stickLYHistory[8];  // 0x37E 8-frame ring of the left stick y, weighted by D_80100020_stickHistoryWeights for the peak hold
    s16 stickRYHistory[8];  // 0x38E the same for the right stick y
    s16 stickHistoryIndex;  // 0x39E ring index, (+ 1) & 7 per frame
    s16 slot;               // 0x3A0 0 = player 1, 1 = player 2
    s16 id;                 // 0x3A2 boxer id (D_8012F044_boxerNames); 0x14 or more = the training target
    void *model[2];         // 0x3A4 model, one per viewport (BXSARU.BIN entry and its copy)
    u8 *skeleton;           // 0x3AC per-bone data from the same entry (vertex count, offset)
    u8 *anim;               // 0x3B0 current animation (D_80135D84_anims)
    s16 animFrame;          // 0x3B4
    u16 *animScript;        // 0x3B8 animation script (Boxing_StartAnimScript_8010A3CC)
    s16 altHeadIndex;       // 0x3BC set by animScript command 0x80xx; nonzero = 1-based index into D_80135D24_altBoneVerts of alternate vertices that Boxing_DrawBoxer_80101620 draws for bone 2, the head (runtime, see bones), when its useAltHead is set
    BoxerFT4 shadow[2][8];  // 0x3C0 [buffer][viewport * 4 + foot * 2 + half]
    BoxerDrMode shadowMode[2][4]; // 0x640 [buffer][viewport * 2 + foot]
    BoxerFT4 lowHealthEffect[2][2];   // 0x6A0 [buffer][viewport], drawn at bones[13] when down or health < 0x1800
    BoxerDrMode lowHealthEffectMode[2][2]; // 0x740
    s16 stick[4];           // 0x770 stick input: left x, left y, right x, right y
    BoxerCpuParams *cpuParams; // 0x778 AI parameter set
    s16 cpuPunchTimer[2];   // 0x77C
    u8 pad780[4];           // 0x780 no access in retail or the prototype
    u16 cpuTimer;           // 0x784 low 12 bits countdown; 0x2000 guard weave, 0x4000 no new punch, 0x8000 reload from CpuParams.timerReload else timerReloadAlt (Boxing_CpuControl)
    s16 padPort;            // 0x786
    BoxerTile healthBar[5][2]; // 0x788 [bar][buffer]: health, regenerable, lost, and the two blend pixels
} Boxer; // 0x828

// Boxer.flags, seen in RAM in a championship bout reached from the title by its menus (an analog pad; the player's
// boxer given no input, the fight clock held at 0 by hand at Boxing_FightFrame_8011493C's entry on each call, that
// boxer's health and maxHealth written 0x400 by hand once 8 VSyncs into the fight and his damageBuildup written 0x7000
// by hand once 5 VSyncs into his knock-down, the only one); MINI2 updates once per VSync. COUNTED_OUT on the row his
// downTimer ran out (the game's BOXING_GAME_BOXER0_LOST and the KO phase on the same row); KO_LIE 6 VSyncs later, when
// the fall animation reached its end and a new animation started at frame 0; KO_STILL 2 VSyncs after that, at that
// animation's end (from the code it then holds its last frame). From the code: Boxing_UpdateDowned_8010559C runs the
// count-out animations only with COUNTED_OUT, sets KO_LIE at the first animation end and KO_STILL at the next, playing
// SE 0xC once; with KO_STILL on either boxer the KO phase draws a sprite (red letters "KO!" over the boxer in the shots
// from 6 VSyncs after it was set, not in the shot of KO_LIE's first row, seen in game) and Boxing_RunMatch_801158F8
// skips its KO wait ahead. 0x80, set at init (Boxing_InitBoxerPrims_80104FF0), has no reader and stays a number.
#define BOXER_FLAG_COUNTED_OUT 0x10
#define BOXER_FLAG_KO_LIE 0x40
#define BOXER_FLAG_KO_STILL 0x20

// Boxer.id: the index into the boxers' name table D_8012F044_boxerNames (decoded from MINI2.EXE). 0x14 has no name; it
// is the training target, set by Boxing_RunGame_80116FCC for training and seen there in the game.
#define BOXER_ID_BRUNO 0x00
#define BOXER_ID_FUMP 0x01
#define BOXER_ID_DON 0x02
#define BOXER_ID_HENRI 0x03
#define BOXER_ID_FRANK 0x04
#define BOXER_ID_NAZZ 0x05
#define BOXER_ID_RAGE 0x06
#define BOXER_ID_BIFF 0x07
#define BOXER_ID_ALI 0x08
#define BOXER_ID_KING 0x09
#define BOXER_ID_PUNCH 0x0A
#define BOXER_ID_MARVIE 0x0B
#define BOXER_ID_SUGAZ 0x0C
#define BOXER_ID_BAZ 0x0D
#define BOXER_ID_TY 0x0E
#define BOXER_ID_SKIP 0x0F
#define BOXER_ID_GLOVE 0x10
#define BOXER_ID_BULLY 0x11
#define BOXER_ID_DUFF 0x12
#define BOXER_ID_HITMAN 0x13
#define BOXER_ID_TRAINING_TARGET 0x14

#endif
