#include "ctx.h"

extern u8 D_800DFD30_stageStatus[];
extern u8 D_800DFD48_specterLandStatus;

// Clear status of `level` (D_800DFD30_stageStatus, CLEAR_STATUS_* in game.h): 2 shows "All Clear" in the
// level select; the six Specter Land levels (0x18..0x1D) share one byte.
u8 Save_StageStatus_80096660(s32 level) {
    if ((u32)(level - 0x18) < 6) {
        return D_800DFD48_specterLandStatus;
    }

    return D_800DFD30_stageStatus[level];
}
