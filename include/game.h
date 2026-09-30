#ifndef GAME_H
#define GAME_H

// D_800EC410: the main game block (0x82E0 bytes; D_800F46F0 follows).
//   0x0000-0x80FF  graphics: packet cursor, ordering table, the two draw buffers
//   0x8100-0x819B  game state: mode, level, room, exit reason, lives, clock, monkey counts
//   0x819C-0x82DF  the loaded room: file pointers set by Room_Enter_80031B80, the camera, counts
// D_800F4410 (= +0x8000) and D_800EC414 (= .prim) are separate alias symbols
// the original code also uses. Evidence: docs/game-block.md.

// Psy-Q libgpu's RECT / DRAWENV / DISPENV layouts.
typedef struct PsxRect {
    s16 x, y, w, h;
} PsxRect;

typedef struct PsxDrawEnv {
    PsxRect clip;           // 0x00
    s16 ofs[2];             // 0x08
    PsxRect tw;             // 0x0C
    u16 tpage;              // 0x14
    u8 dtd;                 // 0x16
    u8 dfe;                 // 0x17
    u8 isbg;                // 0x18
    u8 r0, g0, b0;          // 0x19
    u32 dr_env[16];         // 0x1C DR_ENV packet
} PsxDrawEnv;

typedef struct PsxDispEnv {
    PsxRect disp;           // 0x00
    PsxRect screen;         // 0x08
    u8 isinter;             // 0x10
    u8 isrgb24;             // 0x11
    u8 pad0, pad1;
} PsxDispEnv;

// One draw buffer: DRAWENV, DISPENV, the 4096-entry ordering table, then the
// base of the buffer's packet area (loaded into Game.prim on a buffer swap).
typedef struct DrawBuffer {
    PsxDrawEnv draw;        // 0x00
    PsxDispEnv disp;        // 0x5C
    u32 ot[0x1000];         // 0x70
    u32 otTerm;             // 0x4070 terminator packet: 0xFFFFFF, ot[0] links to it (func_8005DF78)
    void *primBase;         // 0x4074 set by bns/007000 func_80136A38, loaded by func_801362A8
} DrawBuffer;

// The same buffer seen from its ordering table (the tag24.h `&buf->ot[0xFFF]` idiom):
// (OtBuf *)D_800EC410.db[i].ot.
typedef struct OtBuf {
    u32 ot[0x1000];
    u8 pad[0x78];
} OtBuf;

// 4 bytes copied as a unit (lwl/lwr, swl/swr).
typedef struct Bytes4 {
    u8 b[4];
} Bytes4;

