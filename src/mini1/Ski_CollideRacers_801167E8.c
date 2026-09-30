#include "ctx.h"
extern int abs(int);

typedef struct {
    s32 unk0;
    u8 pad4[4];
    s16 unk8;
} E;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 pad14[0x20];
    u16 unk34;
    u8 pad36[0x16];
    s16 unk4C;
    u8 pad4E[0x2A];
    E *unk78;
    E *unk7C;
} Obj;

extern u16 D_800BCEC0_raceFlags;
extern s16 D_800BCE40_racerCount;
extern s16 D_800BCE48_player1Char;
extern s16 D_80179D58_gridOrder[];
extern Obj D_80141E30_racers[];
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
    Obj *a;
    Obj *b;
    s32 dx, dz, d;
    s32 nx, nz;
    s32 rvx, rvz;
    s32 dot, px, pz;
    s32 m;

    for (i = 0; i < D_800BCE40_racerCount - 1; i++) {
        if (!(D_800BCEC0_raceFlags & 0x400)) {
            a = &D_80141E30_racers[i];
            pa = (i == D_800BCE48_player1Char) ? 0 : -1;
        } else {
            pa = i;
            a = &D_80141E30_racers[D_80179D58_gridOrder[i]];
        }
        ax = a->unk0;
        ay = a->unk8;
        az = a->unk4;
        for (j = i + 1; j < D_800BCE40_racerCount; j++) {
            if (!(D_800BCEC0_raceFlags & 0x400)) {
                b = &D_80141E30_racers[j];
                pb = (j == D_800BCE48_player1Char) ? 0 : -1;
            } else {
                pb = j;
                b = &D_80141E30_racers[D_80179D58_gridOrder[j]];
            }
            {
                s32 ex = b->unk0 - ax;
                s32 ez;
                if ((u32)(ex + 0x8000) > 0x10000) continue;
                ez = b->unk4 - az;
                if ((u32)(ez + 0x8000) > 0x10000) continue;
                if ((u32)(b->unk8 - ay + 0x2000) > 0x4000) continue;
                if (Ski_Dist2D_8011EDE0(ex >> 4, ez >> 4) >= 0x800) continue;
            }
            dx = (b->unk0 - b->unkC) - (ax - a->unkC);
            dz = (b->unk4 - b->unk10) - (az - a->unk10);
            d = Ski_Dist2D_8011EDE0(dx, dz);
            if (d == 0) {
                d = 1;
                dx = 1;
            }
            dx = (dx << 10) / d;
            dz = (dz << 10) / d;
            avx = a->unkC;
            rvx = avx - b->unkC;
            avz = a->unk10;
            rvz = avz - b->unk10;
            d = (rvx * dx + rvz * dz) / 1024;
            px = d * dx / 1024;
            pz = d * dz / 1024;
            if (a->unk4C == 0 || b->unk4C == 0) {
                if (!(D_800BCEC0_raceFlags & 0x400)) {
                    E *ea = a->unk78;
                    E *eb = b->unk78;
                    s32 k = ((ea->unk0 + eb->unk0) >> 7) - 8;
                    s16 l, r;
                    s32 w = (ea->unk8 + eb->unk8) >> 1;
                    if (k < 0x10) {
                        k = 0x10;
                    }
                    if (k > 0x100) {
                        goto skip;
                    }
                    if (w <= 0) {
                        l = 0x10000 / k;
                        r = 0x10000 / (k - w);
                    } else {
                        l = 0x10000 / (k + w);
                        r = 0x10000 / k;
                    }
                    Ski_PlaySEPan_8011F358(0x12, l, r, 0x1000);
                } else {
                    Ski_PlaySEPan_8011F358(0x12, 0x1000, 0x1000, 0x1000);
                }
            }
        skip:
            if (a->unk4C == 0) {
                a->unkC = (b->unkC + ((rvx - px) / 2 - px / 8)) / 2;
                a->unk10 = (b->unk10 + ((rvz - pz) / 2 - pz / 8)) / 2;
                d = Ski_Dist2D_8011EDE0(a->unkC >> 6, a->unk10 >> 6);
                if (d > 0x100) {
                    a->unkC = (a->unkC << 9) / d;
                    a->unk10 = (a->unk10 << 9) / d;
                }
                if ((D_800BCEC0_raceFlags & 0x40) && pa >= 0) {
                    m = abs(d);
                    {
                        s16 v = (m >> 5) + 0x200;
                        if (!(a->unk34 & 0x100)) {
                            Ski_AddRumbleLarge_80123688(pa, v);
                        }
                    }
                    {
                        s16 v = (m >> 4) + 0x400;
                        if (!(a->unk34 & 0x100)) {
                            Ski_AddRumbleSmall_801236C8(pa, v);
                        }
                    }
                }
            }
            a->unk4C = 8;
            if (b->unk4C == 0) {
                b->unkC = (avx - ((rvx - px) / 2 - px / 8)) / 2;
                b->unk10 = (avz - ((rvz - pz) / 2 - pz / 8)) / 2;
                d = Ski_Dist2D_8011EDE0(b->unkC >> 6, b->unk10 >> 6);
                if (d > 0x100) {
                    b->unkC = (b->unkC << 9) / d;
                    b->unk10 = (b->unk10 << 9) / d;
                }
                if ((D_800BCEC0_raceFlags & 0x40) && pb >= 0) {
                    m = abs(d);
                    {
                        s16 v = (m >> 5) + 0x200;
                        if (!(b->unk34 & 0x100)) {
                            Ski_AddRumbleLarge_80123688(pb, v);
                        }
                    }
                    {
                        s16 v = (m >> 4) + 0x400;
                        if (!(b->unk34 & 0x100)) {
                            Ski_AddRumbleSmall_801236C8(pb, v);
                        }
                    }
                }
            }
            b->unk4C = 8;
        }
    }
    for (i = 0; i < 5; i++) {
        if (D_80141E30_racers[i].unk4C != 0) {
            D_80141E30_racers[i].unk4C--;
        }
    }
}
