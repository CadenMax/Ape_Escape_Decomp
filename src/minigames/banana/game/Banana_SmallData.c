// Small data the game's code reaches through lui/%lo instead of $gp: every file that uses these objects sees them
// without a size, so the original defined them in a file that does not use them. This file holds only their
// definitions (a data-only unit, docs/build.md).

#include "ctx.h"
#include "banana.h"

// Data other files use too (declared in their headers or their own files), defined in the file that owns it.
s32 D_80118CA8_padPortIds[2] = { 0, 16 };
u8 D_80118CB0_padActAlign[8] = { 0, 1, 255, 255, 255, 255, 0, 0 };
u8 D_80118CD0_armMoved[4] = { 0 };
u8 D_80118CD4_armStill[4] = { 0 };
s8 D_80118CD8_armShakeTimer[4] = { 3, 3, 0, 0 };
