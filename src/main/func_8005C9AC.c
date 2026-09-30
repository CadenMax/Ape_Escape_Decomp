#include "ctx.h"

// // Unreferenced (no call and no pointer in the EXE). Calls the empty debug stub func_8005E030(1, 0xFF00FF) and returns 0.
s32 func_8005C9AC(void) {
    func_8005E030(1, 0xFF00FF);
    return 0;
}
