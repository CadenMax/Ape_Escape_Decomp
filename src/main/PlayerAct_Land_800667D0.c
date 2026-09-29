#include "ctx.h"

typedef struct {
    char pad0[0x34];
    s32 unk34;
    char pad38[0x5E - 0x38];
    u16 unk5E;
    char pad60[0xE0 - 0x60];
    s32 unkE0;
    char padE4[0xFC - 0xE4];
    s16 unkFC;
    s16 unkFE;
} Struct800EC2A0;

extern Struct800EC2A0 D_800EC2A0_player;

extern void Sound_PlaySE_800878D0(s32);
extern void Player_SetState_80064268(s32 arg0);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void func_800689CC(s32 arg0);
extern void func_8006BFE4(void);
extern void Player_Damage_8005E720(s32);

// Player action 12, landing (airborne 9 -> idle 0 on PlayerCond_OnGround).
// After a long fall (air-frame counter +0xFC >= 6) Spike loses a cookie
// (Player_Damage(1)), a strong rumble plays, he enters a hurt state (0x4B, or
// 0x18 from state 0x45) and sound 0x43 plays. Otherwise a hard landing (+0x34 >=
// 0x21) gives a light rumble and sound 0x13, a soft one sound 0x12.
void PlayerAct_Land_800667D0(void) {
    if (D_800EC2A0_player.unk5E == 0x45) {
        func_8006BFE4();
        if (D_800EC2A0_player.unkFC >= 6) {
            Player_Damage_8005E720(1);
            Pad_Vibrate_8001418C(1, 0xF0, 8);
            Player_SetState_80064268(0x18);
            func_800689CC(9);
            Sound_PlaySE_800878D0(0x43);
        } else {
            Pad_Vibrate_8001418C(0, 1, 2);
            Sound_PlaySE_800878D0(0x42);
        }
    } else if (D_800EC2A0_player.unkFC >= 6) {
        Player_Damage_8005E720(1);
        Pad_Vibrate_8001418C(1, 0xF0, 8);
        D_800EC2A0_player.unkFE = 0x3C;
        func_8006BFE4();
        Player_SetState_80064268(0x4B);
        func_800689CC(9);
        Sound_PlaySE_800878D0(0x43);
    } else if (D_800EC2A0_player.unk34 >= 0x21) {
        Pad_Vibrate_8001418C(0, 1, 1);
        Sound_PlaySE_800878D0(0x13);
    } else {
        Sound_PlaySE_800878D0(0x12);
    }
    D_800EC2A0_player.unkE0 |= 0x04000000;
}
