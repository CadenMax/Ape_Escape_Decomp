#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

extern void Sound_PlaySE_800878D0(s32);
extern void Player_SetState_80064268(s32 arg0);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Player_PlaySE_800689CC(s32 arg0);
extern void Player_GroundImpact_8006BFE4(void);
extern void Player_Damage_8005E720(s32);

// Player action 12, landing (airborne 9 -> idle 0 on PlayerCond_OnGround).
// After a long fall (air-frame counter +0xFC >= 6) Spike loses a cookie
// (Player_Damage(1)), a strong rumble plays, he enters a hurt state (0x4B, or
// 0x18 from state 0x45) and sound 0x43 plays. Otherwise a hard landing (+0x34 >=
// 0x21) gives a light rumble and sound 0x13, a soft one sound 0x12.
void PlayerAct_Land_800667D0(void) {
    if (D_800EC2A0_player.state == 0x45) {
        Player_GroundImpact_8006BFE4();
        if ((s16)D_800EC2A0_player.fallFrames >= 6) {
            Player_Damage_8005E720(1);
            Pad_Vibrate_8001418C(1, 0xF0, 8);
            Player_SetState_80064268(0x18);
            Player_PlaySE_800689CC(9);
            Sound_PlaySE_800878D0(0x43);
        } else {
            Pad_Vibrate_8001418C(0, 1, 2);
            Sound_PlaySE_800878D0(0x42);
        }
    } else if ((s16)D_800EC2A0_player.fallFrames >= 6) {
        Player_Damage_8005E720(1);
        Pad_Vibrate_8001418C(1, 0xF0, 8);
        D_800EC2A0_player.squashTimer = 0x3C;
        Player_GroundImpact_8006BFE4();
        Player_SetState_80064268(0x4B);
        Player_PlaySE_800689CC(9);
        Sound_PlaySE_800878D0(0x43);
    } else if (D_800EC2A0_player.moveY >= 0x21) {
        Pad_Vibrate_8001418C(0, 1, 1);
        Sound_PlaySE_800878D0(0x13);
    } else {
        Sound_PlaySE_800878D0(0x12);
    }
    D_800EC2A0_player.flags |= 0x04000000;
}
