// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_PadSetMainMode_801121AC
#include "ctx.h"
#include "banana.h"
#include "mini3_libpad.h"

// Declared as returning s32 (the definition returns void): the shipped code in this file needs it.
s32 PadSetMainMode_801121AC(s32 socket, s32 offs, s32 lock);

extern s32 PadGetState_80111E40(s32);
extern void VSync(s32);

s32 Banana_PadSetMainModeWait_80101768(BananaPad *obj, s32 a, s32 b, s32 c) {
    s32 i;
    for (i = 0; i < 10; i++) {
        if (PadSetMainMode_801121AC(a, b, c)) {
            while (PadGetState_80111E40(a) != 6) {
                VSync(0);
            }

            return 1;
        }

        VSync(0);
    }

    return 0;
}
