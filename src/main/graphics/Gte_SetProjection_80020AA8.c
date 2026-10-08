#include "ctx.h"

// GTE projection setup: screen distance H = 0x148, and the AVSZ3/AVSZ4 averaging
// scales 0x155/0x100 (both give OTZ = mean Z / 4; they do not depend on H).
void Gte_SetProjection_80020AA8(void) {
    gte_SetGeomScreen(0x148);
    gte_SetZScaleFactor4(0x100);
    gte_SetZScaleFactor3(0x155);
}
