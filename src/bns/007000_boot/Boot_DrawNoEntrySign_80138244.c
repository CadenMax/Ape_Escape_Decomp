#include "ctx.h"

typedef struct {
    u32 tag;
    u32 color;
    u32 xy[4];
} Quad;

typedef struct {
    s8 v[4][2];
} Offs;

extern Offs D_8013840C_signQuadOffsets;
extern u8 D_80138470_signRingTable[][2];
extern void func_80028C84(void *);

void Boot_DrawNoEntrySign_80138244(void) {
    Quad q;
    Offs o;
    s32 i, j, k;

    q.tag = 0x5000000;
    q.color = 0x280000FF;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            o = D_8013840C_signQuadOffsets;
            for (k = 0; k < 4; k++) {
                s32 u = (k + 2) >> 2;
                s32 t = i + (k & 1);
                q.xy[k] = ((o.v[j][1] * D_80138470_signRingTable[16 - t][u] + 0x78) << 16) | (o.v[j][0] * D_80138470_signRingTable[t][u] + 0xA0);
            }
            func_80028C84(&q);
        }
    }
    q.xy[0] = 0x500070;
    q.xy[1] = 0x480078;
    q.xy[2] = 0xA800C8;
    q.xy[3] = 0xA000D0;
    func_80028C84(&q);
}
