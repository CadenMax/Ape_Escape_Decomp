#include "ctx.h"

extern void func_80068A50(void);
extern void func_8006C98C(void);
extern s16 D_800EC3A0;

// // Player_Update mode 12 (Player_SetMode_8007B3D4(12) sets flyTimer 0x1E, posY -= 0x200, state 0x24): func_80068A50, and func_8006C98C while flyTimer < 0x1E.
void func_80068B3C(void) {
    func_80068A50();
    if (D_800EC3A0 < 0x1E) {
        func_8006C98C();
    }
}
