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
    RoomColour fogColour;   // 0x1C far (fog) colour: SetFarColor (func_80031650, Room_ApplyFog) and the GTE RFC/GFC/BFC (Model_EmitPrims)
    RoomColour backColour;  // 0x20 back colour: SetBackColor (func_80031600) in the cutscene draw commands; set by cutscene commands 6/7
    s32 fogScale;           // 0x24 depth-cue scale; Room_Enter computes 0x1000000 / (far - near), then overwrites it with 0xF000; copied to scratchpad +0x3C0 (alias D_800EC084_fogScale)
    s32 fogStart;           // 0x28 depth-cue start, 0x4B0 with no fog; copied to scratchpad +0x3C2 (alias D_800EC088_fogStart)
    s32 modelFarZ;              // 0x2C fogStart * 4 + 0x400 (Room_Enter, Cutscene_EndInGame); RoomModels_Draw skips a room model whose view-space z is beyond it unless its bits 0xF00 are all set
} RoomGrid;

extern RoomGrid D_800EC060_roomGrid;

#endif
