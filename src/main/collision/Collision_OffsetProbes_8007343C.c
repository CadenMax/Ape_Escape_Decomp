#include "ctx.h"

typedef struct {
    u8 pad0[0x14];
    u16 probe1Z;                        // probe 1 z
    u8 pad16[0x20 - 0x16];
    u16 probe2X;                        // probe 2 x
    u8 pad22[0x24 - 0x22];
    u16 probe2Z;                        // probe 2 z
    u8 pad26[0x30 - 0x26];
    u16 probe3X;                        // probe 3 x
    u8 pad32[0x44 - 0x32];
    u16 probe4Z;                        // probe 4 z
    u8 pad46[0x50 - 0x46];
    u16 probe5X;                        // probe 5 x
    u8 pad52[0x54 - 0x52];
    u16 probe5Z;                        // probe 5 z
    u8 pad56[0x60 - 0x56];
    u16 probe6X;                        // probe 6 x
} StructB2190;

extern StructB2190 *D_800B2190_collisionProbes;

// Offsets grid probes 1-6 in D_800B2190_collisionProbes (0x10 bytes each) by ±0x200: z of 1 and 4, x of 3 and 6, both of 2 and 5; probes 0 and 7 stay put. Collision_GatherNearby then samples the quadrant's neighbouring cells.
s32 Collision_OffsetProbes_8007343C(s32 dx, s32 dz) {
    D_800B2190_collisionProbes->probe1Z = (u16) (D_800B2190_collisionProbes->probe1Z + dz);
    D_800B2190_collisionProbes->probe2Z = (u16) (D_800B2190_collisionProbes->probe2Z + dz);
    D_800B2190_collisionProbes->probe2X = (u16) (D_800B2190_collisionProbes->probe2X + dx);
    D_800B2190_collisionProbes->probe3X = (u16) (D_800B2190_collisionProbes->probe3X + dx);
    D_800B2190_collisionProbes->probe4Z = (u16) (D_800B2190_collisionProbes->probe4Z + dz);
    D_800B2190_collisionProbes->probe5Z = (u16) (D_800B2190_collisionProbes->probe5Z + dz);
    D_800B2190_collisionProbes->probe5X = (u16) (D_800B2190_collisionProbes->probe5X + dx);
    D_800B2190_collisionProbes->probe6X = (u16) (D_800B2190_collisionProbes->probe6X + dx);
    return 0;
}
