/* Name PROVISIONAL -- the "Spike" half is third-party. The Archipelago
 * randomiser labels the USA addresses 0x800EC204/08/0C as Spike_X/Y/Z_PosAddress;
 * ported to PAL (+0xC0 for that object, measured -- see `ape.py usa-symbols`)
 * those are exactly the D_800EC2C4_playerPosX/C8/CC this function reads. Kept until
 * hand-confirmed.
 *
 * What the body demonstrably does, independent of the name: given an object
 * whose X/Y/Z sit at +0x24/+0x28/+0x2C and a tolerance `arg1`, it returns 1
 * only when the global position differs from the object's by less than `arg1`
 * on ALL THREE axes, else 0. That is a per-axis box test, not a radius: the
 * accepted region is a cube of side 2*arg1, so a corner is further away than
 * an edge. The comparisons are written as explicit two-branch absolute values
 * rather than an abs(), which is what forces the goto chain.
 */
#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C4_playerPosX;
extern s32 D_800EC2C8_playerPosY;
extern s32 D_800EC2CC_playerPosZ;

s32 Spike_IsWithinBoxXYZ_80056ECC(Zako *arg0, s32 arg1) {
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
    goto done;
check2:
    d = D_800EC2C8_playerPosY - arg0->posY;
    if (d < 0) {
        goto neg2;
    }
    if (d < arg1) {
        goto check3;
    }
    return ret;
neg2:
    if ((arg0->posY - D_800EC2C8_playerPosY) < arg1) {
        goto check3;
    }
    goto done;
check3:
    d = D_800EC2CC_playerPosZ - arg0->posZ;
    if (d < 0) {
        goto neg3;
    }
    if (d < arg1) {
        goto set;
    }
    goto done;
neg3:
    if ((arg0->posZ - D_800EC2CC_playerPosZ) < arg1) {
        goto set;
    }
    goto done;
set:
    ret = 1;
done:
    return ret;
}
