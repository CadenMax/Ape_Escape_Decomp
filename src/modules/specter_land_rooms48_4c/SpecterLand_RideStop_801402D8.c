#include "ctx.h"

typedef struct EntityA {
    char pad0[0x18];
    u16 flags;                          // 0x18 RoomObj.flags (low nibble mode)
    char pad1A[0x36 - 0x1A];
    s16 rideMode;                       // 0x36 RoomObj.unk36, kind 13: ride mode; 3 = stopped
} EntityA;

s32 SpecterLand_RideStop_801402D8(EntityA *e, s32 unused) {
    e->rideMode = 3;
    e->flags = (e->flags & 0xFFF0) | 1;
    return 0;
}
