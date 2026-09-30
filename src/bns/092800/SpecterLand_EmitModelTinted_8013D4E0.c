#include "ctx.h"

typedef struct Model {
    u8 pad0[8];
    u16 unk8;
    u16 unkA;
    u32 unkC[1];
} Model;

typedef struct Actor {
    Model *unk0;
    s32 unk4;
    s32 unk8;
} Actor;

typedef struct Scratch {
    u32 unk0[240];
    s16 unk3C0;
    s16 unk3C2;
    s16 unk3C4;
    s16 unk3C6;
    u8 pad3C8[0x2C];
    u8 unk3F4;
} Scratch;

typedef struct Unk800EC060 {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
} Unk800EC060;

extern Unk800EC060 D_800EC060_roomGrid;
extern void Model_EmitPrims_800180D8(s32 *, s32, s32 *);

// Lights the model vertex colours with the GTE at full (tint 0) or half intensity plus the tint, then emits the prims.
void SpecterLand_EmitModelTinted_8013D4E0(s32 *ot, s32 *verts, Actor *actor, s32 tint) {
    Scratch *sp = (Scratch *)0x1F800000;
    s32 temp = actor->unk8;
    s32 i;
    u32 *src;
    u32 *dst;

    if (tint == 0) {
        dst = sp->unk0;
        src = actor->unk0->unkC;
        for (i = 0; i < actor->unk0->unk8; i++) {
            gte_ldirv(0x1000, 0, 0);
            gte_ldrgb(&src[i]);
            gte_cc();
            gte_strgb(&dst[i]);
        }
    } else {
        dst = sp->unk0;
        src = actor->unk0->unkC;
        for (i = 0; i < actor->unk0->unk8; i++) {
            gte_ldirv(0x800, 0, 0);
            gte_ldrgb(&src[i]);
            gte_cc();
            gte_strgb(&dst[i]);
            dst[i] += tint;
        }
    }
    sp->unk3C6 = 0;
    sp->unk3C4 = 0;
    sp->unk3F4 = 6;
    sp->unk3C0 = D_800EC060_roomGrid.unk24;
    sp->unk3C2 = D_800EC060_roomGrid.unk28;
    Model_EmitPrims_800180D8(ot, temp, verts);
}
