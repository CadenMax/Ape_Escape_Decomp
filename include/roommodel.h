#ifndef ROOMMODEL_H
#define ROOMMODEL_H

// The head of a prim record of a model's prim list: the GPU code and the record's length in words,
// then two words of vertex indices.
typedef struct PrimHead {
    union { struct { u8 b0, len, b2, code; } b; u32 w; } w0;
    u32 w1;
    u32 w2;
} PrimHead;

// A prim record's head with its vertex indices as halfwords (the screen-space drawers).
typedef struct PrimIdx {
    u8 b0, len, b2, code;
    u16 unk4[4];                        // vertex indices
} PrimIdx;

// A room model header: the model data RoomModel.model points at.
typedef struct RoomModelHdr {
    u32 flags;                  // 0x00 low byte = model type; 0x100000 colour-animated, 0x200000 morphing, 0x2000 frame set by code
    u16 nframes;                // 0x04 colour frames (RoomModel_Draw_80017F1C)
    u16 nkeys;                  // 0x06 morph keys (RoomModel_ProjectMorph_800168E8)
    u16 unk8;                   // 0x08
    u16 unkA;                   // 0x0A
    u16 tblofs;                 // 0x0C word offset of the frame table (its first u16 is the frame count)
    u16 count;                  // 0x0E colour words per frame
    u16 vertsOfs;               // 0x10 word offset of the vertex array from the header
    u16 nverts;                 // 0x12 vertex count
    u16 primsOfs;               // 0x14 word offset of the primitive list from the header
    u16 unk16;                  // 0x16
    u32 colours[0];             // 0x18 the vertex colours follow the header
} RoomModelHdr;

// A room model vertex, or the two words it makes (RoomModel_Project_8001610C loads them that way).
typedef union RoomVert {
    SVECTOR v;
    struct { u32 xy; u32 z; } w;
} RoomVert;

// One placed room model: D_800B4E24_roomModels[D_800EC410_game.modelCount], 0x20 bytes each,
// allocated by Room_SetupModels_8003246C and filled from the room's
// placement records (D_800EC410_game.modelPlacements) by RoomModel_Bind_80015C54. The first 0x10 bytes
// are the same model words the object header starts with (include/player.h).
// Evidence: docs/room-models.md.
typedef struct RoomModel {
    RoomModelHdr *model;        // 0x00 model header; flags low byte = model type (3 = own matrix, 4/5 = drawn in every area); flags 0x2000 = frame set by code, not stepped (Room_SetupModels clears 0xE000)
    u32 *colors;                // 0x04 vertex colours (model + 0x18), header count words per frame; RoomModel_Draw blends two frames of them for colour-animated (0x100000) headers
    PrimHead *prims;            // 0x08 primitive list (model + primsOfs words), passed to Model_EmitPrims
    RoomVert *verts;            // 0x0C vertex array (model + vertsOfs words), 8 bytes per vertex; the morph keys for 0x200000 headers
    s16 posX;               // 0x10
    s16 posY;               // 0x12
    s16 posZ;               // 0x14
    u16 areaMask;           // 0x16 areas it is drawn in (Room_AreaMaskAt_8004628C); 0 = hidden, 0xFFFF = always
    u16 frame;                  // 0x18 animation frame: RoomModels_Draw_80016F54 steps it each frame (RoomModel_StepFrame) unless the header has 0x2000, in which case the code writes it directly as 4.12 (key << 12 | blend)
    u16 animFlags;              // 0x1A bit 0 (header 0x4000) = frame not stepped, bit 1 (header 0x8000) = hold the last frame instead of wrapping to 1
    s32 rotOrMtx;               // 0x1C MATRIX * for model type 3, else the placement's rotation word (an angle, 0x1000 = full turn; runtime evidence/exp-roommodel-rot-and-msgobj-dir.json.gz)
} RoomModel;

extern RoomModel *D_800B4E24_roomModels;
extern void RoomModels_Draw_80016F54(void);

// A model header (the zako, player, gadget and object models of the model files): the bone count (for a rigid model,
// the bone it hangs on), the vertex and colour counts, then the colour words.
typedef struct ModelHdr {
    s32 unk0;               // 0x0
    u16 boneCount;          // 0x4 bone count (bone records, boneAngles, matrices); Model_BindRigid_80015D30: the bone the model hangs on
    u16 vertCount;          // 0x6 vertex count (8-byte verts; 16-byte in Model_BindWide / BindAuto with +0xA set)
    u16 colourCount;        // 0x8 CVECTOR colour words after the header (+0xC)
    u16 unkA;               // 0xA
    u32 colours[1];         // 0xC the colour words (CVECTOR words, colourCount of them)
} ModelHdr;

// A model placement record of the room file: D_800EC410_game.modelPlacements[i] places D_800B4E24_roomModels[i].
typedef struct ModelPlacement {
    u16 model;              // 0x0 entry of Game.modelTable (ModelTableEntry) the model is bound from
    u16 rot;                // 0x2 placement Y rotation: RotMatrixY (RotMatrixY, SDK) builds the type-3 model matrix from it; other types keep it in RoomModel.rotOrMtx
    u16 x;                  // 0x4 position, copied into RoomModel.posX
    u16 y;                  // 0x6
    u16 z;                  // 0x8
    u16 padA;
} ModelPlacement;

// An entry of D_800EC410_game.modelTable as RoomModel_BindFromTable_80015CE8 and Room_SetupModels_8003246C read
// it: they step the table by entry * 4 and read the halfword 4 bytes on, past the table's first word.
typedef struct ModelTableEntry {
    u8 pad0[4];
    u16 hdrOfs;             // 0x4 word offset of the model header in Game.modelTable
} ModelTableEntry;

#endif
