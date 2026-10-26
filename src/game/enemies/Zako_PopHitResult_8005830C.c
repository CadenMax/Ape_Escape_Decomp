#include "ctx.h"
#include "zako.h"
#include "collision.h"

// Zako.hit[i] (0xB4) as base + i * 4 + 0xB4: &z->hit[i] adds in another order; needed for the byte match
#define SLOT(o, i) (*(CollisionShape **)((u8 *)(o) + ((i) << 2) + offsetof(Zako, hit)))

u32 Zako_PopHitResult_8005830C(Zako *z, s32 slot) {
    u32 result;

    if (SLOT(z, slot) != 0) {
        result = SLOT(z, slot)->contact >> 0x1C;
    } else {
        result = 0;
    }

    SLOT(z, slot) = 0;
    return result;
}
