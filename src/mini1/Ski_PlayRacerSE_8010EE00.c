#include "ctx.h"

typedef struct {
    s32 unk0;
    u8 pad4[4];
    s16 unk8;
} Sub;

typedef struct {
    u8 pad0[0x78];
    Sub *unk78[2];
} Obj;

extern u16 D_800BCEC0_raceFlags;
extern u16 D_800BCED4_options;
extern void Ski_PlaySEPan_8011F358(s16, s16, s16, s32);

void Ski_PlayRacerSE_8010EE00(Obj *o, s16 arg1) {
    s16 i;
    s16 k;
    s32 dd;
    s32 n;
    s16 a;
    s16 b;
    s32 d;

    if (!(D_800BCEC0_raceFlags & 0x400)) {
        n = (o->unk78[0]->unk0 >> 6) - 8;
        d = o->unk78[0]->unk8;
        if (n < 0x10) {
            n = 0x10;
        }
        if (n < 0x101) {
            if (d <= 0) {
                a = 0x10000 / n;
                b = 0x10000 / (n - d);
            } else {
                a = 0x10000 / (n + d);
                b = 0x10000 / n;
            }
            Ski_PlaySEPan_8011F358(arg1, a, b, 0x1000);
        }
    } else {
        for (i = 0; i < 2; i++) {
            if (D_800BCED4_options & 2) {
                if (i == 0) {
                    k = -0x40;
                } else {
                    k = 0x40;
                }
            } else {
                k = 0;
            }
            n = (o->unk78[i]->unk0 >> 6) - 8;
            dd = k;
            if (n < 0x10) {
                n = 0x10;
            }
            if (n < 0x101) {
                if (dd <= 0) {
                    a = 0x10000 / n;
                    b = 0x10000 / (n - dd);
                } else {
                    a = 0x10000 / (n + dd);
                    b = 0x10000 / n;
                }
                Ski_PlaySEPan_8011F358(arg1, a, b, 0x1000);
            }
        }
    }
}
