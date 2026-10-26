// debris.h: the shard / debris effect that nine stage overlays each carry a copy of (FinalGet_ChunksUpdate_8013D4CC and
// FinalGet_FloorDebrisUpdate_801409D4 in final_get, Mechanism_DebrisUpdate_* in rooms 0x51, 0x53 and 0x4E-0x55,
// Mechanism_ShellShardsUpdate_* in rooms 0x38-0x3A and 0x3F-0x43, SpecterLand_Room46Boss_DebrisUpdate_8013DA4C,
// SpecterLand_Room56Boss_UpdateShards_8013D60C, TVTower_UpdateDebris_8013D6BC): each piece is up to four triangles
// rotated on the GTE in the scratchpad and drawn as POLY_G3s. Layout facts only.
// Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef DEBRIS_H
#define DEBRIS_H

#include "gpuwords.h"

// One triangle of a piece: three vertices loaded into the GTE together.
typedef struct DebrisTri {
    SVECTOR v[3];           // 0x00
    u8 pad[8];              // 0x18 no access in retail or the 1999 prototype
} DebrisTri;

// The scratchpad (0x1F800000) work area of the update loops.
typedef struct DebrisScratch {
    MATRIX m;               // 0x00 the piece's rotation, then the view
    MATRIX base;            // 0x20 the view matrix the piece's rotation is combined with
    SVECTOR rot;            // 0x40 the piece's rotation angles
    DebrisTri tri[4];       // 0x48
    u32 sxy[3];             // 0xC8 the projected screen xy of one triangle
    s32 otz;                // 0xD4 its ordering-table depth
} DebrisScratch;

// The packet cursor the loops write through: a draw-mode packet, then the triangles.
typedef union DebrisPacket {
    u8 *b;
    DR_TPAGE *tpage;
    PolyG3Words *polyG3;
} DebrisPacket;

#endif // DEBRIS_H
