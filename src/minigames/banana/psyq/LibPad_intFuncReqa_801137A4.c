#include "ctx.h"
#include "mini3_libpad.h"

// Psy-Q LIBPAD padif.obj internal, a variant of main's LIBPAD_PADIF_0 (0.88 op match; 16 vs 18 instructions): port-interface helper.
void LibPad_intFuncReqa_801137A4(PadPort *p) {
    D_80118C80_sendAuto = D_80118C18_padFuncSendAuto(p);
    LibPad_padSioRW_8011295C(p, -2);
}
