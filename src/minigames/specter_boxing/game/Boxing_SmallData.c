// Small data the game's code reaches through lui/%lo instead of $gp: every file that uses these objects sees them
// without a size, so the original defined them in a file that does not use them. This file holds only their
// definitions (a data-only unit, docs/build.md).

#include "ctx.h"
#include "boxing.h"

// Data other files use too (declared in their headers or their own files), defined in the file that owns it.
extern s32 D_8012C514_downSpriteLists[];
s16 D_8012CD10_basePose4X[] = { 256 };
s16 D_8012D02C_modeActions[] = { 3, -1, -2, -2 };
extern u16 D_8012ED44_pauseMenuTraining[];
u16 D_8012ED50_pauseMenuVs[] = { 2, 0 };
u16 D_8012ED5C_trainingRetryMenu[] = { 2, 0 };
u8 D_8012EE20_vibPatterns[] = { 0, 0, 0, 1 };
u32 D_8012EEB8_frameColors[] = { 0xE0FF, 0xFFE000 };
extern u8 *D_8012F044_boxerNames[];
u8 D_80135C44_powerDigitWidths[] = { 12, 12, 17, 0 };
u8 D_80135C48_hitsDigitWidths[] = { 12, 12, 12, 0 };
u8 *D_8012F044_boxerNames[] = { &D_80135C48_hitsDigitWidths[164] };

