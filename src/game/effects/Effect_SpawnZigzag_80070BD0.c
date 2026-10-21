#include "ctx.h"

typedef struct {
    s32 *tmpl;                          // 0x00 entry of D_800B2134_zigzagTemplates
    s32 pos;                            // 0x04 pointer to the anchor position (SVECTOR, or VECTOR when posIsVector)
    s16 offX;                           // 0x08 start point offset from pos
    s16 offY;                           // 0x0A
    s16 offZ;                           // 0x0C
    s16 unkE;
    s16 spanX;                          // 0x10 end point = start + span (spawn flag 0x100: span = -offset, so the strip ends at pos)
    s16 spanY;                          // 0x12
    s16 spanZ;                          // 0x14
    s16 unk16;
    u8 life;                            // 0x18 frames left (7 at spawn), 0 = free; points 0..life are built and the strip (life + 1 points) is drawn only on odd values
    u8 posIsVector;                     // 0x19 1 = pos points at an s32 VECTOR, 0 = SVECTOR
    s16 seed;                           // 0x1A random seed for the jitter (rand >> 4 & 0xFF0 at spawn)
} Struct800BB900;

extern Struct800BB900 D_800BB900_zigzags[];
extern u8 D_800B213C_zigzagNext;
extern u16 D_800AE9D0_rand1;
extern s32 D_800B2134_zigzagTemplates[];

void Effect_SpawnZigzag_80070BD0(s32 pos, u8 posIsVector, s32 tmplFlags, s32 scale) {
    Struct800BB900 *p;

    p = &D_800BB900_zigzags[D_800B213C_zigzagNext];
    p->life = 7;
    p->tmpl = &D_800B2134_zigzagTemplates[tmplFlags & 0xFF];
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    p->seed = (D_800AE9D0_rand1 >> 4) & 0xFF0;
    p->posIsVector = posIsVector;
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    p->offX = (((D_800AE9D0_rand1 >> 8) - 0x80) * scale) >> 8;
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    p->offY = (-(D_800AE9D0_rand1 >> 8) * scale) >> 8;
    p->pos = pos;
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    p->offZ = (((D_800AE9D0_rand1 >> 8) - 0x80) * scale) >> 8;

    if (tmplFlags & 0x100) {
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->spanX = -p->offX;
        p->offY = (((D_800AE9D0_rand1 >> 8) - 0x80) * scale) >> 8;
        p->spanZ = -p->offZ;
        p->spanY = -p->offY;
    } else {
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->spanX = (((D_800AE9D0_rand1 >> 8) - 0x80) * scale) >> 7;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->spanY = (((D_800AE9D0_rand1 >> 8) - 0x80) * scale) >> 7;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->spanZ = (((D_800AE9D0_rand1 >> 8) - 0x80) * scale) >> 7;
    }

    D_800B213C_zigzagNext = (D_800B213C_zigzagNext + 1) % 8;
}
