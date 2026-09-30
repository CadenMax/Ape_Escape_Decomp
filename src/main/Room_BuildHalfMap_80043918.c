#include "ctx.h"

typedef struct {
    u16 w;
    u16 h;
    s32 unk4;
    s32 *map;
} Grid;

extern Grid D_800EC060_roomGrid;
extern u8 *Mem_BumpAlloc_8008C298(s32);

// Allocates a half-resolution byte map of the D_800EC060_roomGrid grid: 0xFF where all four cells lack bit 0, else 0; called by Room_Enter.
u8 *Room_BuildHalfMap_80043918(void) {
    u8 *out;
    s32 x;
    s32 y;

    out = Mem_BumpAlloc_8008C298((D_800EC060_roomGrid.w >> 1) * (D_800EC060_roomGrid.h >> 1));
    for (y = 0; y < D_800EC060_roomGrid.h >> 1; y++) {
        for (x = 0; x < D_800EC060_roomGrid.w >> 1; x++) {
            if (!(D_800EC060_roomGrid.map[x * 2 + y * (D_800EC060_roomGrid.w << 1)] & 1) &&
                !(D_800EC060_roomGrid.map[x * 2 + y * (D_800EC060_roomGrid.w << 1) + 1] & 1) &&
                !(D_800EC060_roomGrid.map[x * 2 + (y * 2 + 1) * D_800EC060_roomGrid.w] & 1) &&
                !(D_800EC060_roomGrid.map[x * 2 + (y * 2 + 1) * D_800EC060_roomGrid.w + 1] & 1)) {
                out[y * D_800EC060_roomGrid.w / 2 + x] = 0xFF;
            } else {
                out[y * D_800EC060_roomGrid.w / 2 + x] = 0;
            }
        }
    }
    return out;
}
