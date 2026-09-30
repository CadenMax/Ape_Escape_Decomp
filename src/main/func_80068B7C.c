#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

extern void func_80068A50(void);
extern void func_8006CC88(void);

// // Player_Update mode 13: stops motion, func_80068A50, func_8006CC88 while flyTimer < 0x10, then flyTimer++.
void func_80068B7C(void) {
    D_800EC2A0_player.moveZ = 0;
    D_800EC2A0_player.moveY = 0;
    D_800EC2A0_player.moveX = 0;
    func_80068A50();
    if (D_800EC2A0_player.flyTimer < 0x10) {
        func_8006CC88();
    }
    D_800EC2A0_player.flyTimer++;
}
