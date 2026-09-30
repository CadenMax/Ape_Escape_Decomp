#include "ctx.h"

extern int abs(int);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4[2];
    u16 unk8;
    u16 padA;
    u16 unkC;
    u16 unkE;
    s16 unk10;
    s16 unk12;
    u8 pad14[4];
    s16 unk18;
    u16 unk1A;
} Cfg;

typedef struct {
    s16 x, y, z, pad;
} P4;

typedef struct {
    u8 pad0[2];
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u16 unk8;
    u8 padA[0xA];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    u8 pad34[0x2BC - 0x34];
    MATRIX unk2BC;
    s16 unk2DC;
    s16 unk2DE;
    s16 unk2E0;
    s16 pad2E2;
    s16 unk2E4;
    s16 unk2E6;
    s16 unk2E8;
    s16 pad2EA;
    P4 unk2EC[2][2];
    u8 pad30C[0x328 - 0x30C];
    s16 unk328;
    u8 pad32A[0x3A0 - 0x32A];
    s16 unk3A0;
    u8 pad3A2[0x770 - 0x3A2];
    s16 unk770[2][2];
    Cfg *unk778;
    s16 unk77C[2];
    u8 pad780[4];
    u16 unk784;
    u8 pad786[0x828 - 0x786];
} Player;

extern Player D_80146380_boxers[];
extern s16 D_8012E354_sinTable[];

extern s32 Boxing_Atan2_80110B90(s16, s16);
extern u16 Boxing_Rand_80111D38(void);
extern s32 Boxing_Hypot_80111B30(s32, s32);
extern void func_8011CB08(MATRIX *, SVECTOR *, SVECTOR *);

