// Naming: the Archipelago randomiser labels the USA addresses 0x800EC204/08/0C as
// Spike_X/Y/Z_PosAddress; ported to PAL (+0xC0 for that object, measured -- see
// `ape.py usa-symbols`) those are exactly the D_800EC2C4_playerPosX/C8/CC this function
// reads, which are Player.posX/Y/Z of D_800EC2A0_player (watched in PCSX-Redux, docs/player.md).
//
// What the body demonstrably does, independent of the name: given an object
// whose X/Y/Z sit at +0x24/+0x28/+0x2C and a tolerance `range`, it returns 1
// only when the global position differs from the object's by less than `range`
// on ALL THREE axes, else 0. That is a per-axis box test, not a radius: the
// accepted region is a cube of side 2*range, so a corner is further away than
// an edge. The comparisons are written as explicit two-branch absolute values
// rather than an abs().
#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C4_playerPosX;
extern s32 D_800EC2C8_playerPosY;
extern s32 D_800EC2CC_playerPosZ;

s32 Player_IsWithinBoxXYZ_80056ECC(Zako *z, s32 range) {
    s32 ret;

    ret = 0;

    if (((D_800EC2C4_playerPosX - z->posX) < 0 ? (z->posX - D_800EC2C4_playerPosX)
                                               : (D_800EC2C4_playerPosX - z->posX)) < range &&
        ((D_800EC2C8_playerPosY - z->posY) < 0 ? (z->posY - D_800EC2C8_playerPosY)
                                               : (D_800EC2C8_playerPosY - z->posY)) < range &&
        ((D_800EC2CC_playerPosZ - z->posZ) < 0 ? (z->posZ - D_800EC2CC_playerPosZ)
                                               : (D_800EC2CC_playerPosZ - z->posZ)) < range) {
        ret = 1;
    }

    return ret;
}
