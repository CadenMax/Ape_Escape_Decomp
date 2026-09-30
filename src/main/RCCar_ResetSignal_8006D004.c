#include "ctx.h"

typedef struct {
    char unk0[8];
    u8 unk8;
    u8 unk9;
} Struct_800BAE50;

extern Struct_800BAE50 D_800BAE50_rcSignalEmitter;

// // Resets the RC car signal state D_800BAE50_rcSignalEmitter (unk8 = 0, phase unk9 = 0x10). Gadget_Switch when switching to gadget 7.
void RCCar_ResetSignal_8006D004(void) {
    D_800BAE50_rcSignalEmitter.unk8 = 0;
    D_800BAE50_rcSignalEmitter.unk9 = 0x10;
}
