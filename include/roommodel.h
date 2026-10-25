#ifndef ROOMMODEL_H
#define ROOMMODEL_H

// One placed room model: D_800B4E24_roomModels[D_800EC410_game.modelCount], 0x20 bytes each,
// allocated by Room_SetupModels_8003246C and filled from the room's
// placement records (D_800EC410_game.modelPlacements) by RoomModel_Bind_80015C54. The first 0x10 bytes
// are the same model words the object header starts with (include/player.h).
// Evidence: docs/room-models.md.
typedef struct RoomModel {
    u32 *model;                 // 0x00 model header; low byte = model type (3 = own matrix, 4/5 = drawn in every area); header 0x2000 = frame set by code, not stepped (Room_SetupModels clears 0xE000)
    u8 *colors;                 // 0x04 vertex colours (model + 0x18), header count words per frame; RoomModel_Draw blends two frames of them for colour-animated (0x100000) headers
    u32 *prims;                 // 0x08 primitive list (model + model[5] words), passed to Model_EmitPrims
    u32 *verts;                 // 0x0C vertex array (model + model[4] words), 8 bytes per vertex; the morph keys for 0x200000 headers
    s16 posX;               // 0x10
    s16 posY;               // 0x12
    s16 posZ;               // 0x14
    u16 areaMask;           // 0x16 areas it is drawn in (Room_AreaMaskAt_8004628C); 0 = hidden, 0xFFFF = always
    s16 frame;                  // 0x18 animation frame: RoomModels_Draw_80016F54 steps it each frame (RoomModel_StepFrame) unless the header has 0x2000, in which case the code writes it directly as 4.12 (key << 12 | blend)
    u16 animFlags;              // 0x1A bit 0 (header 0x4000) = frame not stepped, bit 1 (header 0x8000) = hold the last frame instead of wrapping to 1
    s32 rotOrMtx;               // 0x1C MATRIX * for model type 3, else the placement's rotation word (an angle, 0x1000 = full turn; runtime evidence/exp-roommodel-rot-and-msgobj-dir.json.gz)
} RoomModel;

extern RoomModel *D_800B4E24_roomModels;
extern void RoomModels_Draw_80016F54(void);

#endif
