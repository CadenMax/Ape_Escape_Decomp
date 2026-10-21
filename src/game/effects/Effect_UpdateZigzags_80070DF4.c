#include "ctx.h"

typedef struct {
    u8 texture;                         // 0x00 index into D_800B1C58_stripTextures
    u8 width;                           // 0x01 strip width (Effect_DrawStrip_8006F430's k: k * 164 / otz pixels to each side)
    u16 jitter;                         // 0x02 amplitude of the random offset of the inner points
} Tmpl;

typedef struct {
    Tmpl *tmpl;                         // 0x00 entry of D_800B2134_zigzagTemplates
    void *pos;                          // 0x04 pointer to the anchor position (SVECTOR, or VECTOR when posIsVector)
    s16 offX;                           // 0x08 start point offset from pos
    s16 offY;                           // 0x0A
    s16 offZ;                           // 0x0C
    s16 unkE;
    s16 spanX;                          // 0x10 end point = start + span (spawn flag 0x100: span = -offset, so the strip ends at pos)
    s16 spanY;                          // 0x12
    s16 spanZ;                          // 0x14
    s16 unk16;
    s8 life;                            // 0x18 frames left (7 at spawn), 0 = free; points 0..life are built and the strip (life + 1 points) is drawn only on odd values
    u8 posIsVector;                     // 0x19 1 = pos points at an s32 VECTOR, 0 = SVECTOR
    u16 seed;                           // 0x1A random seed for the jitter (rand >> 4 & 0xFF0 at spawn)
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
        if (p->life == 0) continue;
        seed = p->seed;

        if (p->posIsVector == 0) {
            base = *(SVECTOR *)p->pos;
        } else {
            base.vx = ((VECTOR *)p->pos)->vx;
            base.vy = ((VECTOR *)p->pos)->vy;
            base.vz = ((VECTOR *)p->pos)->vz;
        }

        a.vx = base.vx + p->offX;
        a.vy = base.vy + p->offY;
        a.vz = base.vz + p->offZ;
        b.vx = a.vx + p->spanX;
        b.vy = a.vy + p->spanY;
        b.vz = a.vz + p->spanZ;
        q = pts;
        for (j = p->life; j >= 0; q++, j--) {
            q->vx = (a.vx * j + b.vx * (7 - j)) / 7;
            q->vy = (a.vy * j + b.vy * (7 - j)) / 7;
            q->vz = (a.vz * j + b.vz * (7 - j)) / 7;

            if (j > 0 && j < p->life) {
                seed = seed * 5 + 1;
                q->vx += ((((s16)seed >> 8) - 0x80) * p->tmpl->jitter) >> 8;
                seed = seed * 5 + 1;
                q->vy += ((((s16)seed >> 8) - 0x80) * p->tmpl->jitter) >> 8;
                seed = seed * 5 + 1;
                q->vz += ((((s16)seed >> 8) - 0x80) * p->tmpl->jitter) >> 8;
            }
        }

        if (p->life & 1) {
            Effect_DrawStrip_8006F430(pts, p->life + 1, D_800B1C58_stripTextures[p->tmpl->texture], p->tmpl->width);
        }

        p->life--;
    }
}
