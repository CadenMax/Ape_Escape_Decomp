#include "ctx.h"
#include "game.h"
#include "pad.h"

extern Game D_800EC410_game;
extern Pad D_800E53E0_pad;
extern s32 func_8002B54C(s32);

// Controller vibration: (motor, power, frames). The title's debug OPTION MENU
// "Vibration TEST" calls it with motor 1 and the power it prints as "VibPow";
// motor 0 is the small on/off motor.
void Pad_Vibrate_8001418C(s32 arg0, s32 arg1, s32 arg2) {
    if (D_800EC410_game.vibration != 0) {
        if (func_8002B54C(0) == 6) {
            switch (arg0) {
            case 0:
                D_800E53E0_pad.motor[0] = arg1;
                D_800E53E0_pad.motorTime[0] = arg2;
                break;
            case 1:
                D_800E53E0_pad.motor[1] = arg1;
                D_800E53E0_pad.motorTime[1] = arg2;
                break;
            }
        }
    }
}
