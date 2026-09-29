#include "ctx.h"

typedef struct {
    u8 pad0[0x18];
    s32 flyT;
    u8 pad1C[0x34 - 0x1C];
    s32 tobup;
    u8 pad38[0x40 - 0x38];
    s32 tobdm;
    s32 toblt;
} Struct800EC0D0;

typedef struct {
    u8 pad0[0x100];
    u16 unk100;
    u8 pad102[0x124 - 0x102];
    s32 unk124;
} Struct800EC2A0;

typedef struct {
    u8 pad0[0x1B4];
    u16 unk1B4;
    u8 pad1B6[0x1BC - 0x1B6];
    s16 unk1BC;
} Struct800E53E0;

extern Struct800EC0D0 D_800EC0D0_kakeruParams;
extern Struct800EC2A0 D_800EC2A0_player;
extern Struct800E53E0 D_800E53E0;

extern void Pad_Vibrate_8001418C(s32, s32, s32);

// One frame of flying ("tobu"): for the first flyT frames the vertical velocity
// (player +0x124) rises by tobup, then falls by tobdm, capped at toblt (tighter
// cap while the stick is pushed). Probably the Propeller gadget; unverified.
void Player_FlyStep_80065F34(void) {
    s32 temp;

    if ((s16) D_800EC2A0_player.unk100++ < D_800EC0D0_kakeruParams.flyT) {
        D_800EC2A0_player.unk124 += D_800EC0D0_kakeruParams.tobup << 7;
        Pad_Vibrate_8001418C(1, 0x8C, 5);
    } else {
        temp = 0;
        D_800EC2A0_player.unk124 += D_800EC0D0_kakeruParams.tobdm << 7;
        if ((u16) (D_800E53E0.unk1B4 + 7) >= 0xF || D_800E53E0.unk1BC >= 0x321) {
            temp = D_800EC0D0_kakeruParams.toblt << 5;
        }
        if (temp < D_800EC2A0_player.unk124) {
            D_800EC2A0_player.unk124 = temp;
        }
        Pad_Vibrate_8001418C(1, 0x50, 5);
    }
}
