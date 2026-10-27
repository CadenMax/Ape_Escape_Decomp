#ifndef ROOMGRID_H
#define ROOMGRID_H

// An RGB colour plus a pad byte. Four u8s, so a whole-colour copy is an unaligned
// 4-byte copy (lwl/lwr, swl/swr) and a clear is `*(s32 *)&colour = 0`.
typedef struct RoomColour {
    u8 r;                   // 0x00
    u8 g;                   // 0x01
    u8 b;                   // 0x02
    u8 pad;                 // 0x03
} RoomColour;

// A section word of the room file: low byte the type, >> 8 the word offset.
typedef union {
    u32 w;
    u8 b;
} SectionWord;

// The room file header (Room_Enter_80031B80 walks its sections), also the current room's header Game.roomHeader.
typedef struct RoomFileHdr {
    s32 flags;                          // bit 0: RoomGrid_Draw returns at once; bit 1: no ground grid (Room_SetupModels and Ground_GetHeight skip it); bit 2: passed into RoomModel_Draw's emit flags by RoomModels_Draw
    s32 roomMapOfs;                     // word offset of the room map
    s32 modelTableOfs;                  // word offset of the model table
    s32 modelPlacementsOfs;             // word offset of the model count word, placements follow
    s32 offsetTableOfs;                 // word offset of a table of 5 byte offsets: floor grid, floor nodes, room objects, path nodes, links (Room_Enter)
    u16 unk14;                          // 0x14 file data: no code reads it, in retail or the 1999 prototype
    u16 unk16;                          // RoomGrid_Draw_80043AAC's lim
    CVECTOR bgBottomColour;             // colour of Hud_Draw_8005E120's full-width tile at the back of the OT, from the split
                                        //      y = 0x80 - D_800E798E_viewMatrixM21 / 16 down
    CVECTOR bgTopColour;                // colour of the same kind of tile from y 0 to the split
    RoomColour fogColour;               // fog colour, copied to D_800EC060_roomGrid.fogColour
    u8 fadeR;                           // fade texture target colour r
    u8 fadeG;                           // fade texture target colour g
    u8 fadeB;                           // fade texture target colour b
    u8 unk27;
    u16 fogOn;                          // non-zero: fogStart = fogNear and fogScale = 0x1000000 / (fogFar - fogNear) (Room_Enter then overwrites the scale with 0xF000); 0: fogStart 0x4B0
    u16 fadeTex;                        // non-zero = build the fade textures
    u16 fogNear;                        // fog start depth
    u16 fogFar;                         // fog end depth
    u16 fadeDepthStart;                 // OT depth of the first fade layer (Room_DrawFadeTextures)
    u16 fadeDepthEnd;                   // OT depth of the last fade layer
    SectionWord sections[8];            // 8 section words: low byte type, >> 8 word offset
} RoomFileHdr;

// The current room's ground grid and render settings: the single object
// D_800EC060_roomGrid, 0x30 bytes (the next symbol, D_800EC090_viewCameraRotMatrix, starts at +0x30;
// the Game block D_800EC410_game follows at 0x800EC410). Room_SetupModels_8003246C
// fills the grid part (0x00-0x14) from the room map, Room_Enter_80031B80 the fog
// and Room_BuildHalfMap_80043918 the half map. Two fields have absolute aliases,
// which stay as they are: D_800EC084_fogScale = fogScale, D_800EC088_fogStart =
// fogStart. Evidence: docs/room-models.md.
typedef struct RoomGrid {
    u16 w;                  // 0x00 cells along X (0x200 units each); Collision_Update clamps x to +-(w - 1) << 8
    u16 d;                  // 0x02 cells along Z
    s32 colourCount;            // 0x04 words in colours (room map header n)
    u32 *cells;             // 0x08 w * d cell words: bit 0 tested by Room_BuildHalfMap; bit 11 adds bits 12-14 to the triangle type and bits 16+ go to scratchpad +0x3F8 (Ground_GetHeight)
    u32 *colours;               // 0x0C colourCount colour words, lit into the scratchpad colour table by RoomGrid_Draw
    u32 *colourIndices;                 // 0x10 w * d * 2 words after the cell words (Room_SetupModels_8003246C in room_enter.c); colour indices: RoomGrid_Draw reads them two per cell into its per-quad ci word (rotating their bytes together with the UVs) and Gfx_EmitDepthCuedGT4 uses ci[0..3] as indices into the lit copy of colours (RoomGrid_Draw_80043AAC and Gfx_EmitDepthCuedGT4_80044F14 in room_area.c)
    s16 *heights;           // 0x14 (w + 1) * (d + 1) corner heights, then w * d centre heights (Ground_GetHeight)
    u8 *halfMap;            // 0x18 (w / 2) * (d / 2) bytes, 0xFF where none of the 2x2 cells has bit 0 (Room_BuildHalfMap)
    RoomColour fogColour;   // 0x1C far (fog) colour: SetFarColor (Room_ApplyFog) and the GTE RFC/GFC/BFC (Model_EmitPrims)
    RoomColour backColour;  // 0x20 back colour: SetBackColor in the cutscene draw commands; set by cutscene commands 6/7
    s32 fogScale;           // 0x24 depth-cue scale; Room_Enter computes 0x1000000 / (far - near), then overwrites it with 0xF000; copied to scratchpad +0x3C0 (alias D_800EC084_fogScale)
    s32 fogStart;           // 0x28 depth-cue start, 0x4B0 with no fog; copied to scratchpad +0x3C2 (alias D_800EC088_fogStart)
    s32 modelFarZ;              // 0x2C fogStart * 4 + 0x400 (Room_Enter, Cutscene_EndInGame); RoomModels_Draw skips a room model whose view-space z is beyond it unless its bits 0xF00 are all set
} RoomGrid;

#ifndef DECLARES_D_800EC060_roomGrid
extern RoomGrid D_800EC060_roomGrid;
#endif

#endif
