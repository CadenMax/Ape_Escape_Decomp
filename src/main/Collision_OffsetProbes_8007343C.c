#include "ctx.h"

typedef struct {
    u8 pad0[0x14];
    u16 unk14;
    u8 pad16[0x20 - 0x16];
    u16 unk20;
    u8 pad22[0x24 - 0x22];
    u16 unk24;
    u8 pad26[0x30 - 0x26];
    u16 unk30;
    u8 pad32[0x44 - 0x32];
    u16 unk44;
    u8 pad46[0x50 - 0x46];
    u16 unk50;
    u8 pad52[0x54 - 0x52];
    u16 unk54;
    u8 pad56[0x60 - 0x56];
    u16 unk60;
} StructB2190;

extern StructB2190 *D_800B2190_collisionProbes;

// Offsets the x or z of grid probes 1-7 in D_800B2190_collisionProbes by ±0x200 so Collision_GatherNearby samples the quadrant's neighbouring cells.
s32 Collision_OffsetProbes_8007343C(s32 arg0, s32 arg1) {
    D_800B2190_collisionProbes->unk14 = (u16) (D_800B2190_collisionProbes->unk14 + arg1);
    D_800B2190_collisionProbes->unk24 = (u16) (D_800B2190_collisionProbes->unk24 + arg1);
    D_800B2190_collisionProbes->unk20 = (u16) (D_800B2190_collisionProbes->unk20 + arg0);
    D_800B2190_collisionProbes->unk30 = (u16) (D_800B2190_collisionProbes->unk30 + arg0);
    D_800B2190_collisionProbes->unk44 = (u16) (D_800B2190_collisionProbes->unk44 + arg1);
    D_800B2190_collisionProbes->unk54 = (u16) (D_800B2190_collisionProbes->unk54 + arg1);
    D_800B2190_collisionProbes->unk50 = (u16) (D_800B2190_collisionProbes->unk50 + arg0);
    D_800B2190_collisionProbes->unk60 = (u16) (D_800B2190_collisionProbes->unk60 + arg0);
    return 0;
}
