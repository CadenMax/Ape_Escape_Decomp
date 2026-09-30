#include "ctx.h"

extern s32 D_80118C44;
extern s32 (*D_80118C84[])(s32);
extern void (*D_80118C00)(s32);
extern void func_80114864(s32);
extern s32 func_80112D68(void);

// Psy-Q LIBPAD padmain.obj internal, same code as main's LIBPAD_PADMAIN_794 (0.87 op match): port transfer step.
void LibPad_execIntState_80112894(s32 arg0) {
    s32 r;
    

    r = D_80118C84[D_80118C44++](arg0);
    if (r >= 0) {
        if (D_80118C44 != 0) {
            func_80114864(0x3C);
            if (func_80112D68() == 0) {
                D_80118C00(-3);
            }
        }
        if (D_80118C44 >= 5) {
            D_80118C44--;
        }
    } else {
        D_80118C00(r);
    }
}
