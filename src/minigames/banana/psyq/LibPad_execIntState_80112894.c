#include "ctx.h"
#include "mini3_libpad.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern s32 (*D_80118C84_padIntFunc[])(s32);

// Psy-Q LIBPAD padmain.obj internal, a variant of main's LIBPAD_PADMAIN_794 (0.87 op match; 50 vs 60 instructions): port transfer step.
void LibPad_execIntState_80112894(s32 port) {
    s32 r;
    

    r = D_80118C84_padIntFunc[D_80118C44_padSioState++](port);
    if (r >= 0) {
        if (D_80118C44_padSioState != 0) {
            setRC2wait(0x3C);

            if (_padClrIntSio0() == 0) {
                D_80118C00_padFuncNextPort(-3);
            }
        }

        if (D_80118C44_padSioState >= 5) {
            D_80118C44_padSioState--;
        }
    } else {
        D_80118C00_padFuncNextPort(r);
    }
}