typedef struct Game {
    u32 frame;                      // 0x0000 frame counter
    void *prim;                     // 0x0004 packet write cursor (D_800EC414)
    u32 *ot;                        // 0x0008 current ordering table
    s32 bufIdx;                     // 0x000C draw buffer being built (0/1)
    DrawBuffer db[2];               // 0x0010
    s32 unk8100;                    // 0x8100 bit 0 tested every frame by Game_InGame
    s32 unk8104;                    // 0x8104
    u8 stageName[0x10];             // 0x8108 glyph bytes (ASCII - 0x31)
    u8 pad8118[0x10];
    u16 gameMode;                   // 0x8128 docs/game-modes.md
    u16 stageKind;                  // 0x812A Room_Kind_80010CA4(level)
    u16 level;                      // 0x812C
    u16 room;                       // 0x812E room to enter / current room
    u16 unk8130;                    // 0x8130 per-level count from the level table
    u16 entrance;                   // 0x8132 Game_Transition's third argument
    union {
        u8 b;
        u16 h;
    } exitReason;                   // 0x8134 set by Game_Transition_8005D130 (read as a byte or a halfword)
    u16 unk8136;                    // 0x8136 probably "stage already cleared"
    u16 unk8138;                    // 0x8138 transition kind (1-4)
    s16 unk813A;                    // 0x813A transition timer
    u16 savedBufIdx;                // 0x813C bufIdx saved during a transition
    u16 unk813E;                    // 0x813E keep-last-frame flag during a transition
    u8 unk8140;                     // 0x8140 option toggle (Pause_OptionsScreen)
    u8 unk8141;                     // 0x8141
    u16 unk8142;                    // 0x8142 option toggle (Pause_OptionsScreen)
    u16 lives;                      // 0x8144
    u16 pad8146;
    s32 stageClock;                 // 0x8148 PAL frames (Hud_DrawTime)
    s32 bestTime;                   // 0x814C for the current level
    s32 unk8150;                    // 0x8150
    s32 unk8154;                    // 0x8154
    u16 unk8158;                    // 0x8158 stage sub-mode
    u16 unk815A;                    // 0x815A
    u16 unk815C;                    // 0x815C
    u16 unk815E;                    // 0x815E
    u16 unk8160;                    // 0x8160 saturating counter kept in the save
    u16 cutscene;                   // 0x8162 scene for mode 0x1A
    u16 demoIdx;                    // 0x8164 attract demo
    u16 arcadeGame;                 // 0x8166 arcade mini-game for exit reason 21
    u16 unk8168;                    // 0x8168 probably the ZAKO kill counter
    s16 unk816A;                    // 0x816A
    s16 unk816C;                    // 0x816C
    s16 monkeysCaught;              // 0x816E this stage
    s16 unk8170;                    // 0x8170
    s16 unk8172;                    // 0x8172
    u8 savedMonkeyStates[8];        // 0x8174 copied back to D_800E55C0_monkeys[i].state
    u8 pad817C[0x10];
    s16 totalMonkeys;               // 0x818C developer menu "total monkeys"
    s16 unk818E;                    // 0x818E
    s16 monkeysToCatch;             // 0x8190 HUD monkey heads
    s16 unk8192;                    // 0x8192
    u8 *unk8194;                    // 0x8194
    s32 unk8198;                    // 0x8198
    void *levelHeader;              // 0x819C 0x80154000 + level table entry
    void *roomMap;                  // 0x81A0 room map header (w, h, n, data)
    u8 *unk81A4;                    // 0x81A4
    s32 playerAnim;                 // 0x81A8 Spike's animation data
    s32 monkeyLods[4];              // 0x81AC monkey model per level of detail
    s32 monkeyAnimA;                // 0x81BC monkey animation data
    s32 monkeyAnimB;                // 0x81C0
    u8 pad81C4[0x40];
    u16 *unk8204;                   // 0x8204
    s32 *unk8208;                   // 0x8208
    s32 *unk820C;                   // 0x820C
    void *unk8210;                  // 0x8210 room file table
    struct RoomObj *roomObjs;       // 0x8214 roomObjCount entries
    s16 *areaGrid;                  // 0x8218 collision / area grid
    void *pathNodes;                // 0x821C
    void *links;                    // 0x8220
    void *spawnGroups;              // 0x8224
    struct SpawnEntry *spawnEntries; // 0x8228 spawnGroupCount groups of 8 bytes
    void *modelTable;               // 0x822C
    void *modelPlacements;          // 0x8230 {u16 model, rot, x, y, z, pad} x modelCount
    void *unk8234;                  // 0x8234 probably the sound overlay
    s32 unk8238;                    // 0x8238 probably the sound bank data
    void *stageData;                // 0x823C 0x80154000
    void *triggerZones;             // 0x8240 0x28 bytes each, triggerZoneCount
    u16 unk8244;                    // 0x8244
    u16 unk8246;                    // 0x8246
    s32 monkeyData;                 // 0x8248 Monkeys_InitRoom
    void *zakoData;                 // 0x824C
    void *itemData;                 // 0x8250 the room's .ITM file
    void *soundHeader;              // 0x8254
    void *cameraData;               // 0x8258 -> D_800E6990_cameraCtl
    void *cameraTable;              // 0x825C 0x80102800
    SVECTOR cameraEye;              // 0x8260 D_800F4670_cameraEye
    SVECTOR cameraAt;               // 0x8268 D_800F4678_cameraAt
    u16 unk8270;                    // 0x8270
    u8 pad8272[0x12];
    u32 cameraArea;                 // 0x8284 func_80079858(eye)
    s32 modelCount;                 // 0x8288 D_800B4E24 entries
    s16 roomObjCount;               // 0x828C
    u16 pad828E;
    s32 spawnGroupCount;            // 0x8290
    s32 triggerZoneCount;           // 0x8294
    s16 unk8298;                    // 0x8298 probably the linked room-object index
    u16 pad829A;
    s16 unk829C;                    // 0x829C
    s16 unk829E;                    // 0x829E object interaction state (0/1/2)
    s16 unk82A0;                    // 0x82A0
    u8 pad82A2[6];
    s32 gridW;                      // 0x82A8
    s32 gridH;                      // 0x82AC
    s32 gridHalfX;                  // 0x82B0 << 8
    s32 gridHalfZ;                  // 0x82B4 << 8
    s32 unk82B8;                    // 0x82B8
    s32 pad82BC;
    u16 unk82C0;                    // 0x82C0
    u16 unk82C2;                    // 0x82C2 debug-menu saved flag
    s32 pad82C4;
    Bytes4 unk82C8;                 // 0x82C8 per-level word, struct-copied from D_800AE9F4 (Room_Enter)
    s32 unk82CC;                    // 0x82CC
    s32 pad82D0;
    s8 selEra;                      // 0x82D4 level-select cursor
    s8 selLevel;                    // 0x82D5
    u8 unk82D6;                     // 0x82D6 set to 1 by the results screen (bns/01D800)
    u8 pad82D7;
    s32 unk82D8;                    // 0x82D8
    s32 pad82DC;
} Game;

#endif
