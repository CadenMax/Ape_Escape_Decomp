#include "ctx.h"
#include "ski.h"

extern s16 D_8013906C_sinTable[];
int abs(int);

//  returned as float bits: an SFmode return copy is a SUBREG, so local-alloc does not
//    rewrite the out[0] store to use v0 (the only caller ignores the result)
typedef union { s32 i; float f; } ZF;
float Ski_CalcTurnPath_8010CA04(x0, z0, r0, x1, z1, r1, ang0, ang1, out)
    s32 x0;
    s32 z0;
    s32 r0;
    s32 x1;
    s32 z1;
    s32 r1;
    s16 ang0;
    s16 ang1;
    s32 *out;
{
    s32 dx;
    s32 dz;
    s32 d2;
    s32 t;
    s32 len;
    s16 a;
    s16 b;
    s32 v;
    s32 k;
    s32 d;
    s16 *tbl;
    s32 e1;
    s32 e2;

    dx = x1 - x0;
    dz = z1 - z0;
    d2 = dx * dx + dz * dz;

    if (((ang0 ^ ang1) & 0x8000) == 0) {
        t = r1 - r0;
        d2 -= t * t;
        if (d2 <= 0) {
            if (ang0 >= 0) {
                t = (s16)(ang1 - ang0) & 0xFFF;
            } else {
                t = -((s16)(ang0 - ang1) & 0xFFF);
            }

            a = b = ang0 + (s16)t / 2;
            len = 0;
        } else {
            // Called through a cast where the bytes need it: it reads the s32 return value as long long.
            len = ((long long (*)(s32))Ski_Sqrt_8011EECC)(d2);
            // Called through a cast where the bytes need it: it reads the s16 return value as s32.
            t = ((s32 (*)(s32, s32))Ski_Atan2_8011DD7C)(t, -len);
            // Called through a cast where the bytes need it: it reads the s16 return value as s32.
            v = -((s32 (*)(s32, s32))Ski_Atan2_8011DD7C)(dx, dz);

            if (ang0 < 0) {
                a = b = v + t - 0x400;
            } else {
                a = b = v - t + 0x400;
            }
        }
    } else {
        t = r1 + r0;
        d2 -= t * t;
        if (d2 <= 0) {
            tbl = D_8013906C_sinTable;
            k = ang1 >> 2;
            // Called through a cast where the bytes need it: it reads the s16 return value as s32.
            v = -((s32 (*)(s32, s32))Ski_Atan2_8011DD7C)(x1 + tbl[k & 0x3FF] * r1 / 1024 - x0,
                               z1 + tbl[(k + 0x100) & 0x3FF] * r1 / 1024 - z0) + 0x800;

            if (ang0 >= 0) {
                t = (s16)(v - ang0) & 0xFFF;
            } else {
                t = -((s16)(ang0 - v) & 0xFFF);
            }

            a = ang0 + (s16)t / 2;
            b = ang1 + (s16)t / 2;
            len = 0;
        } else {
            len = Ski_Sqrt_8011EECC(d2);
            // Called through a cast where the bytes need it: it reads the s16 return value as s32.
            t = ((s32 (*)(s32, s32))Ski_Atan2_8011DD7C)(t, -len);
            // Called through a cast where the bytes need it: it reads the s16 return value as s32.
            v = -((s32 (*)(s32, s32))Ski_Atan2_8011DD7C)(dx, dz);

            if (ang0 < 0) {
                a = v - t - 0x400;
                b = v - t + 0x400;
            } else {
                a = v + t + 0x400;
                b = v + t - 0x400;
            }
        }
    }

    out[3] = len;

    if (ang0 & 0x8000) {
        d = ang0 - a;
    } else {
        d = a - ang0;
    }

    // do/while(0): keeps the ang1 load below the first arc term; needed for the byte match
    do {
    e1 = abs(((d + 0x40) & 0xFFF) - 0x40);
    out[1] = e1;
    len += e1 * r0 / 652;
    } while (0);

    if (ang1 & 0x8000) {
        d = b - ang1;
    } else {
        d = ang1 - b;
    }

    e2 = abs(((d + 0x40) & 0xFFF) - 0x40);
    out[2] = e2;
    len += e2 * r1 / 652;
    out[0] = len;
    { ZF u; u.i = len; return u.f; }
}
