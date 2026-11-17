// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_Boxing_Atan2_80110B90
#define DECLARES_Boxing_CountTrainingHit_80110650
#define DECLARES_Boxing_SetVibLargeTimer_80117FD0
#define DECLARES_Boxing_SetVibSmallTimer_80117FB8
#define DECLARES_D_80135D6C_leftStickX
#define DECLARES_D_80135D70_leftStickY
#define DECLARES_D_80135D74_rightStickX
#define DECLARES_D_80135D78_rightStickY
#include "ctx.h"
#include "boxer.h"
#include "boxing.h"
#include "libgte.h"

// Declared as returning s32 and taking x and y as s32 (the definition returns s16 and takes them as s16): the shipped
// code in this file needs it.
s32 Boxing_Atan2_80110B90(s32 x, s32 y);

// Declared as taking gauge as s32 (the definition takes s16): the shipped code in this file needs it.
void Boxing_CountTrainingHit_80110650(s32 gauge);

// Declared as taking val as s32 (the definition takes s16): the shipped code in this file needs it.
void Boxing_SetVibLargeTimer_80117FD0(s32 idx, s32 val);

// Declared as taking val as s32 (the definition takes s16): the shipped code in this file needs it.
void Boxing_SetVibSmallTimer_80117FB8(s32 idx, s32 val);

// Declared as `s16 D_80135D6C_leftStickX[2]` (boxing.h declares `s16 D_80135D6C_leftStickX`): the shipped code in this
// file needs it.
s16 D_80135D6C_leftStickX[2] = { 0 }; // [1] is D_80135D6E_leftStickXP2

// Declared as `s16 D_80135D70_leftStickY[2]` (boxing.h declares `s16 D_80135D70_leftStickY`): the shipped code in this
// file needs it.
s16 D_80135D70_leftStickY[2] = { 0 }; // [1] is D_80135D72_leftStickYP2

// Declared as `s16 D_80135D74_rightStickX[2]` (boxing.h declares `s16 D_80135D74_rightStickX`): the shipped code in
// this file needs it.
s16 D_80135D74_rightStickX[2] = { 0 }; // [1] is D_80135D76_rightStickXP2

// Declared as `s16 D_80135D78_rightStickY[2]` (boxing.h declares `s16 D_80135D78_rightStickY`): the shipped code in
// this file needs it.
s16 D_80135D78_rightStickY[2] = { 0 }; // [1] is D_80135D7A_rightStickYP2

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern Boxer D_80146BA8_boxer2;
u16 D_8012CD78_downCountSEOffsets[] = { 0, 0, 0, 1, 1, 2, 2, 2 };
u16 D_8012CD88_clashSEOffsets[] = { 0, 0, 0, 1, 1, 1, 2, 2 };
u16 D_8012CD98_hardHitSEOffsets[] = { 0, 0, 0, 1, 1, 1, 2, 2 };

#define abs(x) ((x) < 0 ? -(x) : (x))

