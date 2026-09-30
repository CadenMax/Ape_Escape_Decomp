#include "ctx.h"

extern s8 D_800E78A2_zakoGenTrigger;

// // Sets zakoCtl+0x12 (D_800E78A2_zakoGenTrigger); Zako_Generator3_80057CD0 starts a wave when it is 1 and clears it
void Zako_TriggerGenerator_80052D0C(s8 arg0) {
    D_800E78A2_zakoGenTrigger = arg0;
}
