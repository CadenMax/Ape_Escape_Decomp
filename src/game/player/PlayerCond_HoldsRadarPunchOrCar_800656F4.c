#include "ctx.h"

extern s8 D_800EC392_heldGadget;

s32 PlayerCond_HoldsRadarPunchOrCar_800656F4(void) {
    switch (D_800EC392_heldGadget) {
    case 2:
    case 5:
    case 7:
        return 1;
    }

    return 0;
}
