#ifndef BOXER_H
#define BOXER_H

// A boxer in Specter Boxing (MINI2.EXE): D_80146380_boxers[2], 0x828 bytes each
// (player 1 at 0x80146380, player 2 at 0x80146BA8). Boxing_InitBoxers_801053FC
// sets both up, Boxing_UpdateBoxers_80108668 runs them each frame (the sticks or
// Boxing_CpuControl_80112378, then Boxing_UpdateBoxer_80108468, then the
// glove/glove and glove/head hit tests), Boxing_DrawBoxer_80101620 draws one.
// The training target is a boxer too, with id 0x14 or more.
// Absolute aliases that stay as they are: D_80146BA8_boxer2 = D_80146380_boxers[1],
// D_80146722_boxer1Id = D_80146380_boxers[0].id, D_80146BB0 = D_80146380_boxers[1].facing.
// include/mini2_inline.h still has an older partial copy of this layout (SeqObj, for
// seq_next); no C file uses it any more.
// Fields are named only where a caller or docs/boxing.md shows the meaning; the
// rest keep their offset name. Evidence: docs/boxer.md.

// One AI parameter set: an entry of the table at 0x8012EB84 (func_8012EB84),
// picked by Boxing_InitCpuParams_8011311C and read by Boxing_CpuControl_80112378.
typedef struct BoxerCpuParams {
    s16 unk0;               // 0x00
    s16 unk2;               // 0x02 shift applied to the stick easing
    s16 unk4[2];            // 0x04
    u16 unk8;               // 0x08
    u16 unkA;               // 0x0A
    u16 unkC;               // 0x0C first value of Boxer.cpuTimer
    u16 unkE;               // 0x0E
    s16 unk10;              // 0x10
    s16 unk12;              // 0x12
    u8 pad14[4];
    s16 unk18;              // 0x18
    u16 unk1A;              // 0x1A
    u8 pad1C[4];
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
    u16 pad2;               // 0x1E
    s32 xy3;                // 0x20
    u8 u3, v3;              // 0x24
    u16 pad3;               // 0x26
} BoxerFT4;

