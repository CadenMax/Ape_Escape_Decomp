#include "ctx.h"

typedef struct {
    u8 pad0[0x4C];
    s32 unk4C;
    u8 pad50[0x824];
    s32 unk874;
} Obj;

extern s16 D_800BCDFC;
extern s32 D_800BCE00;
extern u16 D_800BCE04;
extern s16 D_800BCE28;
extern s16 D_800BCECC;
extern s16 D_800BCED2;
extern s16 D_800BCED8[3];
extern s16 D_8012E354[];
extern Obj D_80146380;
extern s32 Boxing_Rand_80111D38(void);
extern s16 Boxing_PlaySEPan_801120A0(s32, s32, s32, s32);
extern void func_801291F8(s32, s16, s16);

void Boxing_UpdateCrowdNoise_8010D8FC(void) {
    s16 i;
    s16 t;
    s16 idx;
    s16 dx;
    s16 dy;
    s16 ax;
    s16 ay;
    u16 pad;

    if (D_800BCED2 != 0) {
        D_800BCECC += D_800BCED2;
        if (D_800BCECC < 0) {
            D_800BCECC = 0;
        }
        if (D_800BCECC > 0x600) {
            D_800BCECC = 0x600;
        }
    } else {
        pad = D_800BCE04;
        if (pad & 0x100) {
            if ((pad & 0x700) == 0x500) {
                D_800BCECC += (0x400 - D_800BCECC) >> 6;
            } else {
                D_800BCECC += (0xC0 - D_800BCECC) >> 6;
            }
        } else if (pad & 0x8C0) {
            if (D_800BCE28 >= 0x1C3) {
                D_800BCECC += (0x600 - D_800BCECC) >> 5;
            } else {
                D_800BCECC += (0x400 - D_800BCECC) >> 5;
            }
        } else {
            i = (D_80146380.unk4C + D_80146380.unk874) >> 4;
            if (i < 0x100) {
                i = 0x100;
            }
            t = ((0x2000 / i) << 4) + 0x80;
            D_800BCECC += (t - D_800BCECC) >> 5;
        }
    }
    for (i = 0; i < 3; i++) {
        if (D_800BCED8[i] < 0) {
            D_800BCED8[i]++;
            if (D_800BCED8[i] == 0) {
                D_800BCED8[i] = Boxing_PlaySEPan_801120A0(0xE, 0, 0, (Boxing_Rand_80111D38() & 0xFF) + 0xF80);
            }
        } else {
            idx = (D_800BCDFC << i) + i * 96;
            dx = (D_8012E354[idx & 0x3FF] * D_800BCECC) / 128;
            ax = dx;
            if (dx < 0) {
                ax = -dx;
            }
            dy = (D_8012E354[(idx + 0x100) & 0x3FF] * D_800BCECC) / 128;
            ay = dy;
            if (dy < 0) {
                ay = -dy;
            }
            ax += 0x200;
            ay += 0x200;
            if (!(D_800BCE00 & 1)) {
                ax = ay = (ax + ay) >> 1;
            }
            func_801291F8(D_800BCED8[i], ax, ay);
        }
    }
}