void Boxing_UpdateBoxers_80108668(void) {
    SVECTOR d;
    SVECTOR r;
    SVECTOR v;
    SVECTOR w;
    SVECTOR u;
    SVECTOR x;
    SVECTOR *a;
    SVECTOR *b;
    s16 i;
    s16 j;
    s32 dd;
    s16 n;
    s32 m;
    s32 g;
    s32 inc;
    s16 c;
    s16 idx;

    if (D_80135DB8_getUpInputLock != 0) {
        D_80135DB8_getUpInputLock--;
    }

    {
    Boxer *p0 = &D_80146380_boxers[0];

    if (D_80135D0A_playerFlags & 0x4000) {
        s32 k0, k1, k2, k3;
        idx = p0->padPort;
        k0 = (D_8012E354_sinTable[0x120] * D_80135D6C_leftStickX[idx] + D_8012E354_sinTable[0x20] * D_80135D70_leftStickY[idx]) / 1024;
        k1 = (D_8012E354_sinTable[0x120] * D_80135D70_leftStickY[idx] - D_8012E354_sinTable[0x20] * D_80135D6C_leftStickX[idx]) / 1024;
        k2 = (D_8012E354_sinTable[0xE0] * D_80135D74_rightStickX[idx] + D_8012E354_sinTable[0x3E0] * D_80135D78_rightStickY[idx]) / 1024;
        k3 = (D_8012E354_sinTable[0xE0] * D_80135D78_rightStickY[idx] - D_8012E354_sinTable[0x3E0] * D_80135D74_rightStickX[idx]) / 1024;
        p0->stick[0] = k0;
        p0->stick[1] = -k1;
        p0->stick[2] = k2;
        p0->stick[3] = -k3;
    } else {
        Boxing_CpuControl_80112378(p0);
    }

    Boxing_UpdateBoxer_80108468(p0);
    }

    {
    Boxer *p1 = &D_80146BA8_boxer2;

    if (D_80135D0A_playerFlags & 0x8000) {
        s32 k0, k1, k2, k3;
        k0 = (D_8012E354_sinTable[0x120] * D_80135D6C_leftStickX[1] + D_8012E354_sinTable[0x20] * D_80135D70_leftStickY[1]) / 1024;
        k1 = (D_8012E354_sinTable[0x120] * D_80135D70_leftStickY[1] - D_8012E354_sinTable[0x20] * D_80135D6C_leftStickX[1]) / 1024;
        k2 = (D_8012E354_sinTable[0xE0] * D_80135D74_rightStickX[1] + D_8012E354_sinTable[0x3E0] * D_80135D78_rightStickY[1]) / 1024;
        k3 = (D_8012E354_sinTable[0xE0] * D_80135D78_rightStickY[1] - D_8012E354_sinTable[0x3E0] * D_80135D74_rightStickX[1]) / 1024;
        p1->stick[0] = k0;
        p1->stick[1] = -k1;
        p1->stick[2] = k2;
        p1->stick[3] = -k3;
    } else {
        Boxing_CpuControl_80112378(p1);
    }

    Boxing_UpdateBoxer_80108468(p1);
    }

    if (D_80135D2E_downCount != 0) {
        D_80135D2E_downCount--;
        if ((D_80135D2E_downCount & 0xFF) == 0) {
            D_80135D2E_downCount = 0;
        }
    }

    if (D_80135D08_gameFlags & (BOXING_GAME_BOXER0_DOWN | BOXING_GAME_BOXER1_DOWN)) {
        if (D_80135D2C_downTimer != 0) {
            D_80135D2C_downTimer--;
        }
    } else {
        D_80135D2E_downCount = 0;
        D_80135D2C_downTimer = 0;
    }

    if ((D_80135D08_gameFlags & 0xD20) == BOXING_GAME_DOWN_COUNT) {
        c = D_80135D2C_downTimer;
        if (c >= 0) {
            if (c < 0x1C2) {
                if ((c % 50) == 0x31) {
                    m = (Boxing_Rand_80111D38() & 0x1FF) + 0xB00;
                    Boxing_PlaySEPan_801120A0(D_8012CD78_downCountSEOffsets[Boxing_Rand_80111D38() & 7] + 0x10, 0x1000, 0x1000, m);
                    D_80135D2E_downCount = ((0x1C2 - D_80135D2C_downTimer) / 50 << 8) + 0x32;
                }
            }
        }
    }

    if ((D_80135D08_gameFlags & 0x500) != 0x100 && !(D_80135D08_gameFlags & 0x800)) {
        {
        Boxer *p = &D_80146380_boxers[0];
        Boxer *q = &D_80146380_boxers[1];

        for (i = 0; i < 2; i++) {
            a = p->glove[i];

            for (j = 0; j < 2; j++) {
                b = q->glove[j];
                if (Boxing_Length3_801109D0(b[0].vx - a[0].vx, b[0].vy - a[0].vy, b[0].vz - a[0].vz) < 0x14) {
                    d.vx = b[1].vx - a[1].vx;
                    d.vy = b[1].vy - a[1].vy;
                    d.vz = b[1].vz - a[1].vz;
                    dd = Boxing_Length3_801109D0(d.vx, d.vy, d.vz) - Boxing_Length3_801109D0(b[0].vx - a[0].vx, b[0].vy - a[0].vy, b[0].vz - a[0].vz);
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

                    VectorNormalSS(&d, &d);
                    u.vx = (a[0].vx - a[1].vx) * 4;
                    u.vy = (a[0].vy - a[1].vy) * 4;
                    u.vz = (a[0].vz - a[1].vz) * 4;
                    x.vx = (b[0].vx - b[1].vx) * 4;
                    x.vy = (b[0].vy - b[1].vy) * 4;
                    x.vz = (b[0].vz - b[1].vz) * 4;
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
                    ApplyMatrixSV(&p->bodyMatInv, &v, &r);

                    if (i == 0) {
                        p->leftGloveVelX = r.vx * 96;
                        p->leftGloveVelZ = r.vz * 96;
                    } else {
                        p->rightGloveVelX = r.vx * 96;
                        p->rightGloveVelZ = r.vz * 96;
                    }

                    ApplyMatrixSV(&q->bodyMatInv, &w, &r);

                    if (j == 0) {
                        q->leftGloveVelX = r.vx * 96;
                        q->leftGloveVelZ = r.vz * 96;
                    } else {
                        q->rightGloveVelX = r.vx * 96;
                        q->rightGloveVelZ = r.vz * 96;
                    }

                    if (p->clashCooldown[i] == 0 && n != 0) {
                        Boxing_SetVibSmallTimer_80117FB8(p->padPort, n);
                    }

                    if (q->clashCooldown[i] == 0 && n != 0) {
                        Boxing_SetVibSmallTimer_80117FB8(q->padPort, n);
                    }

                    if (p->clashCooldown[i] == 0 || q->clashCooldown[j] == 0) {
                        Boxing_SpawnLightImpactParticles_8010C554((b[0].vx + a[0].vx) / 2, (b[0].vy + a[0].vy) / 2, (b[0].vz + a[0].vz) / 2, &d);

                        if ((s16)dd >= 0x10) {
                            s16 e1 = (s16)dd * 32 + 0x400;
                            s16 f1 = (0x10 - (s16)dd) * 32 + 0x1800;
                            Boxing_PlaySEPan_801120A0(D_8012CD88_clashSEOffsets[Boxing_Rand_80111D38() & 7] + 8, e1, e1, f1);
                        }
                    }

                    p->clashCooldown[i] = 0x13;
                    q->clashCooldown[j] = 0x13;
                }
            }
        }
        }

        {
        Boxer *p = &D_80146380_boxers[0];
        if (p[0].clashCooldown[0] != 0) {
            p[0].clashCooldown[0]--;
        }

        if (p[0].clashCooldown[1] != 0) {
            p[0].clashCooldown[1]--;
        }

        if (p[1].clashCooldown[0] != 0) {
            p[1].clashCooldown[0]--;
        }

        if (p[1].clashCooldown[1] != 0) {
            p[1].clashCooldown[1]--;
        }
        }

        {
        SVECTOR *sg;

        for (i = 0; i < 2; i++) {
            Boxer *p = &D_80146380_boxers[i];
            Boxer *q = &D_80146380_boxers[i ^ 1];

            for (j = 0; j < 2; j++) {
                sg = p->glove[j];
                if (Boxing_Length3_801109D0(q->headPoint[0].vx - sg[0].vx, q->headPoint[0].vy - sg[0].vy, q->headPoint[0].vz - sg[0].vz) < 0x26) {
                    s32 dg;
                    s32 e;
                    s32 f;
                    s32 h;
                    s16 c;
                    SVECTOR *s;

                    u.vx = (q->headPoint[1].vx - sg[1].vx) + (sg[0].vx - sg[1].vx);
                    u.vy = (q->headPoint[1].vy - sg[1].vy) + (sg[0].vy - sg[1].vy);
                    u.vz = (q->headPoint[1].vz - sg[1].vz) + (sg[0].vz - sg[1].vz);

                    if (j == 0) {
                        e = Boxing_Hypot_80111B30(p->leftGloveX, p->leftGloveZ) >> 8;
                    } else {
                        e = Boxing_Hypot_80111B30(p->rightGloveX, p->rightGloveZ) >> 8;
                    }

                    e = 0x74 - e;
                    if (e >= 0x25) {
                        e = 0x48 - e;
                    }

                    dg = Boxing_Length3_801109D0((q->headPoint[1].vx - sg[1].vx) >> 1, q->headPoint[1].vy - sg[1].vy, q->headPoint[1].vz - sg[1].vz) - Boxing_Length3_801109D0((q->headPoint[0].vx - sg[0].vx) >> 1, q->headPoint[0].vy - sg[0].vy, q->headPoint[0].vz - sg[0].vz);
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
                        c = (p->rightGloveZ >> 6) + 0x100;
                    } else {
                        c = (p->leftGloveZ >> 6) + 0x100;
                    }

                    if (c < 0x100) {
                        c = 0x100;
                    }

                    g = (g << 8) / c;
                    h = (h << 8) / c;
                    s = Boxing_ApplyHeadHit_80108280(q, &p->bodyMatInv, &u, (g >> 1) + 0xC8);

                    if (j == 0) {
                        p->leftGloveVelX -= s->vx;
                        p->leftGloveVelZ -= s->vz;
                    } else {
                        p->rightGloveVelX -= s->vx;
                        p->rightGloveVelZ -= s->vz;
                    }

                    if (q->downTimer == 0 && p->hitCooldown[j] == 0) {
                        s32 r;
                        s32 t;
                        c = g / 256 + 1;

                        if ((D_80135D0A_playerFlags >> i) & 0x4000) {
                            c += c >> 2;
                        }

                        if (i == 0) {
                            D_80135DC4_scoreBalance += c;
                            if (D_80135DC4_scoreBalance > 0x4000) {
                                D_80135DC4_scoreBalance = 0x4000;
                            }
                        } else {
                            D_80135DC4_scoreBalance -= c;
                            if (D_80135DC4_scoreBalance < -0x4000) {
                                D_80135DC4_scoreBalance = -0x4000;
                            }
                        }

                        if (D_80135D08_gameFlags & BOXING_GAME_TRAINING) {
                            Boxing_CountTrainingHit_80110650(g);
                        }

                        q->hitsTaken++;

                        if (q->id < 0x14) {
                            q->maxHealth -= h * 2;
                            q->health -= g * 2;
                            q->damageBuildup += h * 16;
                        }

                        if (!(D_80135D08_gameFlags & 0x200)) {
                            if (q->maxHealth < 0) {
                                q->maxHealth = 0;
                            }

                            if (q->health < 0) {
                                q->health = 0;
                            }
                        }

                        if (q->maxHealth < 0 || q->health < 0) {
                            s32 m;
                            s32 e;
                            s16 an;

                            q->downTimer = 0x226;
                            D_80135D2C_downTimer = 0x226;
                            // do/while(0): keeps the g - h after the downTimer stores; needed for the byte match
                            do { r = g - h; } while (0);
                            t = (u16)q->damageBuildup;
                            t += r * 8;
                            t += 0x400;
                            q->damageBuildup = t;
                            q->downAnimClock = 0;
                            q->knockdownBuildup = t;
                            r = (u16)q->knockdowns;
                            q->knockdowns = r + 1;
                            t = q->damageBuildup / 1024 + 0x50;

                            if (i == 0) {
                                D_80135DC4_scoreBalance += t;
                                if (D_80135DC4_scoreBalance > 0x4000) {
                                    D_80135DC4_scoreBalance = 0x4000;
                                }
                            } else {
                                D_80135DC4_scoreBalance -= t;
                                if (D_80135DC4_scoreBalance < -0x4000) {
                                    D_80135DC4_scoreBalance = -0x4000;
                                }
                            }

                            if (q->gloveGapSum * 2 < 0x6000) {
                                q->gloveGapSum = q->gloveGapSum << 1;
                            } else {
                                q->gloveGapSum = 0x6000;
                            }

                            c = (q->damageBuildup >> 10) + 8;
                            if (c >= 0x1D) {
                                c = 0x1C;
                            }

                            q->fallVelX = (-s->vx * c) / 256;
                            {
                                s32 z = abs(s->vz);
                                q->fallVelZ = (-z * c) / 256;
                            }

                            q->fallVelY = -(c * 1800) / 256;
                            m = Boxing_Atan2_80110B90(s->vx, (s16)abs(s->vz));
                            q->fallAngle = m;

                            if (m & 0x800) {
                                m |= 0xF000;
                            } else {
                                m &= 0xFFF;
                            }

                            q->blowPose4Z = (s16)m * c / 2;
                            an = (q->fallAngle >> 2) + (s16)((Boxing_Rand_80111D38() & 0x7F) + 0xC0);
                            q->pose12VelX = q->fallVelX * 3 / 4 + D_8012E354_sinTable[an & 0x3FF] / 32;
                            q->pose12VelY = q->fallVelZ * 3 / 4 + D_8012E354_sinTable[(an + 0x100) & 0x3FF] / 32;
                            q->pose12VelZ = ((-0xAF0 - (Boxing_Rand_80111D38() & 0x1FF)) * c) / 256;
                            an = (q->fallAngle >> 2) - (s16)((Boxing_Rand_80111D38() & 0x7F) + 0xC0);
                            q->pose13VelX = q->fallVelX * 3 / 4 + D_8012E354_sinTable[an & 0x3FF] / 32;
                            q->pose13VelY = q->fallVelZ * 3 / 4 + D_8012E354_sinTable[(an + 0x100) & 0x3FF] / 32;
                            q->pose13VelZ = ((-0xAF0 - (Boxing_Rand_80111D38() & 0x1FF)) * c) / 256;
                            q->pose23VelY = -(c * 4000) / 256;
                            q->unk366 = -(c * 4400) / 256;
                            {
                                s32 rr = (Boxing_Rand_80111D38() & 0x7F) + 0x140;
                                an = (q->fallAngle >> 2) - rr;
                            }

                            e = c + 4;
                            q->pose8VelX = D_8012E354_sinTable[an & 0x3FF] * e / 256;
                            q->pose8VelY = D_8012E354_sinTable[(an + 0x100) & 0x3FF] * e / 256;
                            q->pose8VelZ = ((-0xAF0 - (Boxing_Rand_80111D38() & 0xFF)) * c) / 256;
                            {
                                s32 rr = (Boxing_Rand_80111D38() & 0x7F) + 0x140;
                                an = (q->fallAngle >> 2) + rr;
                            }

                            q->pose9VelX = D_8012E354_sinTable[an & 0x3FF] * e / 256;
                            q->pose9VelY = D_8012E354_sinTable[(an + 0x100) & 0x3FF] * e / 256;
                            q->pose9VelZ = ((-0xAF0 - (Boxing_Rand_80111D38() & 0xFF)) * c) / 256;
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

                            if (q->stunTimer < w) {
                                q->stunTimer = (q->stunTimer + w) >> 1;
                            }
                        }

                        Boxing_SetVibSmallTimer_80117FB8(p->padPort, h / 64 + 4);
                        Boxing_SetVibSmallTimer_80117FB8(q->padPort, h / 32 + 4);
                        Boxing_SetVibLargeTimer_80117FD0(q->padPort, h / 32 + 8);
                        n = (u8)(g >> 4);
                        if (n < 4) {
                            Boxing_SpawnLightImpactParticles_8010C554((q->headPoint[0].vx + sg[0].vx) / 2, (q->headPoint[0].vy + sg[0].vy) / 2, (q->headPoint[0].vz + sg[0].vz) / 2, &u);
                        } else {
                            Boxing_SpawnHitSparks_8010C88C((q->headPoint[0].vx + sg[0].vx) / 2, (q->headPoint[0].vy + sg[0].vy) / 2, (q->headPoint[0].vz + sg[0].vz) / 2, n, &u);
                        }

                        {
                            s32 x1 = g * 2 + 0x400;
                            s32 x2 = g < 0x400 ? (0x400 - g) * 2 + 0x1000 : 0x1000;
                            Boxing_PlaySEPan_801120A0((Boxing_Rand_80111D38() & 1) | 4, x1, x1, x2);
                        }

                        if (g > 0x400) {
                            Boxing_PlaySEPan_801120A0(6, (g - 0x400) << 2, (g - 0x400) << 2, 0x1000);

                            if (!(D_80135D08_gameFlags & BOXING_GAME_TRAINING)) {
                                f = Boxing_Rand_80111D38() & 0x3FF;
                                f += 0xE00;
                                Boxing_PlaySEPan_801120A0(D_8012CD98_hardHitSEOffsets[Boxing_Rand_80111D38() & 7] + 0x10, ((g - 0x400) << 2) + 0x800, ((g - 0x400) << 2) + 0x800, f);
                            }
                        }
                    }

                    p->hitCooldown[j] = 3;
                } else if (p->hitCooldown[j] != 0) {
                    p->hitCooldown[j]--;
                }
            }
        }
        }
    }

    for (i = 0; i < 2; i++) {
        Boxer *p = &D_80146380_boxers[i];
        inc = 0;

        if (!(D_80135D08_gameFlags & 0x800)) {
            if (D_80135D08_gameFlags & 0x1C0) {
                c = 0x4000 - p->maxHealth;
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

                    p->maxHealth += j;
                    if (p->maxHealth >= 0x4000) {
                        p->maxHealth = 0x4000;
                    }

                    inc = j;
                }
            } else {
                c = 0x4000 - p->maxHealth;
                if (c > 0) {
                    j = (((c >> 10) - 0x14) << 6) / (p->gloveGapLevel + 0x40);
                    if (j <= 0) {
                        j = 1;
                    }

                    if (j > 0x10) {
                        j = 0x10;
                    }

                    p->maxHealth += j;
                    if (p->maxHealth >= 0x4000) {
                        p->maxHealth = 0x4000;
                    }

                    inc = j;
                }
            }

            c = p->maxHealth - p->health;
            if (c > 0) {
                j = (c >> 7) - 4;
                if (j < 6) {
                    j = 6;
                }

                if (j > 0x20) {
                    j = 0x20;
                }

                p->health += j + inc;
                if (p->health >= p->maxHealth) {
                    p->health = p->maxHealth;
                }
            }

            if (p->downTimer != 0) {
                if ((D_80135D08_gameFlags & 0xF00) == BOXING_PHASE_FIGHT) {
                    p->downTimer--;
                    if (p->downTimer == 0) {
                        D_80135D2E_downCount = 0x932;
                        D_80135D08_gameFlags |= 0x4000 << i;
                        p->downTimer = -1;
                        p->flags |= BOXER_FLAG_COUNTED_OUT;
                    }
                }

                D_80135D08_gameFlags |= 0x40 << i;
            } else {
                D_80135D08_gameFlags &= ~(0x40 << i);
            }
        }
    }
}
