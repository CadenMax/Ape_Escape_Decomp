#include "ctx.h"

typedef struct Struct800BD260 {
    u8 unk0[0x38];
} Struct800BD260;

extern Struct800BD260 D_800BD260_hitShapes[];
extern s16 D_800BEE60_hitShapeUsed[];
extern void Collision_ClearShape_800722EC(Struct800BD260 *);

s32 Collision_FreeShape_80072334(Struct800BD260 *shape) {
    s32 i;
    s16 val;
    s16 *q;
    Struct800BD260 *p;

    i = 0;
    val = -1;
    q = D_800BEE60_hitShapeUsed;
    p = D_800BD260_hitShapes;

    while (i < 0x80) {
        i++;

        if (p == shape) {
            *q = val;
            Collision_ClearShape_800722EC(p);
            return 0;
        }

        q++;
        p++;
    }

    return -1;
}
