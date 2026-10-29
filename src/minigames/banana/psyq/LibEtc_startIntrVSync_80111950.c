#include "ctx.h"
#include "mini3_libgpu.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern void (*D_80118B88_vsyncCallbacks[8])(void);
extern s32 D_80118BA8_vsyncCount;
extern volatile u32 *D_80118BAC_rcnt1Mode;

extern void InterruptCallback(s32, void (*)(void));

void LibEtc_trapIntrVSync_801119A8(void);
void LibEtc_setIntrVSync_80111A14(s32, void (*)(void));

// Psy-Q LIBETC startIntrVSync (op-for-op twin of mini1/mini2's): VSync callback table setup; same file holds its handler 801119A8 and the slot setter 80111A14.
void *LibEtc_startIntrVSync_80111950(void) {
    *D_80118BAC_rcnt1Mode = 0x107;
    D_80118BA8_vsyncCount = 0;
    LibEtc_memclr_80111A40((s32 *)D_80118B88_vsyncCallbacks, 8);
    InterruptCallback(0, LibEtc_trapIntrVSync_801119A8);
    return LibEtc_setIntrVSync_80111A14;
}

void LibEtc_trapIntrVSync_801119A8(void) {
    s32 i;
    D_80118BA8_vsyncCount++;

    for (i = 0; i < 8; i++) {
        if (D_80118B88_vsyncCallbacks[i]) {
            D_80118B88_vsyncCallbacks[i]();
        }
    }
}

void LibEtc_setIntrVSync_80111A14(s32 idx, void (*f)(void)) {
    if (f != D_80118B88_vsyncCallbacks[idx]) {
        D_80118B88_vsyncCallbacks[idx] = f;
    }
}
