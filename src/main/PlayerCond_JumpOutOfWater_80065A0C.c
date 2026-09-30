#include "ctx.h"
#include "player.h"

typedef struct Scratch {
    char unk00[0x54];
    s32 unk54;
    s32 unk58;
} Scratch;

extern Player D_800EC2A0_player;
extern void Player_SplashOut_8006B9B0(void);

#define SCRATCH ((Scratch *)0x1F800000)

s32 PlayerCond_JumpOutOfWater_80065A0C(void) {
    if (((SCRATCH->unk58 & SCRATCH->unk54) & 0xA) != 0) {
        if ((SCRATCH->unk54 & 0x200) == 0) {
            if ((D_800EC2A0_player.posY - D_800EC2A0_player.unk13C) < 0xC8) {
                Player_SplashOut_8006B9B0();
                return 1;
            }
        }
        return 0;
    }
    return 0;
}