// A DR_MODE, set up by func_8011C468 (SetDrawMode).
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
    u16 flags;              // 0x000 0x80 set at init (Boxing_InitBoxerPrims), 0x10 counted out (downTimer expired, Boxing_UpdateBoxers), 0x40 first count-out anim done, 0x20 second count-out anim done (SE 0xC once; Boxing_UpdateDowned)
    s16 x;                  // 0x002 position
    s16 y;                  // 0x004
    s16 z;                  // 0x006
    s16 facing;             // 0x008 yaw; Boxing_PoseFromIK_8010AD80 builds bodyMat from it
    s16 unkA;               // 0x00A normalised stick vectors (docs/boxing.md)
    s16 unkC;               // 0x00C
    s16 unkE;               // 0x00E
    s16 unk10;              // 0x010
    u8 pad12[2];
    s32 unk14;              // 0x014 left glove pair (docs: target and velocity); hypot(unk14, unk18) is the punch speed in the glove/head test
    s32 unk18;              // 0x018
    s32 unk1C;              // 0x01C right glove pair, the same
    s32 unk20;              // 0x020
    s32 unk24;              // 0x024 left glove push (x, z), set by clashes and hits
    s32 unk28;              // 0x028
    s32 unk2C;              // 0x02C right glove push (x, z)
    s32 unk30;              // 0x030
    s16 unk34;              // 0x034 head sway and its velocity (unk3A-unk3E set by Boxing_ApplyHeadHit_80108280)
    s16 unk36;              // 0x036
    s16 unk38;              // 0x038
    s16 unk3A;              // 0x03A
    s16 unk3C;              // 0x03C
    s16 unk3E;              // 0x03E
    s16 clashCooldown[2];   // 0x040 per glove, 0x13 after a glove/glove clash
    s16 hitCooldown[2];     // 0x044 per glove, 3 after a glove/head hit
    s16 hitsTaken;          // 0x048 +1 per hit landed on this boxer
    u8 pad4A[2];
    s32 health;             // 0x04C 0x4000 = full; a knock-down when it or maxHealth goes below 0 (both clamp to 0 unless gameFlags & 0x200)
    s32 maxHealth;          // 0x050 health regenerates up to this; it regenerates toward 0x4000
    MATRIX bones[14];       // 0x054 bone matrices (Boxing_PoseFromAnim_8010A720, Boxing_PoseFromIK_8010AD80); 2 = head, 5 / 6 = gloves, 11 / 12 = feet
    SVECTOR pose[17];       // 0x214 pose input for Boxing_PoseFromIK_8010AD80 (joint angles and IK targets); pose[0] = root rotation, pose[1] = root offset
    MATRIX bodyMat;         // 0x29C yaw rotation of the body
    MATRIX bodyMatInv;      // 0x2BC its transpose (world to body space)
    SVECTOR head[2];        // 0x2DC head hit point [this frame, last frame] (Boxing_UpdateBodyPoints_8010B960)
    SVECTOR glove[2][2];    // 0x2EC glove hit points [left, right][this frame, last frame]
    SVECTOR rootPos;        // 0x30C bones[0] translation
    SVECTOR feet[2];        // 0x314 x / z under bones 11 / 12; the shadows are drawn here
    s16 stunTimer;          // 0x324 set after a hard hit
    s16 stunLevel;          // 0x326 slows the sticks and drives the vibration
    s16 downTimer;          // 0x328 0x226 on a knock-down, counts down; -1 = counted out
    s16 damageBuildup;      // 0x32A +h*16 per hit while not down, decays while up, +bonus at the knock-down, drains while down (get up below 0); probably a knock-down/recovery meter
    s16 unk32C;             // 0x32C damageBuildup at the knock-down
    s16 knockdowns;         // 0x32E +1 per knock-down
    s16 unk330;             // 0x330
    u8 pad332[2];
    s32 unk334;             // 0x334 cleared on a knock-down
    s16 unk338;             // 0x338 unk33A-unk368: the knock-down fall, set from the blow's direction
    s16 unk33A;             // 0x33A
    s16 unk33C;             // 0x33C
    s16 unk33E;             // 0x33E
    s16 unk340;             // 0x340
    s16 unk342;             // 0x342
    s16 unk344;             // 0x344
    s16 unk346;             // 0x346
    s16 unk348;             // 0x348
    s16 unk34A;             // 0x34A
    s16 unk34C;             // 0x34C
    s16 unk34E;             // 0x34E
    s16 unk350;             // 0x350
    s16 unk352;             // 0x352
    s16 unk354;             // 0x354
    s16 unk356;             // 0x356
    s16 unk358;             // 0x358
    s16 unk35A;             // 0x35A
    s16 unk35C;             // 0x35C
    s16 unk35E;             // 0x35E
    s16 unk360;             // 0x360
    s16 unk362;             // 0x362 direction of the knock-down blow (Boxing_Atan2_80110B90)
    s16 unk364;             // 0x364
    s16 unk366;             // 0x366
    s16 unk368;             // 0x368
    s16 unk36A;             // 0x36A fatigue (docs/boxing.md); doubled on a knock-down, capped at 0x6000
    s16 unk36C;             // 0x36C slows the health regeneration
    s16 unk36E;             // 0x36E
    s16 unk370;             // 0x370
    s16 unk372[2];          // 0x372
    s16 unk376[2];          // 0x376
    s16 unk37A[2];          // 0x37A
    s16 unk37E[8];          // 0x37E
    s16 unk38E[8];          // 0x38E
    s16 unk39E;             // 0x39E
    s16 slot;               // 0x3A0 0 = player 1, 1 = player 2
    s16 id;                 // 0x3A2 boxer id (D_8012F044_boxerNames); 0x14 or more = the training target
    void *model[2];         // 0x3A4 model, one per viewport (BXSARU.BIN entry and its copy)
    u8 *skeleton;           // 0x3AC per-bone data from the same entry (vertex count, offset)
    u8 *anim;               // 0x3B0 current animation (D_800BCE80_anims)
    s16 animFrame;          // 0x3B4
    u8 pad3B6[2];
    u16 *animScript;        // 0x3B8 animation script (Boxing_StartAnimScript_8010A3CC)
    s16 unk3BC;             // 0x3BC set by script command 0x80xx; nonzero = alternate head vertices
    u8 pad3BE[2];
    BoxerFT4 shadow[2][8];  // 0x3C0 [buffer][viewport * 4 + foot * 2 + half]
    BoxerDrMode shadowMode[2][4]; // 0x640 [buffer][viewport * 2 + foot]
    BoxerFT4 lowHealthFx[2][2];   // 0x6A0 [buffer][viewport], drawn at bones[13] when down or health < 0x1800
    BoxerDrMode lowHealthFxMode[2][2]; // 0x740
    s16 stick[4];           // 0x770 stick input: left x, left y, right x, right y
    BoxerCpuParams *cpuParams; // 0x778 AI parameter set
    s16 cpuPunchTimer[2];   // 0x77C
    u8 pad780[4];
    u16 cpuTimer;           // 0x784 low 12 bits countdown; 0x2000 guard weave, 0x4000 no new punch, 0x8000 reload from CpuParams.unkC else unkE (Boxing_CpuControl)
    s16 padPort;            // 0x786
    BoxerTile healthBar[5][2]; // 0x788 [bar][buffer]: health, regenerable, lost, and the two blend pixels
} Boxer; // 0x828

#endif
