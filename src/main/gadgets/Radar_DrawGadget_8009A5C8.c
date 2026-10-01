#include "ctx.h"

extern u16 D_800EC2FE_playerState;
extern void Gadget_SetShown_8007CD6C(s32);
extern void Radar_DrawGadgetModel_8009A654(s32, s32, s32, s32);

void Radar_DrawGadget_8009A5C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp = D_800EC2FE_playerState;

    if (temp < 0x3D) {
        if (temp >= 0x38) {
            Gadget_SetShown_8007CD6C(0);
            return;
        }
    }
    Gadget_SetShown_8007CD6C(1);
    Radar_DrawGadgetModel_8009A654(arg0, arg1, arg2, arg3);
}
