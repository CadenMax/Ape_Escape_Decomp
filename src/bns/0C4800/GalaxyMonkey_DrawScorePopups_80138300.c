#include "ctx.h"
typedef struct {
    s32 unk0;
    s16 x;
    s16 y;
    s16 timer;
    s16 unkA;
} Spark;
typedef struct {
    s16 unk0;
    u8 pad[0x16];
    Spark sparks[6];
} SparkState;
extern SparkState D_8013FCC0;
extern void GalaxyMonkey_DrawSmallText_8013850C(s32, s32, s32, s32);
void GalaxyMonkey_DrawScorePopups_80138300(void) {
    s32 i;
    Spark *p = D_8013FCC0.sparks;
    for (i = 0; i < 6; i++, p++) {
        if (p->timer != 0) {
            p->timer--;
            D_8013FCC0.unk0 = p->unkA;
            GalaxyMonkey_DrawSmallText_8013850C(p->x, p->y, p->unk0, 0x808080);
        }
    }
}
