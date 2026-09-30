#include "ctx.h"

typedef struct {
    SVECTOR a;
    SVECTOR b;
} Seg;

typedef struct {
    /* 0x000 */ u16 unk0;
    /* 0x002 */ u8 pad2[0x12];
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s32 unk20;
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ s32 unk2C;
    /* 0x030 */ s32 unk30;
    /* 0x034 */ u8 pad34[0xC];
    /* 0x040 */ s16 unk40[2];
    /* 0x044 */ s16 unk44[2];
    /* 0x048 */ s16 unk48;
    /* 0x04A */ u8 pad4A[2];
    /* 0x04C */ s32 unk4C;
    /* 0x050 */ s32 unk50;
    /* 0x054 */ u8 pad54[0x2BC - 0x54];
    /* 0x2BC */ MATRIX unk2BC;
    /* 0x2DC */ Seg seg[3];
    /* 0x30C */ u8 pad30C[0x324 - 0x30C];
    /* 0x324 */ s16 unk324;
    /* 0x326 */ s16 unk326;
    /* 0x328 */ s16 unk328;
    /* 0x32A */ s16 unk32A;
    /* 0x32C */ s16 unk32C;
    /* 0x32E */ s16 unk32E;
    /* 0x330 */ u8 pad330[4];
    /* 0x334 */ s32 unk334;
    /* 0x338 */ s16 unk338;
    /* 0x33A */ s16 unk33A;
    /* 0x33C */ s16 unk33C;
    /* 0x33E */ s16 unk33E;
    /* 0x340 */ s16 unk340;
    /* 0x342 */ s16 unk342;
    /* 0x344 */ s16 unk344;
    /* 0x346 */ s16 unk346;
    /* 0x348 */ s16 unk348;
    /* 0x34A */ s16 unk34A;
    /* 0x34C */ s16 unk34C;
    /* 0x34E */ s16 unk34E;
    /* 0x350 */ s16 unk350;
    /* 0x352 */ s16 unk352;
    /* 0x354 */ s16 unk354;
    /* 0x356 */ s16 unk356;
    /* 0x358 */ s16 unk358;
    /* 0x35A */ s16 unk35A;
    /* 0x35C */ s16 unk35C;
    /* 0x35E */ s16 unk35E;
    /* 0x360 */ s16 unk360;
    /* 0x362 */ s16 unk362;
    /* 0x364 */ s16 unk364;
    /* 0x366 */ s16 unk366;
    /* 0x368 */ s16 unk368;
    /* 0x36A */ s16 unk36A;
    /* 0x36C */ s16 unk36C;
    /* 0x36E */ u8 pad36E[0x3A2 - 0x36E];
    /* 0x3A2 */ s16 unk3A2;
    /* 0x3A4 */ u8 pad3A4[0x770 - 0x3A4];
    /* 0x770 */ s16 unk770;
    /* 0x772 */ s16 unk772;
    /* 0x774 */ s16 unk774;
    /* 0x776 */ s16 unk776;
    /* 0x778 */ u8 pad778[0x786 - 0x778];
    /* 0x786 */ s16 unk786;
    /* 0x788 */ u8 pad788[0x828 - 0x788];
} Plr;

extern Plr D_80146380_boxers[];
extern Plr D_80146BA8_boxer2;
extern s16 D_8012E354_sinTable[];
extern u16 D_8012CD78_downCountSEOffsets[];
extern u16 D_8012CD88_clashSEOffsets[];
extern u16 D_8012CD98_hardHitSEOffsets[];

extern u16 D_800BCE04_gameFlags;
extern s16 D_800BCE06_playerFlags;
extern s16 D_800BCE28_downTimer;
extern s16 D_800BCE2A_downCount;
extern s16 D_800BCE68_leftStickX[2];
extern s16 D_800BCE6C_leftStickY[2];
extern s16 D_800BCE70_rightStickX[2];
extern s16 D_800BCE74_rightStickY[2];
extern s16 D_800BCEB4_getUpInputLock;
extern s16 D_800BCEC0_scoreBalance;

