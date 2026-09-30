#ifndef MONKEY_H
#define MONKEY_H

// One monkey: an entry of D_800E55C0_monkeys[8] (stride 0x250, cleared as 0x94
// words by func_80010B50). The first 0x60 bytes are the object header shared
// with the player and the RC car (model, position, collision shape).
// Fields are named only where the code or a PCSX-Redux check proves the
// meaning (see docs/monkeys.md); the rest keep their offset name, with a
// comment when there is a likely reading.
typedef struct Monkey {
    s32 model;              // 0x00 model header (bone count at +4)
    u8 pad04[0xC];
    u8 *verts;              // 0x10 vertex array, 8 bytes per vertex
    s32 boneMats;           // 0x14 MATRIX * per bone
    s32 animData;           // 0x18 animation data (from D_800EC410)
    u8 rootTrans[8];        // 0x1C root-bone translation
    s32 posX;               // 0x24 position (also the start of the collision shape)
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C
    s32 unk30;              // 0x30 probably displacement
    s32 unk34;              // 0x34
    s32 unk38;              // 0x38
    SVECTOR prevDir;        // 0x3C facing direction last frame
    s16 unk44;              // 0x44 probably the collision radius (0x40)
    s16 unk46;              // 0x46
    s16 unk48;              // 0x48
    s16 collFlags;          // 0x4A collision-shape flags (0x8000 = registered)
    s16 collNode;           // 0x4C collision node index (Collision_Set)
    s16 unk4E;              // 0x4E
    s32 contact;            // 0x50 bits 28-31 kind of object touching, low 12 bits collider index
    u8 pad54[8];
    u16 animFrame;          // 0x5C
    s16 unk5E;              // 0x5E copy of the animation id
    SVECTOR dir;            // 0x60 facing direction
    SVECTOR toDest;         // 0x68 direction to dest (0x1000 at spawn)
    SVECTOR vel;            // 0x70 per-frame velocity added to the position
    u8 action;              // 0x78 current action
    u8 alerted;             // 0x79 1 while chasing Spike (the alerted decision sets it, the calm one clears it)
    u8 state;               // 0x7A 0 spawned, 1 far, 2 empty/removed, 3 being caught, 4 active
    u8 nearSlot;            // 0x7B slot in D_800E55B0_nearMonkeys
    u8 id;                  // 0x7C monkey id
    u8 pad7D;
    s16 animStart;          // 0x7E animation start frame
    s16 screenX;            // 0x80
    s16 screenY;            // 0x82
    SVECTOR angVel;         // 0x84 turn per frame (RotMatrix'd into dir)
    s16 unk8C;              // 0x8C
    s16 unk8E;              // 0x8E probably hit points (1000; -300..-500 per hit)
    u16 catchFlash;         // 0x90 capture-flash countdown
    s16 unk92;              // 0x92 probably an action timer
    s16 unk94;              // 0x94 probably turn steps remaining
    s16 moveTime;           // 0x96 frames spent in the current move
    s16 unk98;              // 0x98 countdown
    s16 unk9A;              // 0x9A countdown
    MATRIX mat;             // 0x9C
    VECTOR dest;            // 0xBC destination position
    u8 padCC[8];
    s8 unkD4;               // 0xD4 countdown
    u8 lod;                 // 0xD5 level of detail
    u8 startNodeCount;      // 0xD6 candidate start nodes
    u8 routeLen;            // 0xD7
    u8 routeStep;           // 0xD8
    u8 waitCount;           // 0xD9
    u8 stepWait[8];         // 0xDA wait per route step
    u8 unkE2;               // 0xE2 probably a hit cooldown
    u8 hopCount;            // 0xE3
    s16 hopBaseY;           // 0xE4
    s16 goalNode;           // 0xE6
    s16 visitedNodes;       // 0xE8 bitmask
    s16 unkEA;              // 0xEA probably a goal timer (> 0xA8C picks a new goal)
    s16 unkEC;              // 0xEC probably the previous node (-1 = none)
    s16 unkEE;              // 0xEE
    s16 unkF0;              // 0xF0
    u16 nodeHistory[6];     // 0xF2
    u16 padFE;
    VECTOR turnFrom;        // 0x100
    VECTOR turnTo;          // 0x110
    s16 turnLeft;           // 0x120 turn steps left
    s16 turnTotal;          // 0x122
    s16 unk124;             // 0x124 countdown
    u16 hitKind;            // 0x126 last hit (8 = net -> caught, 0xB = attack)
    u16 moveLen;            // 0x128 length of the current move
    u16 pad12A;
    VECTOR jumpStart;       // 0x12C
    VECTOR jumpVel;         // 0x13C
    s32 unk14C;             // 0x14C probably the helmet-lamp colour (texture offset)
    s16 unk150;             // 0x150 its change timer
    u16 pad152;
    s32 unk154;             // 0x154
    s16 unk158;             // 0x158 countdown
    u16 pad15A;
    s32 loopSnd0;           // 0x15C looping-sound handle (sound 0x6050)
    s32 loopSnd1;           // 0x160 looping-sound handle (sound 0x602D)
    u16 pad164;
    s16 velDamp;            // 0x166 velocity damping
    s16 shadowSize;         // 0x168
    u16 pad16A;
    void *animTable;        // 0x16C {start, end} per animation id
    s16 animSpan;           // 0x170
    s16 animOfs;            // 0x172
    u16 unk174;             // 0x174 countdown
    s16 nodeScore[50];      // 0x176 per neighbour node
    u8 nodeBlocked[50];     // 0x1DA per neighbour node
    s32 targetDist;         // 0x20C distance to the chase target (D_800B4DB8)
    s32 playerDist;         // 0x210 distance to Spike
    s32 destDist;           // 0x214 distance to dest
    s32 destDist2;          // 0x218 distance to dest, second metric
    s32 targetAngle;        // 0x21C angle from facing to the target
    s16 unk220;             // 0x220 probably the speed (200 at spawn)
    s8 unk222;              // 0x222 repeat counter
    u8 pad223;
    s16 edgeA;              // 0x224 current edge (node pair)
    s16 edgeB;              // 0x226
    u32 edgeFlags;          // 0x228 from D_800B4DDC
    u16 unk22C;             // 0x22C
    u8 unk22E;              // 0x22E
    u8 pad22F;
    s32 unk230;             // 0x230 orbit / hover state (actions 30/32)
    s32 unk234;             // 0x234
    s32 unk238;             // 0x238
    s32 unk23C;             // 0x23C
    s16 unk240;             // 0x240
    s16 unk242;             // 0x242
    s16 unk244;             // 0x244
    s16 unk246;             // 0x246
    union {
        u32 w;              // bit 30 collision off, bit 31 hidden
        u16 h[2];
        u8 b[4];            // b[0], b[1] counters; b[1] also a frame stamp
    } flags;                // 0x248
    u32 unk24C;             // 0x24C bit 1 = registered with collision
} Monkey;

#endif
