#include "ctx.h"

extern u8 D_800E5528_padMotor0;
extern u8 D_800E5529_padMotor1;

void Pad_StopVibrate_8001422C(s32 arg0) {
    switch (arg0) {
    case 0:
        D_800E5528_padMotor0 = 0;
        break;
    case 1:
        D_800E5529_padMotor1 = 0;
        break;
    }
}
