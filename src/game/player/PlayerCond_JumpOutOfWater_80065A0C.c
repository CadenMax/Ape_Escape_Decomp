#include "ctx.h"
#include "player.h"

typedef struct Scratch {
    char unk00[0x54];
    s32 held;                           // 0x54 copy of Pad.held (0 or masked while input is blocked)
    s32 changed;                        // 0x58 copy of Pad.changed; held & changed = newly pressed
} Scratch;

extern Player D_800EC2A0_player;
extern void Player_SplashOut_8006B9B0(void);

#define SCRATCH ((Scratch *)0x1F800000)

s32 PlayerCond_JumpOutOfWater_80065A0C(void) {
    if (((SCRATCH->changed & SCRATCH->held) & 0xA) != 0) {
        if ((SCRATCH->held & 0x200) == 0) {
            if ((D_800EC2A0_player.posY - D_800EC2A0_player.waterY) < 0xC8) {
                Player_SplashOut_8006B9B0();
                return 1;
            }
        }

        return 0;
    }

    return 0;
}
