#include "ctx.h"

// Unreferenced (no call and no pointer in the EXE). Calls the empty stub EmptyStub_8005E030(1, 0xFF00FF) and returns 0.
s32 Unused_CallEmptyStub_8005C9AC(void) {
    EmptyStub_8005E030(1, 0xFF00FF);
    return 0;
}
