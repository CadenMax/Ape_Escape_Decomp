#include "ctx.h"

extern void Cd_PlayXA_80011F6C(void *);
extern void *D_80138D2C_xaTrack;

void NewGadget_PlayXA_80138464(void) {
    Cd_PlayXA_80011F6C(D_80138D2C_xaTrack);
}
