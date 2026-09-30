#include "ctx.h"

/* GTE projection setup: screen distance H, then the Z scale factors AVSZ3/AVSZ4
 * divide by (H = 1024 gives 341/256 — this call leaves those at 1024's values
 * while setting H to 328). */
void Gte_SetProjection_80020AA8(void) {
    gte_SetGeomScreen(0x148);
    gte_SetZScaleFactor4(0x100);
    gte_SetZScaleFactor3(0x155);
}
