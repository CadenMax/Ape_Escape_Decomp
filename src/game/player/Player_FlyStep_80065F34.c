#include "ctx.h"
#include "player.h"
#include "pad.h"

extern KakeruParams D_800EC0D0_kakeruParams;
extern Player D_800EC2A0_player;
extern Pad D_800E53E0_pad;

extern void Pad_Vibrate_8001418C(s32, s32, s32);

// One frame of flying ("tobu"): while flyWarpTimer (counted up here) is below flyT the vertical
// velocity (player +0x124) gets tobup << 7 (upward) and a strong rumble; after that it gets tobdm << 7
// and is capped at toblt << 5 while the right stick spins or shakes (rightSpin outside -7..7 or
// rightTravel >= 0x321), else at 0, with a lighter rumble.
void Player_FlyStep_80065F34(void) {
    s32 temp;

    if ((s16) D_800EC2A0_player.flyWarpTimer++ < D_800EC0D0_kakeruParams.flyT) {
        D_800EC2A0_player.velY += D_800EC0D0_kakeruParams.tobup << 7;
        Pad_Vibrate_8001418C(1, 0x8C, 5);
    } else {
        temp = 0;
        D_800EC2A0_player.velY += D_800EC0D0_kakeruParams.tobdm << 7;

        if ((u16) (D_800E53E0_pad.rightSpin + 7) >= 0xF || D_800E53E0_pad.rightTravel >= 0x321) {
            temp = D_800EC0D0_kakeruParams.toblt << 5;
        }

        if (temp < D_800EC2A0_player.velY) {
            D_800EC2A0_player.velY = temp;
        }

        Pad_Vibrate_8001418C(1, 0x50, 5);
    }
}
