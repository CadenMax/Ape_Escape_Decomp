/* Name PROVISIONAL -- see Spike_IsWithinBoxXYZ_80056ECC.c for the naming
 * evidence; this function reads the same third-party-labelled globals.
 *
 * What the body demonstrably does: the same per-axis box test as
 * Spike_IsWithinBoxXYZ_80056ECC, minus the Y axis -- it compares only
 * D_800EC2C4_playerPosX (X) and D_800EC2CC_playerPosZ (Z) against the object's +0x24 and +0x2C.
 * Height is ignored, so the accepted region is a square column of side
 * 2*arg1 extending infinitely up and down: a ground-plane proximity test.
 */
#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C4_playerPosX;
extern s32 D_800EC2CC_playerPosZ;

s32 Spike_IsWithinBoxXZ_80056F8C(Zako *arg0, s32 arg1) {
    s32 d;
    s32 ret;

    ret = 0;
    d = D_800EC2C4_playerPosX - arg0->posX;
    if (d < 0) {
        goto neg1;
    }
    if (d < arg1) {
        goto check2;
    }
    return ret;
neg1:
    if ((arg0->posX - D_800EC2C4_playerPosX) < arg1) {
        goto check2;
    }
    goto out;
check2:
    d = D_800EC2CC_playerPosZ - arg0->posZ;
    if (d < 0) {
        goto neg2;
    }
    if (d < arg1) {
        goto set;
    }
    goto out;
neg2:
    if ((arg0->posZ - D_800EC2CC_playerPosZ) < arg1) {
        goto set;
    }
    goto out;
set:
    ret = 1;
out:
    return ret;
}
