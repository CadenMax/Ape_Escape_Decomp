#include "ctx.h"
#include "player.h"
#include "gadget.h"

extern Player D_800EC2A0_player;
extern KakeruParams D_800EC0D0_kakeruParams;
extern Gadgets D_800F51E0_gadgets;

extern void Camera_ExitLook_80048450(void);

// Player action 1 (D_800B048C_playerActions[1]). Starts a jump:
// vertical velocity (player +0x124) = (gravt + jump1) << 7,
// velX/velZ (+0x120 / +0x128) and prevVelX/prevVelZ = prevVelX/prevVelZ scaled by jusp1 percent. Also ends a Dash Hoop dash (halving prevVel while dashing) and calls Camera_ExitLook.
void PlayerAct_Jump_80065C80(void) {
    s32 x, z, m;

    if (D_800EC2A0_player.heldGadget == 4) {
        if (D_800F51E0_gadgets.u.dashHoop.dashing == 1) {
            D_800EC2A0_player.prevVelX >>= 1;
            D_800EC2A0_player.prevVelZ >>= 1;
        }

        D_800F51E0_gadgets.u.dashHoop.dashing = 0;
        D_800F51E0_gadgets.u.dashHoop.charge = 0;
    }

    Camera_ExitLook_80048450();
    x = D_800EC2A0_player.prevVelX * D_800EC0D0_kakeruParams.jusp1 / 100;
    m = D_800EC0D0_kakeruParams.jump1;
    z = D_800EC2A0_player.prevVelZ * D_800EC0D0_kakeruParams.jusp1 / 100;
    D_800EC2A0_player.velY = (D_800EC0D0_kakeruParams.gravt + m) << 7;
    D_800EC2A0_player.prevVelX = x;
    D_800EC2A0_player.velX = x;
    D_800EC2A0_player.prevVelZ = z;
    D_800EC2A0_player.velZ = z;
}
