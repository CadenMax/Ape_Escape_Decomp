#include "ctx.h"

extern u16 D_800EC2FE_playerState;
extern void Gadget_SetShown_8007CD6C(s32);
extern void Radar_DrawGadgetModel_8009A654(s32, s32, s32, s32);

void Radar_DrawGadget_8009A5C8(s32 mat, s32 poseMat, s32 dir, s32 angle) {
    s32 temp = D_800EC2FE_playerState;

    if (temp < 0x3D) {
        if (temp >= 0x38) {
            Gadget_SetShown_8007CD6C(0);
            return;
        }
    }

    Gadget_SetShown_8007CD6C(1);
    Radar_DrawGadgetModel_8009A654(mat, poseMat, dir, angle);
}
