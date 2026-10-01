#include "ctx.h"

typedef struct EntityA {
    char pad0[0x18];
    u16 unk18;
    char pad1A[0x36 - 0x1A];
    s16 unk36;
} EntityA;

s32 SpecterLand_RideStop_801402D8(EntityA *e, s32 idx) {
    e->unk36 = 3;
    e->unk18 = (e->unk18 & 0xFFF0) | 1;
    return 0;
}
