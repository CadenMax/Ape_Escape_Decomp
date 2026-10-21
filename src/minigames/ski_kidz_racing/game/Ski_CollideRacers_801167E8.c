#include "ctx.h"
#include "skiracer.h"
extern int abs(int);

extern u16 D_801403F8_raceFlags;
extern s16 D_80140378_racerCount;
extern s16 D_80140380_player1Char;
extern s16 D_80179D58_gridOrder[];
extern SkiRacer D_80141E30_racers[];
extern s32 Ski_Dist2D_8011EDE0(s32, s32);
extern void Ski_PlaySEPan_8011F358(s16, s16, s16, s32);
extern void Ski_AddRumbleLarge_80123688(s32, s16);
extern void Ski_AddRumbleSmall_801236C8(s32, s16);

void Ski_CollideRacers_801167E8(void) {
    s16 pb;
    s32 ax;
    s32 ay;
    s32 az;
    s32 avx;
    s32 avz;
    s16 i;
    s16 j;
    s16 pa;
    SkiRacer *a;
    SkiRacer *b;
    s32 dx, dz, d;
    s32 nx, nz;
    s32 rvx, rvz;
    s32 dot, px, pz;
    s32 m;

    for (i = 0; i < D_80140378_racerCount - 1; i++) {
        if (!(D_801403F8_raceFlags & 0x400)) {
            a = &D_80141E30_racers[i];
            pa = (i == D_80140380_player1Char) ? 0 : -1;
        } else {
            pa = i;
            a = &D_80141E30_racers[D_80179D58_gridOrder[i]];
        }

        ax = a->x;
        ay = a->y;
        az = a->z;

        for (j = i + 1; j < D_80140378_racerCount; j++) {
            if (!(D_801403F8_raceFlags & 0x400)) {
                b = &D_80141E30_racers[j];
                pb = (j == D_80140380_player1Char) ? 0 : -1;
            } else {
                pb = j;
                b = &D_80141E30_racers[D_80179D58_gridOrder[j]];
            }

            {
                s32 ex = b->x - ax;
                s32 ez;

                if ((u32)(ex + 0x8000) > 0x10000) continue;
                ez = b->z - az;
                if ((u32)(ez + 0x8000) > 0x10000) continue;

                if ((u32)(b->y - ay + 0x2000) > 0x4000) continue;

                if (Ski_Dist2D_8011EDE0(ex >> 4, ez >> 4) >= 0x800) continue;
            }

            dx = (b->x - b->velX) - (ax - a->velX);
            dz = (b->z - b->velZ) - (az - a->velZ);
            d = Ski_Dist2D_8011EDE0(dx, dz);
            if (d == 0) {
                d = 1;
                dx = 1;
            }

            dx = (dx << 10) / d;
            dz = (dz << 10) / d;
            avx = a->velX;
            rvx = avx - b->velX;
            avz = a->velZ;
            rvz = avz - b->velZ;
            d = (rvx * dx + rvz * dz) / 1024;
            px = d * dx / 1024;
            pz = d * dz / 1024;

            if (a->bumpTimer == 0 || b->bumpTimer == 0) {
                if (!(D_801403F8_raceFlags & 0x400)) {
                    SkiLoopSound *ea = a->loopSounds[0];
                    SkiLoopSound *eb = b->loopSounds[0];
                    s32 k = ((ea->camDist + eb->camDist) >> 7) - 8;
                    s16 l, r;
                    s32 w = (ea->panAngle + eb->panAngle) >> 1;

                    if (k < 0x10) {
                        k = 0x10;
                    }

                    if (k <= 0x100) {
                        if (w <= 0) {
                            l = 0x10000 / k;
                            r = 0x10000 / (k - w);
                        } else {
                            l = 0x10000 / (k + w);
                            r = 0x10000 / k;
                        }

                        Ski_PlaySEPan_8011F358(0x12, l, r, 0x1000);
                    }
                } else {
                    Ski_PlaySEPan_8011F358(0x12, 0x1000, 0x1000, 0x1000);
                }
            }

            if (a->bumpTimer == 0) {
                a->velX = (b->velX + ((rvx - px) / 2 - px / 8)) / 2;
                a->velZ = (b->velZ + ((rvz - pz) / 2 - pz / 8)) / 2;
                d = Ski_Dist2D_8011EDE0(a->velX >> 6, a->velZ >> 6);
                if (d > 0x100) {
                    a->velX = (a->velX << 9) / d;
                    a->velZ = (a->velZ << 9) / d;
                }

                if ((D_801403F8_raceFlags & 0x40) && pa >= 0) {
                    m = abs(d);
                    {
                        s16 v = (m >> 5) + 0x200;

                        if (!(a->flags & 0x100)) {
                            Ski_AddRumbleLarge_80123688(pa, v);
                        }
                    }

                    {
                        s16 v = (m >> 4) + 0x400;

                        if (!(a->flags & 0x100)) {
                            Ski_AddRumbleSmall_801236C8(pa, v);
                        }
                    }
                }
            }

            a->bumpTimer = 8;
            if (b->bumpTimer == 0) {
                b->velX = (avx - ((rvx - px) / 2 - px / 8)) / 2;
                b->velZ = (avz - ((rvz - pz) / 2 - pz / 8)) / 2;
                d = Ski_Dist2D_8011EDE0(b->velX >> 6, b->velZ >> 6);
                if (d > 0x100) {
                    b->velX = (b->velX << 9) / d;
                    b->velZ = (b->velZ << 9) / d;
                }

                if ((D_801403F8_raceFlags & 0x40) && pb >= 0) {
                    m = abs(d);
                    {
                        s16 v = (m >> 5) + 0x200;

                        if (!(b->flags & 0x100)) {
                            Ski_AddRumbleLarge_80123688(pb, v);
                        }
                    }

                    {
                        s16 v = (m >> 4) + 0x400;

                        if (!(b->flags & 0x100)) {
                            Ski_AddRumbleSmall_801236C8(pb, v);
                        }
                    }
                }
            }

            b->bumpTimer = 8;
        }
    }

    for (i = 0; i < 5; i++) {
        if (D_80141E30_racers[i].bumpTimer != 0) {
            D_80141E30_racers[i].bumpTimer--;
        }
    }
}
