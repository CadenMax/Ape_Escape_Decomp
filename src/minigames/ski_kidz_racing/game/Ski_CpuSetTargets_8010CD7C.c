// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_801404A4_courseNodeTotal
#include "ctx.h"
#include "skiracer.h"
#include "ski.h"

// Declared as `u16 D_801404A4_courseNodeTotal __attribute__((section(".data")))` (ski.h declares `u16
// D_801404A4_courseNodeTotal`): the shipped code in this file needs it.
extern u16 D_801404A4_courseNodeTotal __attribute__((section(".data")));

typedef struct {
    s16 v[10];
} Tbl10;

typedef struct {
    s32 v[8];
} Quad;

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
Tbl10 D_8010000C_cpuLookahead = { { 550, 600, 650, 700, 850, 520, 500, 600, 550, 520 } };

void Ski_CpuSetTargets_8010CD7C(SkiRacer *k, s16 type) {
    Quad q[4];
    Tbl10 tbl;
    s32 px;
    s32 pz;
    s32 sz;
    s32 sx;
    s32 r;
    s32 r2;
    s32 spd;
    s32 ex;
    s32 ez;
    s16 ang;
    s32 turn;
    s16 d;
    s32 v;
    s16 t;
    SkiCourseNode *n1;
    SkiCourseNode *n0;
    SkiCourseNode *m1;
    SkiCourseNode *m0;
    s16 cx0;
    s16 cz0;
    s16 cx1;
    s16 cz1;
    s16 len;
    s16 dist;
    s32 x2;
    s32 z2;
    s32 ww;
    s32 wd;
    s32 ex0;
    s16 ez0;
    s16 cxm;
    s16 czm;
    s16 l;
    s16 l2;
    s16 ang2;
    u16 da;
    s16 ra;
    s16 rs;
    s16 m;
    s32 l3;
    s32 nx;
    s16 an;
    s16 f0;
    s16 f1;
    s16 i;
    s16 best;
    s32 c1;
    s16 side;
    s16 pw;
    s16 st;
    s16 steer;
    s16 spdv;
    s16 lim;
    s16 amt;
    s16 ex1;
    s16 sn;

    ang = k->heading >> 6;
    px = k->x >> 10;
    pz = k->z >> 10;
    spd = Ski_Dist2D_8011EDE0(k->velX >> 4, k->velZ >> 4);
    // The do/while(0) blocks below only raise flow's loop-depth ref weights for the
    // register allocator: they order global-alloc so k stays caller-saved in $t4 and
    // n0/n1/ww/wd/x2/z2 land in the target's $s0-$s5, and they keep the type branch
    // and the Ski_CalcTurnPath call block at depth 0 so local-alloc picks the same regs.
    do {
        if (spd > 0x1000) {
            spd = 0x1000;
        }

        d = -Ski_Atan2_8011DD7C(k->velX >> 4, k->velZ >> 4) + 0x800;
        turn = k->lateralVel >> 4;
        if (turn < 0) {
            turn = -turn;
        }

        d -= ang;
        // len doubles as the wrapped heading delta before its node-distance use
        // (the shared pseudo is what puts the delta in $a1)
        if (d & 0x800) {
            len = d | 0xF000;
        } else {
            len = d & 0xFFF;
        }

        ang += len * turn * 3 / 2048;
        r = (spd >> 5) + 100;
        if (r > 0x400) {
            r = 0x400;
        }

        sz = D_8013906C_sinTable[(ang >> 2) & 0x3FF] * r / 1024;
        sx = D_8013906C_sinTable[((ang >> 2) + 0x100) & 0x3FF] * r / 1024;
        n1 = &D_801404A8_courseNodes[k->cpuNode];
        n0 = &D_801404A8_courseNodes[n1->next];
        cx0 = n0->x + (n0->w >> 1);
        cz0 = n0->z + (n0->d >> 1);
        cx1 = n1->x + (n1->w >> 1);
        cz1 = n1->z + (n1->d >> 1);
        len = Ski_Dist2D_8011EDE0(cx0 - cx1, cz0 - cz1);
        if (len <= 0) {
            len = 1;
        }

        v = ((px - cx1) * (cx0 - cx1) + (pz - cz1) * (cz0 - cz1)) / len;
        tbl = D_8010000C_cpuLookahead;
        dist = D_80140458_cpuLookaheadBonus + (tbl.v[type] + v + (spd >> 2));

        for (;;) {
            s16 ox;
            s16 oz;
            dist -= len;
            if (dist <= 0) {
                break;
            }

            // nine one-pass loops: flow weights every ref by loop depth, and n1 needs
            // 32 weighted refs to outrank the dz/cz1 temps for $s1 in global-alloc
            do { do { do { do { do { do { do { do { do {
                n1 = n0;
            } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);

            ox = cx0;
            n0 = &D_801404A8_courseNodes[n0->next];
            cx0 = n0->x + (n0->w >> 1);
            // oz saved late: its short local life ranks it above ox for $v1
            oz = cz0;
            cz0 = n0->z + (n0->d >> 1);
            len = Ski_Dist2D_8011EDE0(cx0 - ox, cz0 - oz);
            if (len <= 0) {
                len = 1;
            }
        }

        dist += len;
        x2 = n1->x + (n0->x - n1->x) * dist / len;
        z2 = n1->z + (n0->z - n1->z) * dist / len;
        ww = n1->w + (n0->w - n1->w) * dist / len;
        wd = n1->d + (n0->d - n1->d) * dist / len;

        if (spd < 0x600) {
            // ex0 is an s32 temp shared with the z normal below (nz): one pseudo for both
            // is what makes it global, so it takes $s7 by evicting the call block's locals
            ex0 = (s16)((n0->x + n0->w / 2) - (n1->x + n1->w / 2));
            ez0 = (n0->z + n0->d / 2) - (n1->z + n1->d / 2);
            cxm = x2 + ww / 2;
            czm = z2 + wd / 2;
            l = Ski_Dist2D_8011EDE0(ex0, ez0);
            if (l == 0) {
                l = 1;
            }

            l2 = Ski_Dist2D_8011EDE0(ww, wd);
            ex1 = ex0 * l2 / l;
            ez0 = ez0 * l2 / l;
            ww += (ex1 - ww) * (0x800 - spd) / 2048;
            wd += (ez0 - wd) * (0x800 - spd) / 2048;
            x2 = cxm - ww / 2;
            z2 = czm - ww / 2;
        }
    } while (0);

    if (type < 5 || (type >= 7 && type != 9)) {
        ang2 = -Ski_Atan2_8011DD7C(x2 - px, z2 - pz) + 0x800;
        da = -Ski_Atan2_8011DD7C(x2 + ww - px, z2 + wd - pz) + 0x800 - ang2;
        ra = da & 0xFFF;
        m = (ang - ang2) & 0xFFF;

        if (da & 0x800) {
            ra = (da & 0xFFF) ^ 0xFFF;
            m = ((ang - ang2) & 0xFFF) ^ 0xFFF;
        }

        if (ra == 0) {
            ra = 1;
        }

        rs = ra;
        m = (m + rs * 3 / 2) & 0xFFF;
        if (m >= rs * 4) {
            m = ((m - (rs >> 1)) & 0x800) ? 0 : rs * 4;
        }

        // no c1/c2 variables here: branch-local quotients let local-alloc put them in $a0/$v0
        ex = x2 + ww * m / (ra * 4);
        ez = z2 + wd * m / (ra * 4);
    } else {
        ang2 = -Ski_Atan2_8011DD7C(x2 - px, z2 - pz) + 0x800;
        da = -Ski_Atan2_8011DD7C(x2 + ww - px, z2 + wd - pz) + 0x800 - ang2;
        ra = da & 0xFFF;
        m = (ang - ang2) & 0xFFF;

        if (da & 0x800) {
            ra = (da & 0xFFF) ^ 0xFFF;
            m = ((ang - ang2) & 0xFFF) ^ 0xFFF;
        }

        if (ra == 0) {
            ra = 1;
        }

        rs = ra;
        m = (m + rs * 2) & 0xFFF;
        if (m >= rs) {
            m = ((m - (rs >> 1)) & 0x800) ? 0 : rs * 2;
        }

        ex = x2 + ww * m / (ra * 2);
        ez = z2 + wd * m / (ra * 2);
    }

    // lifts nx above k so nx, not k, takes $fp
    do {
        nx = -ww;
        l3 = Ski_Dist2D_8011EDE0(wd, nx);
        if (l3 == 0) {
            l3 = 1;
        }
    } while (0);

    an = -Ski_Atan2_8011DD7C(wd, nx);
    nx = nx * r / l3;
    // z normal in ex0 (see above); the separate copy mirrors nx and adds the weighted
    // refs ex0 needs to be allocated ahead of the n1->w temp
    ex0 = wd;
    ex0 = ex0 * r / l3;
    r2 = (r >> 1) + 200;
    f0 = ((ang + 0x400) & 0xFFF) + 0x8000;
    f1 = ((an + 0xC00) & 0xFFF) + 0x8000;
    Ski_CalcTurnPath_8010CA04(px + sx, pz + sz, r, ex - nx, ez + ex0, r2, f0, f1, (s32 *)&q[0]);
    Ski_CalcTurnPath_8010CA04(px + sx, pz - sz, r, ex - nx, ez + ex0, r2, (s16)((ang - 0x400) & 0xFFF), f1, (s32 *)&q[1]);
    Ski_CalcTurnPath_8010CA04(px - sx, pz + sz, r, ex + nx, ez - ex0, r2, f0, (s16)((an + 0x400) & 0xFFF), (s32 *)&q[2]);
    Ski_CalcTurnPath_8010CA04(px + sx, pz - sz, r, ex + nx, ez - ex0, r2, (s16)((ang - 0x400) & 0xFFF), (s16)((an + 0x400) & 0xFFF), (s32 *)&q[3]);
    best = 0;
    // turn reused as the running minimum (shares $v1 with it)
    turn = q[0].v[0];

    for (i = 1; i < 4; i++) {
        if (q[i].v[0] < turn) {
            turn = q[i].v[0];
            best = i;
        }
    }

    c1 = (q[best].v[1] << 8) / (r + 1000);
    // f0 reused as an s16 temp (an s16 quotient is what the scheduler needs here)
    f0 = (q[best].v[2] << 8) / (r2 + 1000);
    pw = c1;

    if (q[best].v[3] < spd) {
        if (best == 0 || best == 3) {
            pw = c1 + f0 * (spd - q[best].v[3]) / (spd * 2 + 1);
        } else {
            pw = c1 - f0 * (spd - q[best].v[3]) / (spd * 2 + 1);
        }
    }

    side = -pw;

    if (!(best & 1)) {
        side = pw;
    }

    st = side;
    // extra k refs (k must outrank the w/d temps to get $t4)
    do {
        if ((side ^ k->lateralVel) >= 0) {
            if (k->lateralVel > 0x800) {
                side += (k->lateralVel - 0x800) / 1024;
            }

            if (k->lateralVel < -0x800) {
                side += (k->lateralVel + 0x800) / 1024;
            }
        }
    } while (0);

    switch (type) {
    default:
        steer = st * 7 / 4;

        if (type == 8) {
            spdv = (pw - 0x30) * 3 + 0x110;
        } else {
            spdv = (pw - 0x30) * 3 + 0x40;
        }

        if (spdv < 0x40) {
            spdv = 0x40;
        }

        do {
            spdv += D_8013906C_sinTable[k->wobblePhase & 0x3FF] >> 6;
        } while (0);

        do {
            if (steer > 0xB0) {
                steer = 0xB0;
            }

            if (steer < -0xB0) {
                steer = -0xB0;
            }

            k->angleTarget0 = k->angleTarget1 = steer;

            if (spdv < 0x180) {
                k->skiSpreadTarget = spdv;
            } else {
                k->skiSpreadTarget = 0x180;
            }

            if (spdv >= 0x40) {
                k->angleTarget0 += (spdv - 0x40) >> 4;
                k->angleTarget1 -= (spdv - 0x40) >> 4;
            }
        } while (0);
        break;

    case 5:
    case 9:
        steer = st * 6 / 4;

        if (type == 9) {
            spdv = (pw - 0x20) * 3 + 0x110;
        } else {
            spdv = (pw - 0x30) * 3 + 0x40;
        }

        if (spdv < 0x40) {
            spdv = 0x40;
        }

        do {
            spdv += D_8013906C_sinTable[k->wobblePhase & 0x3FF] >> 6;
        } while (0);

        do {
            if (steer > 0xB0) {
                steer = 0xB0;
            }

            if (steer < -0xB0) {
                steer = -0xB0;
            }

            k->angleTarget0 = k->angleTarget1 = steer;

            if (spdv < 0x180) {
                k->skiSpreadTarget = spdv;
            } else {
                k->skiSpreadTarget = 0x180;
            }

            if (spdv >= 0x30) {
                k->angleTarget0 += (spdv - 0x30) >> 4;
                k->angleTarget1 -= (spdv - 0x30) >> 4;
            }
        } while (0);
        break;
    case 1:
    case 7:
        if (st > 0x50) {
            steer = (st - 0x50) * 10 / 4 + 0xA0;
        } else if (st < -0x50) {
            steer = (st + 0x50) * 10 / 4 - 0xA0;
        } else {
            steer = st * 2;
        }

        if (type == 7) {
            spdv = (pw - 0x60) * 3 + 0x80;
        } else {
            spdv = (pw - 0x40) * 3 + 0x50;
        }

        if (spdv < 0x50) {
            spdv = 0x50;
        }

        do {
            spdv += D_8013906C_sinTable[k->wobblePhase & 0x3FF] >> 7;
        } while (0);

        do {
            if (steer > 0xB0) {
                steer = 0xB0;
            }

            if (steer < -0xB0) {
                steer = -0xB0;
            }

            k->angleTarget0 = k->angleTarget1 = steer;

            if (spdv < 0x180) {
                k->skiSpreadTarget = spdv;
            } else {
                k->skiSpreadTarget = 0x180;
            }

            if (spdv >= 0x40) {
                k->angleTarget0 += (spdv - 0x40) >> 4;
                k->angleTarget1 -= (spdv - 0x40) >> 4;
            }
        } while (0);
        break;
    case 6:
        if (st > 0x20) {
            steer = (st - 0x20) * 10 / 4 + 0x38;
        } else if (st < -0x20) {
            steer = (st + 0x20) * 10 / 4 - 0x38;
        } else {
            steer = st * 7 / 4;
        }

        spdv = (pw - 0x30) * 3 + 0x50;
        if (spdv < 0x50) {
            spdv = 0x50;
        }

        do {
            spdv += D_8013906C_sinTable[k->wobblePhase & 0x3FF] >> 7;
        } while (0);

        do {
            if (steer > 0xB0) {
                steer = 0xB0;
            }

            if (steer < -0xB0) {
                steer = -0xB0;
            }

            k->angleTarget0 = k->angleTarget1 = steer;

            if (spdv < 0x180) {
                k->skiSpreadTarget = spdv;
            } else {
                k->skiSpreadTarget = 0x180;
            }

            if (spdv >= 0x40) {
                k->angleTarget0 += (spdv - 0x40) >> 4;
                k->angleTarget1 -= (spdv - 0x40) >> 4;
            }
        } while (0);
        break;
    case 2:
        if (st > 0x50) {
            steer = st * 4 - 0xA0;
        } else if (st < -0x50) {
            steer = st * 4 + 0xA0;
        } else {
            steer = st * 2;
        }

        spdv = (pw - 0x24) * 13 / 4 + 0x10;
        if (spdv < 0x10) {
            spdv = 0x10;
        }

        do {
            if (steer > 0xB0) {
                steer = 0xB0;
            }

            if (steer < -0xB0) {
                steer = -0xB0;
            }

            k->angleTarget0 = k->angleTarget1 = steer;

            if (spdv < 0x180) {
                k->skiSpreadTarget = spdv;
            } else {
                k->skiSpreadTarget = 0x180;
            }

            if (spdv >= 0x40) {
                k->angleTarget0 += (spdv - 0x40) >> 4;
                k->angleTarget1 -= (spdv - 0x40) >> 4;
            }
        } while (0);
        break;
    case 3:
        if (st > 0x38) {
            steer = (st - 0x38) * 5 + 0x70;
        } else if (st < -0x38) {
            steer = (st + 0x38) * 5 - 0x70;
        } else {
            steer = st * 2;
        }

        spdv = (pw - 0x24) * 14 / 4 + 0x10;
        if (spdv < 0x10) {
            spdv = 0x10;
        }

        do {
            if (steer > 0xB0) {
                steer = 0xB0;
            }

            if (steer < -0xB0) {
                steer = -0xB0;
            }

            k->angleTarget0 = k->angleTarget1 = steer;

            if (spdv < 0x180) {
                k->skiSpreadTarget = spdv;
            } else {
                k->skiSpreadTarget = 0x180;
            }

            if (spdv >= 0x40) {
                k->angleTarget0 += (spdv - 0x40) >> 4;
                k->angleTarget1 -= (spdv - 0x40) >> 4;
            }
        } while (0);
        break;
    case 4:
        if (spd > 0x900) {
            spdv = (pw - 0x28) * (0x2000 - (spd >> 2)) / 2048 + 0x10;

            if (st > 0x48) {
                steer = (st - 0x48) * 5 + 0xA0;
            } else if (st < -0x48) {
                steer = (st + 0x48) * 5 - 0xA0;
            } else {
                steer = st * 2;
            }
        } else {
            spdv = (pw - 0x24) * 13 / 4 + 0x10;

            if (st > 0x48) {
                steer = (st - 0x4C) * 3 + 0xA0;
            } else if (st < -0x48) {
                steer = (st + 0x4C) * 3 - 0xA0;
            } else {
                steer = st * 2;
            }
        }

        if (spdv < 0x10) {
            spdv = 0x10;
        }

        if (steer > 0xB0) {
            steer = 0xB0;
        }

        if (steer < -0xB0) {
            steer = -0xB0;
        }

        k->angleTarget0 = k->angleTarget1 = steer;

        if (spdv < 0x180) {
            k->skiSpreadTarget = spdv;
        } else {
            k->skiSpreadTarget = 0x180;
        }

        if (spdv >= 0x20) {
            k->angleTarget0 += (spdv - 0x20) >> 3;
            k->angleTarget1 -= (spdv - 0x20) >> 3;
        }
        break;    }

    do {
        if (spdv > 0x80) {
            amt = (spdv - 0x80) * 2;
            if (amt > 0x80) {
                amt = 0x80;
            }

            if (side >= 0) {
                k->angleTarget0 += amt;
            } else {
                k->angleTarget1 -= amt;
            }
        }

        if (k->angleTarget0 > 0xC0) {
            k->angleTarget0 = 0xC0;
        }

        if (k->angleTarget1 < -0xC0) {
            k->angleTarget1 = -0xC0;
        }
    } while (0);

    switch (type) {
    default:
        k->pushBoost = 0;
        lim = 0x38;

        if (type == 8) {
            lim = 0x34;
        }

        amt = 0;

        if (pw > 0x38) {
            amt = (pw - 0x38) * 5 / 4;
            if (amt > lim) {
                amt = lim;
            }
        }
        break;

    case 5:
    case 9:
        k->pushBoost = 0;

        if (type == 9) {
            lim = (D_8013906C_sinTable[k->wobblePhase & 0x3FF] >> 6) + 0x34;
        } else {
            lim = (D_8013906C_sinTable[k->wobblePhase & 0x3FF] >> 7) + 0x38;
        }

        amt = 0;

        if (pw > 0x50) {
            amt = (pw - 0x50) * 6 / 4;
            if (amt > lim) {
                amt = lim;
            }
        }
        break;
    case 1:
    case 7:
        k->pushBoost = 0;
        lim = 0x3C;

        if (type == 7) {
            lim = 0x30;
        }

        amt = 0;

        if (pw > 0x28) {
            amt = (pw - 0x28) * 5 / 4;
            if (amt > lim) {
                amt = lim;
            }
        }
        break;
    case 6:
        k->pushBoost = 0;
        lim = (D_8013906C_sinTable[(k->wobblePhase >> 1) & 0x3FF] >> 7) + 0x3C;

        if (pw > 0x40) {
            amt = pw - 0x40;
            if (amt > lim) {
                amt = lim;
            }
        } else {
            amt = 0;
        }
        break;
    case 2:
        k->pushBoost = 0;
    case 4:
        lim = 0x40;

        if (pw > 0x20) {
            amt = (pw - 0x20) * 6 / 4;
            if (amt > lim) {
                amt = lim;
            }
        } else {
            amt = 0;
        }
        break;
    case 3:
        k->pushBoost = 0;
        lim = 0x44;

        if (pw > 0x20) {
            amt = (pw - 0x20) * 7 / 4;
            if (amt > lim) {
                amt = lim;
            }
        } else {
            amt = 0;
        }
        break;    }

    if (side >= 0) {
        k->cpuPush0 = lim - amt;
        k->cpuPush1 = lim;
    } else {
        k->cpuPush0 = lim;
        k->cpuPush1 = lim - amt;
    }

    m1 = &D_801404A8_courseNodes[k->cpuNode];
    m0 = &D_801404A8_courseNodes[m1->next];
    t = ang >> 2;
    // cz0 reused for the cosine: the extra refs let cz0 outrank cx0 for $s6
    sn = D_8013906C_sinTable[t & 0x3FF];
    cz0 = D_8013906C_sinTable[(t + 0x100) & 0x3FF];
    if ((m0->x + (m0->w >> 1) - px) * sn + (m0->z + (m0->d >> 1) - pz) * cz0 < 0) {
        if ((px - m0->x) * m0->d - (pz - m0->z) * m0->w >= 0) {
            k->cpuNode = m1->next;
            m1 = m0;
        }
    } else if (!(D_801403F8_raceFlags & SKI_RACE_TIME_TRIAL) && k->lap >= D_8014050C_courseLaps) {
        k->cpuPush0 = k->cpuPush1 = 0;
    }

    if (m1->flags != 0 && (m1->flags & SKI_NODE_KIND_MASK) == SKI_NODE_LINK && (k->flags & SKI_RACER_ON_GROUND) &&
        k->wallHitTimer != 0) {
        k->cpuNode = m1->flags & SKI_NODE_INDEX_MASK;
    }

    do {
        if (!(D_801403F8_raceFlags & SKI_RACE_TIME_TRIAL) && k->lap >= D_8014050C_courseLaps) {
            k->cpuNode = D_801404A4_courseNodeTotal - 2;
        }
    } while (0);
}
