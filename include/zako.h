#ifndef ZAKO_H
#define ZAKO_H

// A ZAKO (regular enemy) slot: D_800E6A20_zako[16], 0xE4 bytes each
// (func_80010B50 clears 0x39 words per slot; Zako_UpdateAll_800511C4 steps 0xE4).
// Each frame Zako_UpdateAll calls D_800AF430[type](slot); the handlers live in
// main (0x80053570..0x80055348) and in every BNS stage module. The first 0x60
// bytes are the object header shared with the player and the monkeys
// (include/player.h, include/monkey.h). Evidence: docs/zako.md.
typedef struct Zako {
    s32 model;              // 0x00 model header
    u8 pad04[0xC];
    u8 *verts;              // 0x10 vertex array
    s32 boneMats;           // 0x14 MATRIX * per bone
    s32 animData;           // 0x18 animation data (func_800520C8)
    s16 rootTrans[3];       // 0x1C root-bone translation
    u16 pad22;
    s32 posX;               // 0x24 position
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C
    u8 pad30[0x14];
    s16 unk44;              // 0x44
    s16 viewRadius;         // 0x46 visibility sphere radius (Zako_DrawAll)
    s16 unk48;              // 0x48 probably a hit-sphere size
    s16 unk4A;              // 0x4A probably a hit-sphere size
    s16 unk4C;              // 0x4C
    s16 unk4E;              // 0x4E
    u32 contact;            // 0x50 bits 28-31 kind of object touching (0xB = hit by Spike), low 12 bits collider index
    u8 pad54[8];
    u16 animFrame;          // 0x5C
    s16 unk5E;              // 0x5E probably a status (1 = killed, 2 = hit latch)
    SVECTOR dir;            // 0x60 facing (sin/cos of heading)
    u8 pad68[8];
    u16 unk70;              // 0x70 probably a linked stage-object index (0xFFFF = none)
    u8 unk72;               // 0x72
    s8 unk73;               // 0x73
    s32 unk74;              // 0x74 per-type scratch (often a SVECTOR * attach point)
    s32 unk78;              // 0x78 per-type scratch
    s8 unk7C;               // 0x7C probably a looping-sound handle (-1 = none)
    u8 weight;              // 0x7D knockback scale
    u8 type;                // 0x7E enemy type, indexes D_800AF430
    u8 anim;                // 0x7F animation index into animTable
    u8 state;               // 0x80 AI state (per type)
    u8 life;                // 0x81 hit points, minus hit damage
    u8 kbMode;              // 0x82 knockback mode (0 none, 4 airborne, 5 slide)
    u8 kbIndex;             // 0x83 index into the D_800AF410 knockback table
    u8 hitFlash;            // 0x84 0x14 on a hit
    u8 unk85;               // 0x85 probably the knockback frame counter
    s16 groundY;            // 0x86 ground height cache
    u16 *animTable;         // 0x88 {start, end} frames per animation
    u16 pathLen;            // 0x8C patrol point count
    u8 pathIdx;             // 0x8E current patrol point
    u8 unk8F;               // 0x8F per-type sub-state counter
    void *path;             // 0x90 patrol points
    s16 velX;               // 0x94 added to the position (Obj_ApplyVelocity)
    s16 velY;               // 0x96
    s16 velZ;               // 0x98
    s16 homeX;              // 0x9A spawn position
    s16 homeY;              // 0x9C
    s16 homeZ;              // 0x9E
    s16 unkA0;              // 0xA0 probably the shadow size
    s16 unkA2;              // 0xA2
    s16 unkA4;              // 0xA4 probably the territory radius around home
    s16 unkA6;              // 0xA6 from the spawn entry
    s16 unkA8;              // 0xA8 per-type timer / speed
    s16 unkAA;              // 0xAA probably an orbit angle
    s16 heading;            // 0xAC Obj_TurnToward
    s16 turnLeft;           // 0xAE turn steps remaining
    s16 turnSpeed;          // 0xB0 max turn step
    s16 turnStep;           // 0xB2 signed step per frame
    s32 hit[2];             // 0xB4 hit-sphere records (SLOT())
    s16 unkBC;              // 0xBC probably a target position
    s16 unkBE;              // 0xBE
    s16 unkC0;              // 0xC0
    s16 scaleX;             // 0xC2 per-axis scale when size == 0xFF
    s16 scaleY;             // 0xC4
    s16 scaleZ;             // 0xC6
    u8 size;                // 0xC8 scale in tenths (0xFF = use scaleX/Y/Z)
    u8 countdown;           // 0xC9 Obj_Countdown
    s8 unkCA;               // 0xCA
    s8 slot;                // 0xCB own index in D_800E6A20_zako
    u8 spawner;             // 0xCC spawn-point index (0xFF = none)
    u8 unkCD;               // 0xCD probably the flinch animation
    u8 prevAnim;            // 0xCE animation restored after knockback
    u8 unkCF;               // 0xCF
    s32 unkD0;              // 0xD0 probably the ground info word
    s16 rotX;               // 0xD4 Euler x (flags bits 22-23 == 1)
    s16 rotZ;               // 0xD6 Euler z
    s16 unkD8;              // 0xD8 slide knockback
    u8 unkDA;               // 0xDA
    u8 unkDB;               // 0xDB overrides kbMode
    u8 drops;               // 0xDC drop table index (D_800AF3E0)
    u8 unkDD;               // 0xDD
    u8 unkDE;               // 0xDE
    u8 unkDF;               // 0xDF
    union {
        u32 w;              // bit 3 initialised, bit 4 active, bits 22-23 rotation mode
        u16 h[2];
        u8 b[4];
        struct {
            u32 b0 : 1;
            u32 b1 : 1;
            u32 b2 : 1;
            u32 init : 1;       // bit 3
            u32 active : 1;     // bit 4
            u32 b5 : 1;
            u32 b6 : 1;
            u32 b7 : 1;
            u32 b8 : 1;
            u32 b9 : 1;
            u32 b10 : 1;
            u32 b11 : 1;
            u32 b12 : 1;
            u32 b13 : 1;
            u32 b14 : 1;
            u32 b15 : 1;
            u32 b16 : 1;
            u32 b17 : 1;
            u32 b18 : 1;
            u32 b19 : 1;
            u32 b20 : 1;
            u32 b21 : 1;
            u32 rotMode : 2;    // bits 22-23 (1 = rotX/rotZ Euler)
            u32 b24 : 2;        // bits 24-25, read as a pair (func_80051F3C, func_80052884)
            u32 b26 : 1;
            u32 b27 : 1;
            u32 b28 : 1;
            u32 b29 : 1;
            u32 b30 : 1;
            u32 b31 : 1;
        } bits;             // some handlers use bitfield stores
    } flags;                // 0xE0
} Zako;

#endif
