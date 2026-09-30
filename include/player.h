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
    s16 radius;                 // 0x44 collision radius (0x40): summed with the other body's in the push-out tests
    s16 height;             // 0x46 collision height (0x100)
    s16 unk48;              // 0x48
    s16 collFlags;          // 0x4A collision-shape flags
    s16 collNode;           // 0x4C collision node index (Collision_Set)
    s16 unk4E;                  // 0x4E collision-shape life: Collision_Set writes 1 for attack shapes (types 6-8, 12-17) and 0 otherwise; Collision_Update decrements it and frees attack shapes at 0. Always 0 for Spike
    u32 contact;            // 0x50 bits 28-31 kind of object touching (8 = a monkey in the net)
    u8 pad54[4];
    s16 floorObj;               // 0x58 room object under Spike (-1 = none; Collision_FindObjUnder), or the pole / segment he holds (alias D_800EC2F8)
    u16 pad5A;
    u16 animFrame;          // 0x5C
    u16 state;              // 0x5E Player_SetState (D_800EC2FE_playerState)
    SVECTOR dir;            // 0x60 facing direction
    SVECTOR up;                 // 0x68 up vector: (0, 0x1000, 0) at spawn, else the ground normal (-slopeX, 0x200, -slopeZ) normalised and blended per state; second vector of Matrix_FromDirUp
    s32 stateFlags;         // 0x70
    SVECTOR targetDir;          // 0x74 direction dir turns toward (Vec_TurnTowardXZ, 0x155 per step) in turn mode 7 and while climbing; set from the stick by the aim / jump-off actions
    s32 swimPitch;              // 0x7C swim pitch angle: steps by 0x20 toward the stick's up/down target; 0 on entering water
    SVECTOR swimDir;            // 0x80 3D swim direction (dir pitched by swimPitch): the velocity in swim states and the model facing in states 0x46/0x47/0x4C
    u16 blendFrame;             // 0x88 second frame blended with animFrame by animFrac (animFrame + 1, or the Time Net aim pose)
    u16 animFrac;               // 0x8A sub-frame position 0..0xFFF: animSpeed accumulates here and carries into animFrame; also the blend weight toward blendFrame
    u16 blendTimer;             // 0x8C state-change blend: 5 on Player_SetState, counts down, weight blendTimer * 819 from blendPose; 0xFFFF = interpolate animFrame->animFrame+1, 0xFFFE = animFrame->blendFrame (by animFrac)
    u16 animSpeed;          // 0x8E 0x1000 = normal
    s32 blendPose;              // 0x90 frame pointer of the pose at the last Player_SetState, blended out over blendTimer
    MATRIX rootMat;         // 0x94 root matrix override, used while flags & 1
    s16 climbX;                 // 0xB4 climb pole centre x (flags & 2, Player_SetClimb from the cylinder shape x/y/z)
    s16 climbY;                 // 0xB6 climb pole base y: Spike drops off below it (posY > climbY)
    s16 climbZ;                 // 0xB8 climb pole centre z
    s16 climbToLedge;           // 0xBA 1 (shape 0x3B): climbing past the top hangs Spike on a ledge (state 0xE); 0 (shape 0x59): clamped at the top
    s16 climbRadius;            // 0xBC climb pole radius (set, never read)
    s16 climbHeight;            // 0xBE climbable height (shape height - 0x100): the top is climbY - climbHeight
    s16 segAX;                  // 0xC0 segment end A x (flags & 4, Player_SetSegment); the ends are stored 0x100 below the shape (Spike hangs)
    s16 segAY;                  // 0xC2 end A y (+0x100)
    s16 segAZ;                  // 0xC4 end A z
    s16 segBX;                  // 0xC6 segment end B x
    s16 segBY;                  // 0xC8 end B y (+0x100)
    s16 segBZ;                  // 0xCA end B z
    s16 segPos;                 // 0xCC position along the segment, 0x1000 = end A, 0 = end B
    s16 segLen;                 // 0xCE segment length
    SVECTOR segDir;             // 0xD0 segment direction A -> B, normalised
    SVECTOR pushDir;            // 0xD8 push direction (flags & 8, Player_SetPush); .pad is the push timer (PlayerCond_PushTimerDone counts it down)
    u32 flags;                  // 0xE0 requests for the next Player_Update, cleared each frame: 1 rootMat, 2 climb, 4 segment, 8 push, 0x10 board the stage object, 0x20 hop (level exit), 0x40 bounce (trampoline), 0x4000000 just landed
    u32 prevFlags;          // 0xE4 last frame's flags
    s16 cookies;            // 0xE8 health (D_800EC388)
    s16 hurtTimer;          // 0xEA 60 frames of invulnerability after a hit
    s16 surface;                // 0xEC ground surface kind ((ground cell flags >> 1) & 7), index into the D_800AF040 grip table; -1 in the air
    u8 unkEE;                   // 0xEE 1 once the velocity has settled on the current surface (func_800669FC reached its target); while 0 the slope keeps adding to the velocity
    u8 unkEF;                   // 0xEF hits taken while already knocked back (states 0x1B/0x1C); from the 7th the hit becomes the strong knockback 0x202; reset otherwise
    u8 hurtLatch;               // 0xF0 1 after Player_Damage; Player_HandleContact skips Player_Damage while set and clears it when nothing touches Spike (or contacts are ignored)
    u8 hazardTimer;             // 0xF1 frames on a damaging floor (0xF when state 0x4D starts); at 0 Spike is bounced off (velY -0x80000, state 0x2B)
    s8 heldGadget;          // 0xF2 0 Stun Club, 1 Time Net, ... (D_800EC392_heldGadget)
    s8 prevGadget;          // 0xF3
    u8 colour[4];           // 0xF4 model tint r, g, b (lerps toward colourTarget)
    u8 colourTarget[4];     // 0xF8
    u16 fallFrames;             // 0xFC frames falling at the terminal speed (velY clamped at 0x80000); >= 6 on landing costs a cookie
    s16 squashTimer;            // 0xFE 0x3C after a hard landing or a crush hit (0xA00); while > 0 the model is squashed vertically
    s16 flyTimer;           // 0x100 compared with the KAKERU fly time
    s16 unk102;             // 0x102
    s16 slopeX;                 // 0x104 ground slope along x (height change per 0x200; Ground_GetHeight nrm[0])
    s16 slopeZ;                 // 0x106 ground slope along z (Ground_GetHeight nrm[1])
    s32 accelX;                 // 0x108 velocity added this frame (pushes, knockback); between frames it holds the sub-unit remainder of velX
    s32 accelY;                 // 0x10C vertical velocity added this frame (gravity gravt << 7, buoyancy); between frames the sub-unit remainder of velY
    s32 accelZ;                 // 0x110 z counterpart of accelX
    s32 prevVelX;               // 0x114 last frame's x velocity (<< 12): the base the new velX is eased from (func_800669FC limits velX - prevVelX); jump/landing actions scale it. NOTE rename collides with 0x120's new name: land as a swap
    s32 prevVelY;               // 0x118 last frame's y velocity (pairs with velY at 0x124)
    s32 prevVelZ;               // 0x11C last frame's z velocity (swap with 0x128, see prevVelX)
    s32 velX;                   // 0x120 this frame's x velocity (<< 12): set by the state code, eased from prevVelX, + accelX, clamped +-0x40000; moveX = velX / 4096
    s32 velY;                   // 0x124 this frame's y velocity (<< 12): prevVelY + gravity, clamped +-0x80000; moveY = velY / 4096
    s32 velZ;                   // 0x128 this frame's z velocity (<< 12), as velX; moveZ = velZ / 4096
    s32 groundY;            // 0x12C ground height under Spike (Ground_HeightAt)
    s16 lastPos[3];         // 0x130 position last frame (idle test)
    s16 onGround;           // 0x136 0/1 from Ground_HeightAt
    u16 area;                   // 0x138 Room_AreaAt(pos); area kind (>> 12) 1 = water, low nibble = depth class (same as RCCar.area; alias D_800EC3D8)
    u16 prevArea;               // 0x13A last frame's area
    s16 waterY;                 // 0x13C water surface height: top of the water area box (box y - sizeY), updated while in an area of kind 1
    s16 unk13E;                 // 0x13E bottom of the water area box (box y), written with waterY, never read
    u8 pad140[8];
    u16 idleTimer;              // 0x148 counts up while idle; at 0x385 an idle animation (one of 8 from disc file 0x13) is loaded and played in mode 10
    u8 idleAnimQueued;          // 0x14A 1 once the idle animation's disc load is queued
    u8 idleAnimReady;           // 0x14B load-done flag for the idle animation (Cd_Queue writes it); when set Spike enters mode 10
} Player;

#endif
