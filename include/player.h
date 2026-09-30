#ifndef PLAYER_H
#define PLAYER_H

// Spike: D_800EC2A0_player, 0x14C bytes (func_80010B50 clears 0x53 words).
// The first 0x60 bytes are the object header shared with the monkeys
// (include/monkey.h) and the RC car; the names there match. Several fields are
// also reached through absolute aliases (D_800EC2C4 = posX, D_800EC2FE_playerState,
// D_800EC388 = cookies, D_800EC392_heldGadget...). Evidence: docs/player.md.
typedef struct Player {
    s32 model;              // 0x00 model header
    u8 pad04[0xC];
    u8 *verts;              // 0x10 vertex array
    s32 boneMats;           // 0x14 MATRIX * per bone
    s32 animData;           // 0x18 animation data (per held gadget)
    s16 rootTrans[3];       // 0x1C root-bone translation
    u16 pad22;
    s32 posX;               // 0x24 position (also the start of the collision shape)
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C
    s32 moveX;              // 0x30 this frame's displacement (velocity >> 12)
    s32 moveY;              // 0x34
    s32 moveZ;              // 0x38
    SVECTOR prevDir;        // 0x3C facing direction last frame
    s16 unk44;              // 0x44 probably the collision radius (0x40)
    s16 height;             // 0x46 collision height (0x100)
    s16 unk48;              // 0x48
    s16 collFlags;          // 0x4A collision-shape flags
    s16 collNode;           // 0x4C collision node index (Collision_Set)
    s16 unk4E;              // 0x4E
    u32 contact;            // 0x50 bits 28-31 kind of object touching (8 = a monkey in the net)
    u8 pad54[4];
    s16 unk58;              // 0x58 probably the object Spike stands on (-1 = none)
    u16 pad5A;
    u16 animFrame;          // 0x5C
    u16 state;              // 0x5E Player_SetState (D_800EC2FE_playerState)
    SVECTOR dir;            // 0x60 facing direction
    SVECTOR unk68;          // 0x68 probably the up vector ((0, 0x1000, 0) at spawn)
    s32 stateFlags;         // 0x70
    SVECTOR unk74;          // 0x74 probably the move direction
    s32 unk7C;              // 0x7C
    SVECTOR unk80;          // 0x80 probably a saved copy of dir
    u16 unk88;              // 0x88 next animation frame (blending)
    u16 unk8A;              // 0x8A animation blend, wraps at 0x1000
    u16 unk8C;              // 0x8C blend frames (5 on Player_SetState)
    u16 animSpeed;          // 0x8E 0x1000 = normal
    s32 unk90;              // 0x90 blend pose
    MATRIX rootMat;         // 0x94 root matrix override, used while flags & 1
    s16 unkB4;              // 0xB4 grab point (flags & 2), set by func_80066E88
    s16 unkB6;              // 0xB6
    s16 unkB8;              // 0xB8
    s16 unkBA;              // 0xBA
    s16 unkBC;              // 0xBC
    s16 unkBE;              // 0xBE
    s16 unkC0;              // 0xC0 segment end A (flags & 4), set by func_80066EEC
    s16 unkC2;              // 0xC2
    s16 unkC4;              // 0xC4
    s16 unkC6;              // 0xC6 segment end B
    s16 unkC8;              // 0xC8
    s16 unkCA;              // 0xCA
    s16 unkCC;              // 0xCC position along the segment (0..0x1000)
    s16 unkCE;              // 0xCE segment length
    SVECTOR unkD0;          // 0xD0 segment direction
    SVECTOR unkD8;          // 0xD8 push direction (flags & 8); .pad is its timer
    u32 flags;              // 0xE0 1 rootMat, 2 grab, 4 segment, 8 push
    u32 prevFlags;          // 0xE4 last frame's flags
    s16 cookies;            // 0xE8 health (D_800EC388)
    s16 hurtTimer;          // 0xEA 60 frames of invulnerability after a hit
    s16 unkEC;              // 0xEC index into D_800AF040 (-1 = none)
    u8 unkEE;               // 0xEE
    u8 unkEF;               // 0xEF
    u8 unkF0;               // 0xF0 set to 1 by Player_Damage
    u8 unkF1;               // 0xF1
    s8 heldGadget;          // 0xF2 0 Stun Club, 1 Time Net, ... (D_800EC392_heldGadget)
    s8 prevGadget;          // 0xF3
    u8 colour[4];           // 0xF4 model tint r, g, b (lerps toward colourTarget)
    u8 colourTarget[4];     // 0xF8
    u16 unkFC;              // 0xFC probably frames in the air (>= 6 -> landing damage)
    s16 unkFE;              // 0xFE hard-landing timer
    s16 flyTimer;           // 0x100 compared with the KAKERU fly time
    s16 unk102;             // 0x102
    s16 unk104;             // 0x104 probably the ground slope x (from Ground_HeightAt)
    s16 unk106;             // 0x106 probably the ground slope z
    s32 unk108;             // 0x108 added into the velocity
    s32 unk10C;             // 0x10C
    s32 unk110;             // 0x110
    s32 velX;               // 0x114 horizontal velocity (<< 7)
    s32 unk118;             // 0x118
    s32 velZ;               // 0x11C
    s32 unk120;             // 0x120
    s32 velY;               // 0x124 vertical velocity (<< 7), + gravt per frame
    s32 unk128;             // 0x128
    s32 groundY;            // 0x12C ground height under Spike (Ground_HeightAt)
    s16 lastPos[3];         // 0x130 position last frame (idle test)
    s16 onGround;           // 0x136 0/1 from Ground_HeightAt
    u16 unk138;             // 0x138 probably the zone Spike is in
    u16 unk13A;             // 0x13A previous unk138
    s16 unk13C;             // 0x13C probably the water surface height
    s16 unk13E;             // 0x13E
    u8 pad140[8];
    u16 idleTimer;          // 0x148 counts up while idle; the idle voice plays at 0x385
    u8 unk14A;              // 0x14A probably "idle voice played"
    u8 unk14B;              // 0x14B load-done flag for the idle voice
} Player;

#endif
