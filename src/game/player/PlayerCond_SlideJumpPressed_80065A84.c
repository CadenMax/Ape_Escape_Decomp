#include "ctx.h"
#include "player.h"

typedef struct UnkAF040 {
    char pad0[0xC];
    s16 slideJumpSlope;                 // 0x0C a slide can be jumped out of while |slopeX| and |slopeZ| are within it
    s16 settleSlope;                    // 0x0E see Player_Update's Lim view
} UnkAF040;

extern Player D_800EC2A0_player;
extern UnkAF040 D_800AF040_surfaceGrip[];
extern s32 PlayerCond_JumpPressed_80064B68(void);
extern int abs(int);

// Player condition 49: jump pressed and either (water area and contact kind 0xA) or, on a surface (surface >= 0), |slopeX|, |slopeZ| within D_800AF040_surfaceGrip[surface].slideJumpSlope. Slide states 0x2F / 0x42 (Player_StartSlide) -> 8 with action 1 (jump).
s32 PlayerCond_SlideJumpPressed_80065A84(void) {
    s32 lim;

    if (PlayerCond_JumpPressed_80064B68() != 0) {
        if (((D_800EC2A0_player.area >> 12) == 1) && ((D_800EC2A0_player.contact >> 28) == 0xA)) {
            return 1;
        }

        if (D_800EC2A0_player.surface >= 0) {
            lim = D_800AF040_surfaceGrip[D_800EC2A0_player.surface].slideJumpSlope;
            return (abs(D_800EC2A0_player.slopeZ) <= lim) && (abs(D_800EC2A0_player.slopeX) <= lim);
        }
    }

    return 0;
}
