// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80140440_courseData
#include "ctx.h"
#include "ski.h"

// Declared as `s32 *D_80140440_courseData` (ski.h declares `u8 *D_80140440_courseData`): the shipped code in this file
// needs it.
extern s32 *D_80140440_courseData;

s16 Ski_CollideObstacles_80116070(s32 x, s32 z, s32 vx, s32 vz, s32 h, s16 *out) {
    // never used: reserves its bytes of the frame, which the other locals' stack offsets need; needed for the byte match
    s16 unused[4];
    s16 iter;
    u16 cell;
    s16 count;
    s32 rx;
    s32 rz;
    s16 hit;
    s16 n;
    s32 *b;
    s32 o;
    u16 *p;
    s32 px, pz, nx, nz;
    u16 flags;
    s16 x0, z0, dx, dz;
    s16 len, ux, uz, relx, relz, r;
    s32 t, d, c2;

    cell = ((((z >> 10) + 0x20) & 0x3F) << 6) | (((x >> 10) + 0x20) & 0x3F);
    hit = 0;
    rz = 0;
    rx = 0;
    iter = 0;
    nx = x;
    px = nx;
    nz = z;
    pz = nz;

    do {
        b = D_80140440_courseData;
        o = b[1];
        n = 0;
        b += o / 4;
        // empty do/while(0): keeps the cell reload after the table offset add; needed for the byte match
        do {} while (0);
        p = (u16 *)&b[0x1001] + b[cell + 1];
        count = *p++;
        for (; count > 0; count--) {
            flags = *p;

            switch ((s16)*p & 0xF000) {
            default:
                p++;
            case 0x1000:
                x0 = p[1];
                z0 = p[2];
                dx = p[3];
                dz = p[4];
                p += 5;

                if (!(flags & 0x100) && h >= 0x4400) {
                    continue;
                }

                if (dx >= 0) {
                    if (px < x0 - 24) continue;

                    if (x0 + dx + 24 < px) continue;
                } else {
                    if (px < x0 + dx - 24) continue;

                    if (x0 + 24 < px) continue;
                }

                if (dz >= 0) {
                    if (pz < z0 - 24) continue;

                    if (z0 + dz + 24 < pz) continue;
                } else {
                    if (pz < z0 + dz - 24) continue;

                    if (z0 + 24 < pz) continue;
                }

                len = Ski_Dist2D_8011EDE0(dx, dz);
                if (len == 0) {
                    len = 1;
                }

                ux = (dx << 12) / len;
                uz = (dz << 12) / len;
                relx = px - x0;
                relz = pz - z0;
                t = (ux * relx + uz * relz) >> 12;
                if (t < 0 || len < t) continue;
                d = (ux * relz - uz * relx) >> 12;
                if (d < -24 || d > 24) continue;

                if (++n >= 2) {
                    s32 proj;
                    s32 ax = nx - x0;
                    s32 az = nz - z0;
                    proj = (ux * ax + uz * az) >> 12;
                    if (proj < 0 || len < proj) {
                        s32 e = (ux * az - uz * ax) >> 12;
                        if (e < -24 || e > 24) continue;
                    }
                }

                d = (ux * (((relz << 10) - vz) >> 10) - uz * (((relx << 10) - vx) >> 10)) >> 12;
                c2 = ux * vz - uz * vx;
                if ((c2 ^ d) >= 0) continue;
                hit = 1;

                if (d >= 0) {
                    nx = x0 + ux * t / 4096 - uz * 24 / 4096;
                    nz = z0 + uz * t / 4096 + ux * 24 / 4096;
                } else {
                    nx = x0 + ux * t / 4096 + uz * 24 / 4096;
                    nz = z0 + uz * t / 4096 - ux * 24 / 4096;
                }

                rx = ux;
                rz = uz;
                break;
            case 0x2000:
                x0 = p[1];
                z0 = p[2];
                r = p[3] + 0x16;
                p += 4;

                if (!(flags & 0x100) && h >= 0x4400) {
                    continue;
                }

                if (x < x0 - r) continue;

                if (x0 + r < x) continue;

                if (z < z0 - r) continue;

                if (z0 + r < z) continue;

                if (r < Ski_Dist2D_8011EDE0(px - x0, pz - z0)) continue;

                if (++n >= 2) {
                    if (r < Ski_Dist2D_8011EDE0(nx - x0, nz - z0)) continue;
                }

                {
                    s16 a = Ski_Atan2_8011DD7C((((px << 10) - vx) >> 10) - x0, (((pz << 10) - vz) >> 10) - z0) >> 2;
                    rz = D_8013906C_sinTable[a & 0x3FF] * 4;
                    hit = 1;
                    rx = D_8013906C_sinTable[(a + 0x100) & 0x3FF] * 4;
                    nx = x0 + rz * (r + 1) / 4096;
                    nz = z0 - rx * (r + 1) / 4096;
                }
                break;
            }
        }

        px = nx;

        if (n < 2) break;
        pz = nz;
    } while (++iter < 4);

    out[0] = rx;
    out[1] = rz;
    out[2] = nx;
    out[3] = nz;
    o = hit; return o;
}
