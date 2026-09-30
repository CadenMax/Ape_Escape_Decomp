#include "ctx.h"

typedef struct Struct800BD260 {
    u8 unk0[0x38];
} Struct800BD260;

typedef struct Vec8f {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec8f;

typedef struct Unk8005815CSub2 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    Vec8f unk18;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} Unk8005815CSub2;

extern Struct800BD260 D_800BD260_hitShapes[];
extern s16 D_800BEE60_hitShapeUsed[];
extern void Collision_ClearShape_800722EC(Struct800BD260 *);

Unk8005815CSub2 *Collision_AllocShape_80072280(void) {
    s32 i;
    s16 val;
    s16 *q;
    Struct800BD260 *p;

    i = 0;
    val = 1;
    p = D_800BD260_hitShapes;
    q = D_800BEE60_hitShapeUsed;
    while (i < 0x80) {
        i++;
        if (*q < 0) {
            *q = val;
            Collision_ClearShape_800722EC(p);
            return (Unk8005815CSub2 *)p;
        }
        p++;
        q++;
    }
    return 0;
}