void Boxing_CpuControl_80112378(Player *o) {
    SVECTOR v;
    SVECTOR d;
    SVECTOR pad;
    s16 tgt[2];
    SVECTOR a;
    SVECTOR b;
    Player *other;
    Cfg *cfg;
    s16 (*ang)[2];
    s16 s0;
    s16 r;
    s16 s1;
    s16 i;
    s32 *p5;
    s32 *p6;
    s32 *p7;
    s16 t;
    s16 lim;
    s16 ty;
    s32 e;
    s32 eh;
    s32 ea;
    s16 w;
    s16 x0, x1;
    s32 dv;
    s32 q;
    s32 t2;
    s16 h;
    s16 sh;
    s32 tt;

    other = &D_80146380_boxers[(s16)(o->unk3A0 ^ 1)];
    cfg = o->unk778;
    ang = o->unk770;
    if (o->unk328 != 0) {
        r = Boxing_Atan2_80110B90(ang[0][0], ang[0][1]);
        r = (r >> 2) + ((cfg->unk18 + (s16)(cfg->unk1A & Boxing_Rand_80111D38())) * 6) / 5;
        ang[0][0] = D_8012E354_sinTable[r & 0x3FF] >> 4;
        ang[0][1] = D_8012E354_sinTable[(r + 0x100) & 0x3FF] >> 4;
        r = Boxing_Atan2_80110B90(ang[1][0], ang[1][1]);
        r = (r >> 2) + ((cfg->unk18 + (s16)(cfg->unk1A & Boxing_Rand_80111D38())) * 6) / 5;
        ang[1][0] = D_8012E354_sinTable[r & 0x3FF] >> 4;
        ang[1][1] = D_8012E354_sinTable[(r + 0x100) & 0x3FF] >> 4;
        o->unk784 = o->unk778->unkC;
        return;
    }
    s0 = 0;
    s1 = 0;
    for (i = 0; i < 2; i++) {
        P4 *p0 = other->unk2EC[i];
        P4 *p1 = p0 + 1;
        d.vx = p0->x - p1->x;
        d.vy = p0->y - p1->y;
        d.vz = p0->z - p1->z;
        v.vx = p0->x + d.vx * 4 - o->unk2DC;
        v.vy = p0->y + d.vy * 4 - o->unk2DE;
        v.vz = p0->z + d.vz * 4 - o->unk2E0;
        func_8011CB08(&o->unk2BC, &v, &d);
        if (d.vz < 0x80) {
            e = d.vx - ((o->unk14 + o->unk1C + (o->unk24 + o->unk2C) * 4) / 2 >> 8);
            ea = abs(e);
            w = ea;
            if (w < 0x100) {
                w = 0x100 - (w >> 2);
                t = w;
                /* Keep the original scheduling boundary for this sum. */
                do {
                    s0 += w;
                } while (0);
                if (e >= 0) {
                    t = -w;
                }
                s1 += (t * s0) / 32;
            }
        }
    }
    if (s0 > 0x40) {
        t = (s0 >> 1) + 0x20;
        if (t > 0x40) {
            t = 0x40;
        }
        if (s1 < 0) {
            t = -t;
        }
        tgt[0] = tgt[1] = t;
        if (!(o->unk784 & 0x2000)) {
            t = (s0 - 0xD0) >> 1;
            if (t < 0) {
                t = 0;
            }
            lim = 0x40 - cfg->unk8;
            if (t >= lim) {
                t = lim;
            }
        } else {
            t = (D_8012E354_sinTable[((o->unk784 & 0xFFF) * 6) & 0x3FE] >> 6) - 8;
        }
        ty = -cfg->unk8 - t;
    } else {
        tgt[0] = -0x10;
        tgt[1] = 0x10;
        ty = -cfg->unk8;
    }
    for (i = 0; i < 2; i++) {
        if (o->unk77C[i] == 0) {
            u16 k = cfg->unk2;
            t = (tgt[i] - ang[i][0]) >> cfg->unk2;
            if (t != 0) {
                ang[i][0] += t;
            } else {
                ang[i][0] = tgt[i];
            }
            t = (ty - ang[i][1]) >> k;
            if (t != 0) {
                ang[i][1] += t;
            } else {
                ang[i][1] = ty;
            }
        }
    }
    i = o->unk784;
    if (i != 0) {
        o->unk784 = i - 1;
        if ((o->unk784 & 0xFFF) == 0) {
            if (i & 0x8000) {
                o->unk784 = o->unk778->unkC;
            } else {
                o->unk784 = o->unk778->unkE;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            p5 = &o->unk18;
            p6 = &o->unk28;
            p7 = &o->unk20;
        } else {
            p5 = &o->unk20;
            p6 = &o->unk30;
            p7 = &o->unk18;
        }
        if (o->unk77C[i] != 0) {
            t2 = 0x1C - (i << 6);
            do {
                t = t2;
            } while (0);
            o->unk77C[i] -= 0x10;
            sh = 0xA;
            if (o->unk3A0 != 0) {
                t = -t2;
                sh = -0xA;
            }
            /* The zero term preserves t2's reference for register allocation. */
            s1 = o->unk8 + Boxing_Atan2_80110B90(
                t + ((u32)(u16)t2 >> 16) + (other->unk2DC - o->unk2DC),
                sh + (other->unk2E0 - o->unk2E0));
            if (s1 & 0x800) {
                s1 |= 0xF000;
            } else {
                s1 &= 0xFFF;
            }
            if (o->unk77C[i] < 0x140) {
                if (*p6 > 0x1000 && *p5 > 0x4000 && o->unk77C[i] < 0x30) {
                    o->unk77C[i] = 0x30;
                }
                t = (Boxing_Hypot_80111B30(other->unk2DC - o->unk2EC[i][0].x, other->unk2E0 - o->unk2EC[i][0].z) - 0x50) >> 4;
                if (t < 0) {
                    t = 0;
                }
                t = (t * 5) / 6;
                dv = (-(other->unk14 + other->unk1C) + (o->unk14 + o->unk1C)) / 32;
                if (dv >= 0) {
                    dv -= 0x200;
                    if (dv < 0) {
                        dv = 0;
                    }
                } else {
                    dv += 0x200;
                    if (dv > 0) {
                        dv = 0;
                    }
                }
                q = (other->unk24 + other->unk2C + t * dv) * t / 512;
                s1 = (s1 * 6 - (s16)q * 8) >> 5;
                x0 = D_8012E354_sinTable[s1 & 0x3FF] >> 4;
                x1 = D_8012E354_sinTable[(s1 + 0x100) & 0x3FF] >> 4;
            } else {
                if ((s16)(*p5 + *p6 * 4) < -0x2000 || *p5 < -0x3000) {
                    a.vx = other->unk2DC - other->unk2;
                    a.vy = other->unk2DE - other->unk4;
                    a.vz = other->unk2E0 - other->unk6;
                    func_8011CB08(&other->unk2BC, &a, &a);
                    b.vx = other->unk2DC - other->unk2E4;
                    b.vy = other->unk2DE - other->unk2E6;
                    b.vz = other->unk2E0 - other->unk2E8;
                    func_8011CB08(&other->unk2BC, &b, &b);
                    /* Keep the full result for multiplication, but compare
                     * its signed low halfword, as the original code does. */
                    eh = (a.vz * 6) / 16 - (u16)b.vz;
                    h = eh;
                    if (h < 2) {
                        t = eh * 2;
                        if (t < -0x40) {
                            t = -0x40;
                        }
                        if (t >= 0) {
                            t = 0;
                        }
                    } else {
                        t = eh * 8;
                        if (t > 8) {
                            t = 8;
                        }
                    }
                    if (i == 0) {
                        t >>= 1;
                    }
                    o->unk77C[i] += t;
                    if (o->unk77C[i] > 0x240) {
                        o->unk77C[i] = 0x240;
                    }
                } else {
                    o->unk77C[i] += 8;
                    if (o->unk77C[i] > 0x240) {
                        o->unk77C[i] = 0x240;
                    }
                }
                if (*p5 < -0x3000 && *p6 > 0x1000) {
                    o->unk77C[i] = 0x140;
                }
                t = 0x14 - (0x240 - o->unk77C[i]) / 32;
                if (t < 8) {
                    t = 8;
                }
                t = (t * 5) / 6;
                dv = (-(other->unk14 + other->unk1C) + (o->unk14 + o->unk1C)) / 32;
                if (dv >= 0) {
                    dv -= 0x200;
                    if (dv < 0) {
                        dv = 0;
                    }
                } else {
                    dv += 0x200;
                    if (dv > 0) {
                        dv = 0;
                    }
                }
                q = (other->unk24 + other->unk2C + t * dv) * t / 512;
                s1 = (s1 * 6 - (s16)q * 8) >> 5;
                if (i == 0) {
                    if (s1 < 0) {
                        s1 >>= 1;
                    }
                    if (s1 > 0x80) {
                        s1 = (u32)(s1 + 0x80) >> 1;
                    }
                } else {
                    if (s1 > 0) {
                        s1 >>= 1;
                    }
                    if (s1 < -0x80) {
                        s1 = (u32)(s1 - 0x80) >> 1;
                    }
                }
                x0 = -D_8012E354_sinTable[s1 & 0x3FF] >> 4;
                x1 = -D_8012E354_sinTable[(s1 + 0x100) & 0x3FF] >> 4;
            }
            sh = cfg->unk0;
            if (sh != 0) {
                t = (x0 - ang[i][0]) >> cfg->unk0;
                if (t != 0) {
                    ang[i][0] += t;
                } else {
                    ang[i][0] = x0;
                }
                t = (x1 - ang[i][1]) >> sh;
                if (t != 0) {
                    ang[i][1] += t;
                } else {
                    ang[i][1] = x1;
                }
            } else {
                ang[i][0] = x0;
                ang[i][1] = x1;
            }
            if (o->unk77C[i] <= 0) {
                if ((Boxing_Rand_80111D38() & 0x1FF) < cfg->unk10) {
                    o->unk77C[i] = 0x240;
                } else {
                    o->unk77C[i] = 0;
                }
            }
            tt = o->unk77C[i];
            if (i != 0) {
                if (tt < 0x61) {
                    goto random_test;
                } else {
                    continue;
                }
            } else if (tt > 0) {
                continue;
            }
random_test:
            if ((Boxing_Rand_80111D38() & 0x1FF) < cfg->unk12 && o->unk77C[i ^ 1] == 0) {
                o->unk77C[i ^ 1] = 0x240;
            }
        } else if (!(o->unk784 & 0x4000)) {
            h = *(s16 *)((i << 1) + (s32)cfg + 4);
            if (*p7 > 0x1000) {
                h -= (h * (*p7 - 0x1000)) >> 14;
            }
            if (h > 0x100) {
                h = 0x100;
            }
            if ((Boxing_Rand_80111D38() & 0x1FF) < h) {
                o->unk77C[i] = 0x240;
            }
        }
    }
}
