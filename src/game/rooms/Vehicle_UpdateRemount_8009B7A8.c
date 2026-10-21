#include "ctx.h"
#include "player.h"
#include "vehicle.h"

extern Vehicle *D_800B4E84_vehicle;
extern Player D_800EC2A0_player;

void Vehicle_UpdateRemount_8009B7A8(void) {
    Vehicle *p;
    s32 px;
    s32 ox;
    s32 pz;
    s32 oz;

    p = D_800B4E84_vehicle;
    if ((u32)((p->posY - D_800EC2A0_player.posY) + 0x200) >= 0x601U) {
        p->remountDelay = 0;
        return;
    }

    px = p->posX;
    ox = D_800EC2A0_player.posX;
    pz = p->posZ;
    oz = D_800EC2A0_player.posZ;

    if (!(px - ox >= 0 ? px - ox < 0x41 : ox - px < 0x41)) {
        p->remountDelay = 0;
        return;
    }

    if (!(pz - oz >= 0 ? pz - oz < 0x41 : oz - pz < 0x41)) {
        p->remountDelay = 0;
        return;
    }

    if (p->remountDelay >= 3) {
        p->remountDelay = p->remountDelay - 1;
    }

    if (p->remountDelay > 0) {
        return;
    }

    if ((D_800EC2A0_player.stateFlags & 0xF0) != 0x40) {
        return;
    }

    D_800EC2A0_player.moveX = 0;
    D_800EC2A0_player.moveZ = 0;
}
