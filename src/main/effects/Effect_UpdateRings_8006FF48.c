#include "ctx.h"

typedef struct Obj {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0x20 - 0xC];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s32 unk28;
    s32 unk2C;
} Obj;

typedef struct Eff {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s32 unk18;
    s32 unk1C;
    u8 pad20[0x40 - 0x20];
    s32 unk40;
    s16 unk44;
    s16 unk46;
    s16 unk48;
    u8 unk4A;
    u8 unk4B;
    u16 unk4C;
    u8 unk4E;
    u8 unk4F;
    Obj *unk50;
} Eff;

extern Eff D_800BAFC0_rings[16];
extern void Effect_DrawRing_8006FA70(Eff *);
extern Obj *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, s32);

// Updates the 16 D_800BAFC0_rings rings (delay, life, growing radii) and draws them with Effect_DrawRing_8006FA70; a ring can register a type-0x10 collision shape. Called by Effects_UpdatePools_8006AA58.
void Effect_UpdateRings_8006FF48(void) {
    s32 i;
    Eff *p;
    Obj *o;
    s16 d;
    s16 r;

    i = 15;
    p = D_800BAFC0_rings;
    for (; i >= 0; i--, p++) {
        if (p->unk4A == 0) continue;
        if (p->unk4E != 0) {
            p->unk4E--;
            continue;
        }
        p->unk4A--;
        Effect_DrawRing_8006FA70(p);
        p->unk1C -= p->unk40;
        p->unk8 += p->unk44;
        p->unk10 += p->unk46;
        p->unk12 += p->unk48;
        p->unk14 = p->unk14 * 7 / 8;
        p->unk44 = p->unk44 * 7 / 8;
        p->unk46 = p->unk46 * 15 / 16;
        p->unk48 = p->unk48 * 15 / 16;
        if (p->unk50 != 0 && ((u32)p->unk50->unk2C >> 28) == 6) {
            p->unk4B = 0;
            continue;
        }
        if (p->unk4B == 0) continue;
        o = Collision_AllocShape_80072280();
        p->unk50 = o;
        if (o == 0) continue;
        d = p->unk10 - p->unk12;
        r = d < 0 ? -d : d;
        if (r > 0x48) r -= 0x40;
        o->unk0 = p->unk0;
        p->unk50->unk4 = p->unk2;
        p->unk50->unk8 = p->unk4;
        p->unk50->unk20 = (p->unk10 + p->unk12) / 2;
        p->unk50->unk22 = r;
        p->unk50->unk24 = p->unk4C | 1;
        p->unk50->unk26 = 0x200;
        Collision_Set_80071EA4(0x10, p->unk50, 0);
    }
}
