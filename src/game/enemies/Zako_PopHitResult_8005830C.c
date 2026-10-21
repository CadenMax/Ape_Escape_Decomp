#include "ctx.h"

typedef struct UnkSub58 {
    char pad0[0x2C];
    u32 contact;                        // contact word (CollisionShape.contact); >> 28 is the hit result
} UnkSub58;

#define SLOT(o, i) (*(UnkSub58 **)((u8 *)(o) + ((i) << 2) + 0xB4))

u32 Zako_PopHitResult_8005830C(void *z, s32 slot) {
    u32 result;

    if (SLOT(z, slot) != 0) {
        result = SLOT(z, slot)->contact >> 0x1C;
    } else {
        result = 0;
    }

    SLOT(z, slot) = 0;
    return result;
}