extern void Boxing_CpuControl_80112378(Plr *);
extern void Boxing_UpdateBoxer_80108468(Plr *);
extern s32 Boxing_Length3_801109D0(s32, s32, s32);
extern void func_8011C668(SVECTOR *, SVECTOR *);
extern void func_8011CB08(MATRIX *, SVECTOR *, SVECTOR *);
extern void Boxing_SetVibSmallTimer_80117FB8(s32, s32);
extern void Boxing_SetVibLargeTimer_80117FD0(s32, s32);
extern void Boxing_SpawnClashSparks_8010C554(s16, s16, s16, SVECTOR *);
extern void Boxing_SpawnHitSparks_8010C88C(s16, s16, s16, s16, SVECTOR *);
extern s32 Boxing_Rand_80111D38(void);
extern s16 Boxing_PlaySEPan_801120A0(s16, s16, s16, s16);
extern s32 Boxing_Hypot_80111B30(s32, s32);
extern SVECTOR *Boxing_ApplyHeadHit_80108280(Plr *, MATRIX *, SVECTOR *, s16);
extern void Boxing_CountTrainingHit_80110650(s32);
extern s32 Boxing_Atan2_80110B90(s32, s32);

#define abs(x) ((x) < 0 ? -(x) : (x))

void Boxing_UpdateBoxers_80108668(void) {
    SVECTOR d;
    SVECTOR r;
    SVECTOR v;
    SVECTOR w;
    SVECTOR u;
    SVECTOR x;
    Seg *a;
    Seg *b;
    SVECTOR *s;
    s16 i;
    s16 j;
    s32 dd;
    s16 n;
    s32 m;
    s32 e;
    s32 f;
    s32 g;
    s32 h;
    s32 inc;
    s16 c;
    s16 idx;

    if (D_800BCEB4_getUpInputLock != 0) {
        D_800BCEB4_getUpInputLock--;
    }
    {
    Plr *p0 = &D_80146380_boxers[0];
    if (D_800BCE06_playerFlags & 0x4000) {
        s32 k0, k1, k2, k3;
        idx = p0->unk786;
        k0 = (D_8012E354_sinTable[0x120] * D_800BCE68_leftStickX[idx] + D_8012E354_sinTable[0x20] * D_800BCE6C_leftStickY[idx]) / 1024;
        k1 = (D_8012E354_sinTable[0x120] * D_800BCE6C_leftStickY[idx] - D_8012E354_sinTable[0x20] * D_800BCE68_leftStickX[idx]) / 1024;
        k2 = (D_8012E354_sinTable[0xE0] * D_800BCE70_rightStickX[idx] + D_8012E354_sinTable[0x3E0] * D_800BCE74_rightStickY[idx]) / 1024;
        k3 = (D_8012E354_sinTable[0xE0] * D_800BCE74_rightStickY[idx] - D_8012E354_sinTable[0x3E0] * D_800BCE70_rightStickX[idx]) / 1024;
        p0->unk770 = k0;
        p0->unk772 = -k1;
        p0->unk774 = k2;
        p0->unk776 = -k3;
    } else {
        Boxing_CpuControl_80112378(p0);
    }
    Boxing_UpdateBoxer_80108468(p0);
    }
    {
    Plr *p1 = &D_80146BA8_boxer2;
    if (D_800BCE06_playerFlags & 0x8000) {
        s32 k0, k1, k2, k3;
        k0 = (D_8012E354_sinTable[0x120] * D_800BCE68_leftStickX[1] + D_8012E354_sinTable[0x20] * D_800BCE6C_leftStickY[1]) / 1024;
        k1 = (D_8012E354_sinTable[0x120] * D_800BCE6C_leftStickY[1] - D_8012E354_sinTable[0x20] * D_800BCE68_leftStickX[1]) / 1024;
        k2 = (D_8012E354_sinTable[0xE0] * D_800BCE70_rightStickX[1] + D_8012E354_sinTable[0x3E0] * D_800BCE74_rightStickY[1]) / 1024;
        k3 = (D_8012E354_sinTable[0xE0] * D_800BCE74_rightStickY[1] - D_8012E354_sinTable[0x3E0] * D_800BCE70_rightStickX[1]) / 1024;
        p1->unk770 = k0;
        p1->unk772 = -k1;
        p1->unk774 = k2;
        p1->unk776 = -k3;
    } else {
        Boxing_CpuControl_80112378(p1);
    }
    Boxing_UpdateBoxer_80108468(p1);
    }

    if (D_800BCE2A_downCount != 0) {
        D_800BCE2A_downCount--;
        if ((D_800BCE2A_downCount & 0xFF) == 0) {
            D_800BCE2A_downCount = 0;
        }
    }
    if (D_800BCE04_gameFlags & 0xC0) {
        if (D_800BCE28_downTimer != 0) {
            D_800BCE28_downTimer--;
        }
    } else {
        D_800BCE2A_downCount = 0;
        D_800BCE28_downTimer = 0;
    }
    if ((D_800BCE04_gameFlags & 0xD20) == 0x20) {
        c = D_800BCE28_downTimer;
        if (c >= 0) {
            if (c < 0x1C2) {
                if ((s16)(c % 50) == 0x31) {
                    m = (Boxing_Rand_80111D38() & 0x1FF) + 0xB00;
                    Boxing_PlaySEPan_801120A0(D_8012CD78_downCountSEOffsets[Boxing_Rand_80111D38() & 7] + 0x10, 0x1000, 0x1000, m);
                    D_800BCE2A_downCount = ((0x1C2 - D_800BCE28_downTimer) / 50 << 8) + 0x32;
                }
            }
        }
    }

    if ((D_800BCE04_gameFlags & 0x500) != 0x100 && !(D_800BCE04_gameFlags & 0x800)) {
        {
        Plr *p = &D_80146380_boxers[0];
        Plr *q = &D_80146380_boxers[1];
        for (i = 0; i < 2; i++) {
            a = &p->seg[i + 1];
            for (j = 0; j < 2; j++) {
                b = &q->seg[j + 1];
                if (Boxing_Length3_801109D0(b->a.vx - a->a.vx, b->a.vy - a->a.vy, b->a.vz - a->a.vz) < 0x14) {
                    d.vx = b->b.vx - a->b.vx;
                    d.vy = b->b.vy - a->b.vy;
                    d.vz = b->b.vz - a->b.vz;
                    dd = Boxing_Length3_801109D0(d.vx, d.vy, d.vz) - Boxing_Length3_801109D0(b->a.vx - a->a.vx, b->a.vy - a->a.vy, b->a.vz - a->a.vz);
                    n = (s16)dd / 4;
                    if (n >= 5) {
                        n = 4;
                    }
                    if (n < 0) {
                        n = 0;
                    }
                    if (d.vx == 0 && d.vy == 0 && d.vz == 0) {
                        d.vz = 1;
                    }
                    func_8011C668(&d, &d);
                    u.vx = (a->a.vx - a->b.vx) * 4;
                    u.vy = (a->a.vy - a->b.vy) * 4;
                    u.vz = (a->a.vz - a->b.vz) * 4;
                    x.vx = (b->a.vx - b->b.vx) * 4;
                    x.vy = (b->a.vy - b->b.vy) * 4;
                    x.vz = (b->a.vz - b->b.vz) * 4;
                    r.vx = x.vx - u.vx;
                    r.vy = x.vy - u.vy;
                    r.vz = x.vz - u.vz;
                    {
                        s32 k;
                        g = d.vx * r.vx;
                        k = (g + d.vy * r.vy + d.vz * r.vz) / 4096;
                        v.vx = d.vx * k / 4096;
                        v.vy = d.vy * k / 4096;
                        v.vz = d.vz * k / 4096;
                    }
                    w.vx = x.vx - v.vx;
                    w.vy = x.vy - v.vy;
                    w.vz = x.vz - v.vz;
                    v.vx = u.vx + v.vx;
                    v.vy = u.vy + v.vy;
                    v.vz = u.vz + v.vz;
                    func_8011CB08(&p->unk2BC, &v, &r);
                    if (i == 0) {
                        p->unk24 = r.vx * 96;
                        p->unk28 = r.vz * 96;
                    } else {
                        p->unk2C = r.vx * 96;
                        p->unk30 = r.vz * 96;
                    }
                    func_8011CB08(&q->unk2BC, &w, &r);
                    if (j == 0) {
                        q->unk24 = r.vx * 96;
                        q->unk28 = r.vz * 96;
                    } else {
                        q->unk2C = r.vx * 96;
                        q->unk30 = r.vz * 96;
                    }
                    if (p->unk40[i] == 0 && n != 0) {
                        Boxing_SetVibSmallTimer_80117FB8(p->unk786, n);
                    }
                    if (q->unk40[i] == 0 && n != 0) {
                        Boxing_SetVibSmallTimer_80117FB8(q->unk786, n);
                    }
                    if (p->unk40[i] == 0 || q->unk40[j] == 0) {
                        Boxing_SpawnClashSparks_8010C554((b->a.vx + a->a.vx) / 2, (b->a.vy + a->a.vy) / 2, (b->a.vz + a->a.vz) / 2, &d);
                        if ((s16)dd >= 0x10) {
                            s16 e1 = (s16)dd * 32 + 0x400;
                            s16 f1 = (0x10 - (s16)dd) * 32 + 0x1800;
                            Boxing_PlaySEPan_801120A0(D_8012CD88_clashSEOffsets[Boxing_Rand_80111D38() & 7] + 8, e1, e1, f1);
                        }
                    }
                    p->unk40[i] = 0x13;
                    q->unk40[j] = 0x13;
                }
            }
        }
        }
        {
        Plr *p = &D_80146380_boxers[0];
        if (p[0].unk40[0] != 0) {
            p[0].unk40[0]--;
        }
        if (p[0].unk40[1] != 0) {
            p[0].unk40[1]--;
        }
        if (p[1].unk40[0] != 0) {
            p[1].unk40[0]--;
        }
        if (p[1].unk40[1] != 0) {
            p[1].unk40[1]--;
        }
        }

        {
        Seg *sg;
        for (i = 0; i < 2; i++) {
            Plr *p = &D_80146380_boxers[i];
            Plr *q = &D_80146380_boxers[i ^ 1];
            for (j = 0; j < 2; j++) {
                sg = &p->seg[j + 1];
                if (Boxing_Length3_801109D0(q->seg[0].a.vx - sg->a.vx, q->seg[0].a.vy - sg->a.vy, q->seg[0].a.vz - sg->a.vz) < 0x26) {
                    s32 dg;
                    s32 e;
                    s32 f;
                    s32 m;
                    s32 h;
                    s16 c;
                    SVECTOR *s;

                    u.vx = (q->seg[0].b.vx - sg->b.vx) + (sg->a.vx - sg->b.vx);
                    u.vy = (q->seg[0].b.vy - sg->b.vy) + (sg->a.vy - sg->b.vy);
                    u.vz = (q->seg[0].b.vz - sg->b.vz) + (sg->a.vz - sg->b.vz);
                    if (j == 0) {
                        e = Boxing_Hypot_80111B30(p->unk14, p->unk18) >> 8;
                    } else {
                        e = Boxing_Hypot_80111B30(p->unk1C, p->unk20) >> 8;
                    }
                    e = 0x74 - e;
                    if (e >= 0x25) {
                        e = 0x48 - e;
                    }
                    dg = Boxing_Length3_801109D0((q->seg[0].b.vx - sg->b.vx) >> 1, q->seg[0].b.vy - sg->b.vy, q->seg[0].b.vz - sg->b.vz) - Boxing_Length3_801109D0((q->seg[0].a.vx - sg->a.vx) >> 1, q->seg[0].a.vy - sg->a.vy, q->seg[0].a.vz - sg->a.vz);
                    dg = dg * 5 / 6;
                    {
                        s32 f;
                        s32 m;

                        f = e;
                        if (f > 0x20) {
                            f = 0x20;
                        }
                        if (f < 8) {
                            f = 8;
                        }
                        m = dg;
                        if (m > 0x10) {
                            m = (m + 0x10) >> 1;
                        }
                        if (m < 4) {
                            m = 4;
                        }
                        h = (f * m) >> 1;
                        m = dg;
                        if (m > 0x20) {
                            m = (m + 0x20) >> 1;
                        }
                        if (m < 4) {
                            m = 4;
                        }
                        g = (f * m) << 1;
                    }
                    if (g < h) {
                        g = h;
                    }
                    if (j == 0) {
                        g -= g >> 2;
                        h -= h >> 2;
                        c = (p->unk20 >> 6) + 0x100;
                    } else {
                        c = (p->unk18 >> 6) + 0x100;
                    }
                    if (c < 0x100) {
                        c = 0x100;
                    }
                    g = (g << 8) / c;
                    h = (h << 8) / c;
                    s = Boxing_ApplyHeadHit_80108280(q, &p->unk2BC, &u, (g >> 1) + 0xC8);
                    if (j == 0) {
                        p->unk24 -= s->vx;
                        p->unk28 -= s->vz;
                    } else {
                        p->unk2C -= s->vx;
                        p->unk30 -= s->vz;
                    }
                    if (q->unk328 == 0 && p->unk44[j] == 0) {
                        s32 r;
                        s32 t;
                        c = g / 256 + 1;
                        if ((D_800BCE06_playerFlags >> i) & 0x4000) {
                            c += c >> 2;
                        }
                        if (i == 0) {
                            D_800BCEC0_scoreBalance += c;
                            if (D_800BCEC0_scoreBalance > 0x4000) {
                                D_800BCEC0_scoreBalance = 0x4000;
                            }
                        } else {
                            D_800BCEC0_scoreBalance -= c;
                            if (D_800BCEC0_scoreBalance < -0x4000) {
                                D_800BCEC0_scoreBalance = -0x4000;
                            }
                        }
                        if (D_800BCE04_gameFlags & 0x10) {
                            Boxing_CountTrainingHit_80110650(g);
                        }
                        q->unk48++;
                        if (q->unk3A2 < 0x14) {
                            q->unk50 -= h * 2;
                            q->unk4C -= g * 2;
                            q->unk32A += h * 16;
                        }
                        if (!(D_800BCE04_gameFlags & 0x200)) {
                            if (q->unk50 < 0) {
                                q->unk50 = 0;
                            }
                            if (q->unk4C < 0) {
                                q->unk4C = 0;
                            }
                        }
                        if (q->unk50 < 0 || q->unk4C < 0) {
                            s32 m;
                            s32 e;
                            s16 an;

                            q->unk328 = 0x226;
                            D_800BCE28_downTimer = 0x226;
                            do { do { do { do { r = g - h; } while (0); } while (0); } while (0); } while (0);
                            t = (u16)q->unk32A;
                            do { do { do { do { do { do { r *= 8; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
                            t += r;
                            t += 0x400;
                            q->unk32A = t;
                            q->unk334 = 0;
                            q->unk32C = t;
                            r = (u16)q->unk32E;
                            q->unk32E = r + 1;
                            t = q->unk32A / 1024 + 0x50;
                            if (i == 0) {
                                D_800BCEC0_scoreBalance += t;
                                if (D_800BCEC0_scoreBalance > 0x4000) {
                                    D_800BCEC0_scoreBalance = 0x4000;
                                }
                            } else {
                                D_800BCEC0_scoreBalance -= t;
                                if (D_800BCEC0_scoreBalance < -0x4000) {
                                    D_800BCEC0_scoreBalance = -0x4000;
                                }
                            }
                            if (q->unk36A * 2 < 0x6000) {
                                q->unk36A = (u16)q->unk36A << 1;
                            } else {
                                q->unk36A = 0x6000;
                            }
                            c = (q->unk32A >> 10) + 8;
                            if (c >= 0x1D) {
                                c = 0x1C;
                            }
                            q->unk33A = (-s->vx * c) / 256;
                            {
                                s32 z = abs(s->vz);
                                q->unk33E = (-z * c) / 256;
                            }
                            q->unk33C = -(c * 1800) / 256;
                            m = Boxing_Atan2_80110B90(s->vx, (s16)abs(s->vz));
                            q->unk362 = m;
                            if (m & 0x800) {
                                m |= 0xF000;
                            } else {
                                m &= 0xFFF;
                            }
                            q->unk368 = (s16)m * c / 2;
                            an = (q->unk362 >> 2) + (s16)((Boxing_Rand_80111D38() & 0x7F) + 0xC0);
                            q->unk342 = q->unk33A * 3 / 4 + D_8012E354_sinTable[an & 0x3FF] / 32;
                            q->unk346 = q->unk33E * 3 / 4 + D_8012E354_sinTable[(an + 0x100) & 0x3FF] / 32;
                            q->unk344 = ((-0xAF0 - (Boxing_Rand_80111D38() & 0x1FF)) * c) / 256;
                            an = (q->unk362 >> 2) - (s16)((Boxing_Rand_80111D38() & 0x7F) + 0xC0);
                            q->unk34A = q->unk33A * 3 / 4 + D_8012E354_sinTable[an & 0x3FF] / 32;
                            q->unk34E = q->unk33E * 3 / 4 + D_8012E354_sinTable[(an + 0x100) & 0x3FF] / 32;
                            q->unk34C = ((-0xAF0 - (Boxing_Rand_80111D38() & 0x1FF)) * c) / 256;
                            q->unk364 = -(c * 4000) / 256;
                            q->unk366 = -(c * 4400) / 256;
                            {
                                s32 rr = (Boxing_Rand_80111D38() & 0x7F) + 0x140;
                                an = (q->unk362 >> 2) - rr;
                            }
                            e = c + 4;
                            q->unk352 = D_8012E354_sinTable[an & 0x3FF] * e / 256;
                            q->unk356 = D_8012E354_sinTable[(an + 0x100) & 0x3FF] * e / 256;
                            q->unk354 = ((-0xAF0 - (Boxing_Rand_80111D38() & 0xFF)) * c) / 256;
                            {
                                s32 rr = (Boxing_Rand_80111D38() & 0x7F) + 0x140;
                                an = (q->unk362 >> 2) + rr;
                            }
                            q->unk35A = D_8012E354_sinTable[an & 0x3FF] * e / 256;
                            q->unk35E = D_8012E354_sinTable[(an + 0x100) & 0x3FF] * e / 256;
                            q->unk35C = ((-0xAF0 - (Boxing_Rand_80111D38() & 0xFF)) * c) / 256;
                            {
                                s32 x1 = g * 2 + 0x400;
                                s32 x2 = g < 0x400 ? (0x400 - g) * 2 + 0x1000 : 0x1000;
                                Boxing_PlaySEPan_801120A0(0xC, x1, x1, x2);
                            }
                        }
                        if (g >= 0x12D) {
                            s16 w = (g - 0x64) >> 4;
                            if (w >= 0x5B) {
                                w = 0x5A;
                            }
                            if (q->unk324 < w) {
                                q->unk324 = (q->unk324 + w) >> 1;
                            }
                        }
                        Boxing_SetVibSmallTimer_80117FB8(p->unk786, h / 64 + 4);
                        Boxing_SetVibSmallTimer_80117FB8(q->unk786, h / 32 + 4);
                        Boxing_SetVibLargeTimer_80117FD0(q->unk786, h / 32 + 8);
                        n = (u8)(g >> 4);
                        if (n < 4) {
                            Boxing_SpawnClashSparks_8010C554((q->seg[0].a.vx + sg->a.vx) / 2, (q->seg[0].a.vy + sg->a.vy) / 2, (q->seg[0].a.vz + sg->a.vz) / 2, &u);
                        } else {
                            Boxing_SpawnHitSparks_8010C88C((q->seg[0].a.vx + sg->a.vx) / 2, (q->seg[0].a.vy + sg->a.vy) / 2, (q->seg[0].a.vz + sg->a.vz) / 2, n, &u);
                        }
                        {
                            s32 x1 = g * 2 + 0x400;
                            s32 x2 = g < 0x400 ? (0x400 - g) * 2 + 0x1000 : 0x1000;
                            Boxing_PlaySEPan_801120A0((Boxing_Rand_80111D38() & 1) | 4, x1, x1, x2);
                        }
                        if (g > 0x400) {
                            Boxing_PlaySEPan_801120A0(6, (g - 0x400) << 2, (g - 0x400) << 2, 0x1000);
                            if (!(D_800BCE04_gameFlags & 0x10)) {
                                f = Boxing_Rand_80111D38() & 0x3FF;
                                f += 0xE00;
                                Boxing_PlaySEPan_801120A0(D_8012CD98_hardHitSEOffsets[Boxing_Rand_80111D38() & 7] + 0x10, ((g - 0x400) << 2) + 0x800, ((g - 0x400) << 2) + 0x800, f);
                            }
                        }
                    }
                    p->unk44[j] = 3;
                } else if (p->unk44[j] != 0) {
                    p->unk44[j]--;
                }
            }
        }
        }
    }

    for (i = 0; i < 2; i++) {
        Plr *p = &D_80146380_boxers[i];
        inc = 0;
        if (!(D_800BCE04_gameFlags & 0x800)) {
            if (D_800BCE04_gameFlags & 0x1C0) {
                c = 0x4000 - p->unk50;
                if (c > 0) {
                    j = c - 0x2800;
                    if (j < 0) {
                        j = 0;
                    }
                    j = (j + 0x300) >> 9;
                    if (j < 6) {
                        j = 6;
                    }
                    if (j > 0x20) {
                        j = 0x20;
                    }
                    goto add;
                }
            } else {
                c = 0x4000 - p->unk50;
                if (c > 0) {
                    j = (((c >> 10) - 0x14) << 6) / (p->unk36C + 0x40);
                    if (j <= 0) {
                        j = 1;
                    }
                    if (j > 0x10) {
                        j = 0x10;
                    }
                add:
                    p->unk50 += j;
                    if (p->unk50 >= 0x4000) {
                        p->unk50 = 0x4000;
                    }
                    inc = j;
                }
            }
            c = p->unk50 - p->unk4C;
            if (c > 0) {
                j = (c >> 7) - 4;
                if (j < 6) {
                    j = 6;
                }
                if (j > 0x20) {
                    j = 0x20;
                }
                p->unk4C += j + inc;
                if (p->unk4C >= p->unk50) {
                    p->unk4C = p->unk50;
                }
            }
            if (p->unk328 != 0) {
                if ((D_800BCE04_gameFlags & 0xF00) == 0x200) {
                    p->unk328--;
                    if (p->unk328 == 0) {
                        D_800BCE2A_downCount = 0x932;
                        D_800BCE04_gameFlags |= 0x4000 << i;
                        p->unk328 = -1;
                        p->unk0 |= 0x10;
                    }
                }
                D_800BCE04_gameFlags |= 0x40 << i;
            } else {
                D_800BCE04_gameFlags &= ~(0x40 << i);
            }
        }
    }
}
