#include "ctx.h"

extern s32 D_80118C44_padSioState;
extern s32 (*D_80118C84_padIntFunc[])(s32);
extern void (*D_80118C00_padFuncNextPort)(s32);
extern void setRC2wait(s32);
extern s32 _padClrIntSio0(void);

// Psy-Q LIBPAD padmain.obj internal, a variant of main's LIBPAD_PADMAIN_794 (0.87 op match; 50 vs 60 instructions): port transfer step.
void LibPad_execIntState_80112894(s32 arg0) {
    s32 r;
    

    r = D_80118C84_padIntFunc[D_80118C44_padSioState++](arg0);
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
