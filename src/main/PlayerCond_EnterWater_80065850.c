#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad[0x10];
    s32 unk10;
    u8 pad14[4];
    s16 unk18, unk1A;
} OtherState;

extern Player D_800EC2A0_player;
extern OtherState D_800F5290_swim;
extern u8 D_800E69D6_camSlingshotAim;
extern void Gadget_StopSounds_8007A1E0(s32);
extern void Player_SplashIn_8006B8A8(void);
extern void Camera_EndSlingshotAim_8004B530(void);
extern void Radar_ResetGadget_80099E00(void);

s32 PlayerCond_EnterWater_80065850(void) {
    if ((D_800EC2A0_player.stateFlags & 0xF0) == 0xC0 ||
        (D_800EC2A0_player.stateFlags & 0xF0) == 0xE0)
        return 0;

    if ((D_800EC2A0_player.area >> 12) == 1 && !(D_800EC2A0_player.area & 15)) {
        Gadget_StopSounds_8007A1E0(D_800EC2A0_player.heldGadget);
        D_800F5290_swim.unk10 = 0;
        D_800EC2A0_player.swimPitch = 0;
        D_800EC2A0_player.swimDir = D_800EC2A0_player.dir;
        Player_SplashIn_8006B8A8();
        D_800F5290_swim.unk18 = -1;
        D_800F5290_swim.unk1A = -1;
        if (D_800E69D6_camSlingshotAim == 1)
            Camera_EndSlingshotAim_8004B530();
        if (D_800EC2A0_player.heldGadget == 2)
            Radar_ResetGadget_80099E00();
        return 1;
    }
    return 0;
}
