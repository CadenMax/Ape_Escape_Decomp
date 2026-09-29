#include "ctx.h"

typedef struct {
    u8 unk0[0x8140];
    u8 unk8140;
} Struct800EC410;

typedef struct {
    u8 unk0[0x148];
    u8 unk148;
    u8 unk149;
    u8 unk14A;
    u8 unk14B;
} Struct800E53E0;

extern Struct800EC410 D_800EC410;
extern Struct800E53E0 D_800E53E0;
extern s32 func_8002B54C(s32);

// Controller vibration: (motor, power, frames). The title's debug OPTION MENU
// "Vibration TEST" calls it with motor 1 and the power it prints as "VibPow";
// motor 0 is the small on/off motor.
void Pad_Vibrate_8001418C(s32 arg0, s32 arg1, s32 arg2) {
    if (D_800EC410.unk8140 != 0) {
        if (func_8002B54C(0) == 6) {
            switch (arg0) {
            case 0:
                D_800E53E0.unk148 = arg1;
                D_800E53E0.unk14A = arg2;
                break;
            case 1:
                D_800E53E0.unk149 = arg1;
                D_800E53E0.unk14B = arg2;
                break;
            }
        }
    }
}
