//  See Player_IsWithinBoxXYZ_80056ECC.c for the naming evidence; this function reads
// the same globals (Player.posX / posZ).
//
// What the body demonstrably does: the same per-axis box test as
// Player_IsWithinBoxXYZ_80056ECC, minus the Y axis -- it compares only
// D_800EC2C4_playerPosX (X) and D_800EC2CC_playerPosZ (Z) against the object's +0x24 and +0x2C.
// Height is ignored, so the accepted region is a square column of side
// 2*range extending infinitely up and down: a ground-plane proximity test.
//
#include "ctx.h"
#include "zako.h"
#include "player.h"

extern s32 D_800EC2C4_playerPosX;
extern s32 D_800EC2CC_playerPosZ;

s32 Player_IsWithinBoxXZ_80056F8C(Zako *z, s32 range) {
    s32 d;
    s32 ret;

    ret = 0;
    d = D_800EC2C4_playerPosX - z->posX;
    if (d >= 0 ? d < range : (z->posX - D_800EC2C4_playerPosX) < range) {
        d = D_800EC2CC_playerPosZ - z->posZ;
        if (d >= 0 ? d < range : (z->posZ - D_800EC2CC_playerPosZ) < range) {
            ret = 1;
        }
    }

    return ret;
}
