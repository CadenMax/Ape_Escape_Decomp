#ifndef ROOMMODEL_H
#define ROOMMODEL_H

// One placed room model: D_800B4E24[D_800EC410.unk8288], 0x20 bytes each,
// allocated by Room_SetupModels_8003246C and filled from the room's
// placement records (D_800EC410.unk8230) by func_80015C54. The first 0x10 bytes
// are the same model words the object header starts with (include/player.h).
// Evidence: docs/room-models.md.
typedef struct RoomModel {
    u32 *model;             // 0x00 model header; *model & 0xF = model type, |= 0x2000 hides it
    u8 *prims;              // 0x04 model + 0x18
    u32 *unk08;             // 0x08 model + model[5] words
    u32 *unk0C;             // 0x0C model + model[4] words
    s16 posX;               // 0x10
    s16 posY;               // 0x12
    s16 posZ;               // 0x14
    u16 areaMask;           // 0x16 areas it is drawn in (func_8004628C); 0 = hidden, 0xFFFF = always
    s16 unk18;              // 0x18 probably the animation time (4.12)
    u16 animFlags;          // 0x1A 1 / 2 from the header flags 0x4000 / 0x8000
    s32 mtx;                // 0x1C MATRIX * for model type 3, else the placement rotation
} RoomModel;

#endif
