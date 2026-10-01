#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u16 unk2;
} Tmpl;

typedef struct {
    Tmpl *unk0;
    void *unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s8 unk18;
    u8 unk19;
    u16 unk1A;
} Struct800BB900;

extern Struct800BB900 D_800BB900_zigzags[8];
extern u8 D_800B1C58_stripTextures[][8];
extern void Effect_DrawStrip_8006F430(SVECTOR *, s32, void *, s32);

void Effect_UpdateZigzags_80070DF4(void) {
    SVECTOR pts[8];
    SVECTOR base;
    SVECTOR a;
    SVECTOR b;
    Struct800BB900 *p;
    SVECTOR *q;
    s32 i;
    s32 j;
    u16 seed;

    i = 7;
    p = D_800BB900_zigzags;
    for (; i >= 0; i--, p++) {
        if (p->unk18 == 0) continue;
        seed = p->unk1A;
        if (p->unk19 == 0) {
            base = *(SVECTOR *)p->unk4;
        } else {
            base.vx = ((VECTOR *)p->unk4)->vx;
            base.vy = ((VECTOR *)p->unk4)->vy;
            base.vz = ((VECTOR *)p->unk4)->vz;
        }
        a.vx = base.vx + p->unk8;
        a.vy = base.vy + p->unkA;
        a.vz = base.vz + p->unkC;
        b.vx = a.vx + p->unk10;
        b.vy = a.vy + p->unk12;
        b.vz = a.vz + p->unk14;
        q = pts;
        for (j = p->unk18; j >= 0; q++, j--) {
            q->vx = (a.vx * j + b.vx * (7 - j)) / 7;
            q->vy = (a.vy * j + b.vy * (7 - j)) / 7;
            q->vz = (a.vz * j + b.vz * (7 - j)) / 7;
            if (j > 0 && j < p->unk18) {
                seed = seed * 5 + 1;
                q->vx += ((((s16)seed >> 8) - 0x80) * p->unk0->unk2) >> 8;
                seed = seed * 5 + 1;
                q->vy += ((((s16)seed >> 8) - 0x80) * p->unk0->unk2) >> 8;
                seed = seed * 5 + 1;
                q->vz += ((((s16)seed >> 8) - 0x80) * p->unk0->unk2) >> 8;
            }
        }
        if (p->unk18 & 1) {
            Effect_DrawStrip_8006F430(pts, p->unk18 + 1, D_800B1C58_stripTextures[p->unk0->unk0], p->unk0->unk1);
        }
        p->unk18--;
    }
}
