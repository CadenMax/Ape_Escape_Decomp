#include "ctx.h"
#include "player.h"

typedef struct Unk800B4E84 {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x5F];
    s8 unk8F;
} Unk800B4E84;

extern Unk800B4E84 *D_800B4E84;
extern Player D_800EC2A0_player;

void func_8009B7A8(void) {
    Unk800B4E84 *p;
    s32 px;
    s32 ox;
    s32 pz;
    s32 oz;

    p = D_800B4E84;
    if ((u32)((p->unk28 - D_800EC2A0_player.posY) + 0x200) >= 0x601U) {
        p->unk8F = 0;
        return;
    }
    px = p->unk24;
    ox = D_800EC2A0_player.posX;
    pz = p->unk2C;
    oz = D_800EC2A0_player.posZ;
    if (!(px - ox >= 0 ? px - ox < 0x41 : ox - px < 0x41)) {
        p->unk8F = 0;
        return;
    }
    if (!(pz - oz >= 0 ? pz - oz < 0x41 : oz - pz < 0x41)) {
        p->unk8F = 0;
        return;
    }
    if (p->unk8F >= 3) {
        p->unk8F = p->unk8F - 1;
    }
    if (p->unk8F > 0) {
        return;
    }
    if ((D_800EC2A0_player.stateFlags & 0xF0) != 0x40) {
        return;
    }
    D_800EC2A0_player.moveX = 0;
    D_800EC2A0_player.moveZ = 0;
}
