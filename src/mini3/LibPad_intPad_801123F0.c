#include "ctx.h"
typedef struct { u8 pad[0xE]; u16 unkE; } Reg;
extern s32 D_80118C50;
extern s32 D_80118C54;
extern s32 D_80118C68_padVsyncFlag;
extern s32 D_80118C38;
extern s32 D_80118C34_padPorts;
extern s32 D_80118C40;
extern s32 D_80118C44;
extern s32 D_80118C48;
extern Reg *D_80118C64_sioRegs;
extern s32 D_8011CAF0[];
extern void (*D_80118C00)(s32);
extern s32 LibPad_padInitSioMode_80112680(s32);
extern void LibPad_execIntState_80112894(s32);
// Psy-Q LIBPAD padmain.obj internal, same code as main's LIBPAD_PADMAIN_1AC (0.94 op match): the libpad VSync-time port service.
s32 LibPad_intPad_801123F0(void) {
    s32 *q;
    s32 v;
    D_80118C68_padVsyncFlag = 1;
    if (D_80118C50) {
        q = &D_8011CAF0[0];
        v = *q; if (v < 0x96) { *q = v + 1; }
    }
    if (D_80118C54 == 0) {
        q = &D_8011CAF0[1];
        v = *q; if (v < 0x96) { *q = v + 1; }
    }
    if (D_80118C38) {
        if (D_80118C50 <= D_80118C54) {
            D_80118C44 = 0;
            D_80118C40 = D_80118C50;
            if (LibPad_padInitSioMode_80112680(D_80118C34_padPorts + D_80118C50 * 0xF0) == 0) {
                D_80118C00(0xFFFF);
            }
            D_80118C48 = 0;
            while (D_80118C40 <= D_80118C54) {
                LibPad_execIntState_80112894(D_80118C34_padPorts + D_80118C40 * 0xF0);
            }
            D_80118C64_sioRegs->unkE = 0x88;
        }
    }
    return 0;
}
