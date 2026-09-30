#include "ctx.h"
#include "boxer.h"

extern int abs(int);



typedef struct {
    s32 w[0x22];
} Blk88;

extern s16 D_800BCEB4_getUpInputLock;
extern u16 D_800BCE04_gameFlags;
extern u16 D_800BCDFC_frameCount;
extern s16 D_80100020_stickHistoryWeights[];
extern Blk88 D_8012CCF0;
extern s16 Boxing_Atan2_80110B90(s16, s16);
extern s32 Boxing_Hypot_80111B30(s32, s32);
extern void Boxing_SetVibLevel_80117FE8(s16, s16);
extern void Boxing_UpdateDowned_8010559C(Boxer *);

void Boxing_UpdateBoxerControl_801067FC(Boxer *o) {
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
    s16 l1;
    s16 l2;
    s16 m1;
    s16 m2;
    s16 i;
    s16 n;
    s16 tgt;
    s16 mul;
    s16 d;
    s32 w;
    u16 j;
    s16 f;
    s16 t;
    s32 X;
    s32 Z;
    s32 dx;
    s32 dz;
    s32 dist;
    s16 e;
    s16 k;
    s16 a;
    s16 b;
    s16 c;
    s16 ee;
    s16 g;
    s16 h;
    s32 r;
    s16 p;
    s16 q;
    s16 u;
    s16 v;
    int nv;

    if (D_800BCEB4_getUpInputLock != 0) {
        y2 = 0;
        x2 = 0;
        y1 = 0;
        x1 = 0;
    } else {
        x1 = o->stick[0];
        y1 = o->stick[1];
        x2 = o->stick[2];
        y2 = o->stick[3];
    }
    l1 = Boxing_Atan2_80110B90(x1, y1);
    m1 = Boxing_Hypot_80111B30(x1, y1);
    l2 = Boxing_Atan2_80110B90(x2, y2);
    m2 = Boxing_Hypot_80111B30(x2, y2);
    i = 0;
    do {
        if (i == 0) {
            tgt = l1;
            mul = m1;
        } else {
            tgt = l2;
            mul = m2;
        }
        d = tgt - o->unk376[i];
        if (d & 0x800) {
            d |= 0xF000;
        }
        f = d * mul / 128;
        w = o->unk37A[i] * 7 + f;
        o->unk376[i] = tgt;
        o->unk37A[i] = w / 8;
        o->unk372[i] += abs(o->unk37A[i]);
        o->unk372[i] -= o->unk372[i] >> 3;
        i++;
    } while (i < 2);
    o->unk37E[o->unk39E] = y1;
    o->unk38E[o->unk39E] = y2;
    j = o->unk39E;
    i = 1;
    do {
        t = o->unk37E[(u16)(j - i) & 7] * D_80100020_stickHistoryWeights[i] >> 4;
        if (abs(y1) < abs(t)) {
            y1 = t;
        }
        t = o->unk38E[(u16)(j - i) & 7] * D_80100020_stickHistoryWeights[i] >> 4;
        if (abs(y2) < abs(t)) {
            y2 = t;
        }
        do { do { do { do { i += 2; } while (0); } while (0); } while (0); } while (0);
    } while (i < 8);
    o->unk39E = (o->unk39E + 1) & 7;
    if (D_800BCE04_gameFlags & 0xDC0) {
        y1 = 0;
        x1 = 0;
        y2 = 0;
        x2 = 0;
    } else {
        if (m1 > 0x40) {
            x1 = (x1 << 6) / m1;
            y1 = (y1 << 6) / m1;
        }
        if (m2 > 0x40) {
            x2 = (x2 << 6) / m2;
            y2 = (y2 << 6) / m2;
        }
        if (o->stunLevel != 0) {
            if (y1 >= 0) {
                k = o->stunLevel * y1 / 64 + 0x20;
                x1 = (x1 << 5) / k;
                y1 = (y1 << 5) / k;
            }
            if (y2 >= 0) {
                k = o->stunLevel * y2 / 64 + 0x20;
                x2 = (x2 << 5) / k;
                y2 = (y2 << 5) / k;
            }
            Boxing_SetVibLevel_80117FE8(o->padPort, (o->stunLevel >> 3) + 0x40);
        }
    }
    o->unkA = x1;
    o->unkC = y1;
    o->unkE = x2;
    o->unk10 = y2;
    X = o->unkA * 0xBC;
    Z = o->unkC * 0xBC;
    dx = X - o->unk14;
    dz = Z - o->unk18;
    dist = Boxing_Hypot_80111B30(dx, dz);
    e = (Boxing_Hypot_80111B30(o->unk14, o->unk18 + 0x4E20) - Boxing_Hypot_80111B30(X, Z + 0x4E20)) >> 8;
    if (e > 0) {
        k = 0x80 - e;
        if (k < 0x20) {
            k = 0x20;
        }
        dist = dist * k / 128;
    }
    o->unk36A += dist >> 12;
    if (dist < 0x1800) {
        {
            s32 u = o->unk24 * 0x77;
            o->unk24 = ((dx * 7 + u) << 1) / 256;
        }
        {
            s32 u = o->unk28 * 0x77;
            o->unk28 = ((dz * 7 + u) << 1) / 256;
        }
    } else {
        {
            s32 u = o->unk24 * 0x77;
            o->unk24 = ((dx * 0x15 + u) << 1) / 256;
        }
        {
            s32 w2 = o->unk28 * 0x77;
            o->unk28 = ((dz * 0x15 + w2) << 1) / 256;
        }
    }
    o->unk14 += o->unk24 * 3 / 10;
    o->unk18 += o->unk28 * 3 / 10;
    dist = Boxing_Hypot_80111B30(o->unk14, o->unk18);
    if (dist > 0x6500) {
        o->unk14 -= o->unk14 * (dist - 0x6500) / dist;
        o->unk18 -= o->unk18 * (dist - 0x6500) / dist;
    }
    X = o->unkE * 0x94;
    Z = o->unk10 * 0x94;
    dx = X - o->unk1C;
    dz = Z - o->unk20;
    dist = Boxing_Hypot_80111B30(dx, dz);
    e = (Boxing_Hypot_80111B30(o->unk1C, o->unk20 + 0x4E20) - Boxing_Hypot_80111B30(X, Z + 0x4E20)) >> 8;
    if (e > 0) {
        k = 0x80 - e;
        if (k < 0x20) {
            k = 0x20;
        }
        dist = dist * k / 128;
    }
    o->unk36A += dist >> 12;
    if (dist < 0x1000) {
        o->unk2C = (o->unk2C * 0xF8 + dx * 10) / 256;
        {
            s32 w2 = o->unk30 * 0xF8;
            o->unk30 = (dz * 10 + w2) / 256;
        }
    } else {
        o->unk2C = (o->unk2C * 0xF8 + dx * 32) / 256;
        o->unk30 = (o->unk30 * 0xF8 + dz * 32) / 256;
    }
    o->unk1C += o->unk2C * 3 / 10;
    o->unk20 += o->unk30 * 3 / 10;
    dist = Boxing_Hypot_80111B30(o->unk1C, o->unk20);
    if (dist > 0x6500) {
        o->unk1C -= o->unk1C * (dist - 0x6500) / dist;
        o->unk20 -= o->unk20 * (dist - 0x6500) / dist;
    }
    o->unk36A -= 2;
    if (o->unk36A < 0) {
        o->unk36A = 0;
    }
    if (o->unk36A > 0x6000) {
        o->unk36A = 0x6000;
    }
    t = o->unk36A - 0x1000;
    if (t >= 0) {
        t >>= 8;
        if (t > 0x10) {
            o->unk36C = t * 2 - 0x10;
        } else {
            o->unk36C = t;
        }
    } else {
        o->unk36C = 0;
    }
    o->unk3A -= o->unk34 / 32;
    o->unk3C -= o->unk36 / 32;
    o->unk3E -= o->unk38 / 32;
    o->unk34 += o->unk3A - o->unk34 / 32;
    o->unk36 += o->unk3C - o->unk36 / 32;
    o->unk38 += o->unk3E - o->unk38 / 32;
    if (o->stunTimer != 0) {
        o->stunTimer--;
        o->stunLevel += 6;
        if (o->stunLevel >= 0x78) {
            o->stunLevel = 0x78;
        }
    } else if (o->stunLevel != 0) {
        o->stunLevel -= 4;
        if (o->stunLevel < 0) {
            o->stunLevel = 0;
        }
    }
    if (o->downTimer > 0) {
        k = ((s16)(0x38 - ((0x4000 - o->health) >> 9)) << 6) / (o->unk36C + 0x40);
        k = (o->unk372[0] + o->unk372[1]) * k / 2048 + 0x12;
        if (k < 0x10) {
            k = 0x10;
        }
        o->damageBuildup -= k;
        if (o->damageBuildup < 0) {
            o->downTimer = 0;
            o->damageBuildup = 0;
            D_800BCEB4_getUpInputLock = 0x19;
        }
    } else if (o->damageBuildup != 0) {
        o->damageBuildup -= (o->damageBuildup + 0x2B) >> 5;
        if (o->damageBuildup < 0) {
            o->damageBuildup = 0;
        }
    }
    if (o->downTimer != 0) {
        Boxing_UpdateDowned_8010559C(o);
        return;
    }
    *(Blk88 *)o->pose = D_8012CCF0;
    if (o->maxHealth < 0x1800) {
        o->unk370 += (0x100 - o->unk370) >> 4;
    } else {
        o->unk370 += (0x40 - o->unk370) >> 4;
    }
    o->pose[16].vz = o->unk36E += o->unk370;
    a = o->unk14 / 256;
    b = o->unk18 / 256;
    c = o->unk1C / 256;
    ee = o->unk20 / 256;
    if (b >= 0) {
        k = b * 2;
        o->pose[8].vx += a;
        o->pose[8].vy += b;
        if (ee >= 0) {
            k = (s16)(b * 2) * (0x80 - ee) / 128;
        }
        o->pose[2].vy += k;
        o->pose[8].vz += (Boxing_Hypot_80111B30(a, b) * 2) >> 2;
        o->pose[4].vz += b * 4;
        o->pose[4].vx -= b * 4;
        if (ee < 0) {
            k = (b * ee) >> 7;
            if (k < -0x20) {
                k = -0x20;
            }
            o->pose[9].vy -= k >> 1;
            o->pose[9].vx -= k;
            o->pose[7].vx -= k;
        }
    } else {
        k = b + 0x20;
        if (k < 0) {
            k = 0;
        }
        o->pose[8].vx += a * (k + 0x60) / 128;
        g = abs(a - 0x10);
        if (g > 0x40) {
            g = 0x40;
        }
        k = b;
        if (b < -0x20) {
            k = -0x20;
        }
        o->pose[8].vy += k * (g + 0x10) / 64;
        o->pose[2].vy += b >> 1;
        o->pose[1].vz += b >> 5;
        k = (Boxing_Hypot_80111B30(a, b) * 3) >> 3;
        if (k > 0x10) {
            k = k * 2 - 0x10;
        }
        o->pose[8].vz += k * 6 / 4;
        o->pose[4].vx -= b;
    }
    if (ee >= 0) {
        k = ee * 2;
        o->pose[9].vx += c;
        o->pose[9].vy += ee;
        if (b >= 0) {
            k = (s16)(ee * 2) * (0x80 - b) / 128;
        }
        o->pose[3].vy += k;
        o->pose[9].vz += (Boxing_Hypot_80111B30(c, ee) * 4) >> 3;
        o->pose[4].vz -= ee * 4;
        o->pose[4].vx -= ee * 4;
        if (b < 0) {
            k = (b * ee) >> 7;
            if (k < -0x20) {
                k = -0x20;
            }
            o->pose[8].vy -= k >> 1;
            o->pose[8].vx += k;
            o->pose[6].vx += k;
        }
    } else {
        k = ee + 0x20;
        if (k < 0) {
            k = 0;
        }
        o->pose[9].vx += c * (k + 0x60) / 128;
        g = abs(c + 0x10);
        if (g > 0x40) {
            g = 0x40;
        }
        k = ee;
        if (ee < -0x20) {
            k = -0x20;
        }
        o->pose[9].vy += k * (g + 0x10) / 64;
        o->pose[3].vy += ee >> 1;
        o->pose[1].vz += ee >> 5;
        k = (Boxing_Hypot_80111B30(c, ee) * 5) >> 3;
        if (k > 0x18) {
            k = (k + 0x18) / 2;
        }
        o->pose[9].vz += k * 5 / 4;
        o->pose[4].vx -= ee;
    }
    if (a <= 0) {
        o->pose[2].vx -= a * 2;
    } else {
        o->pose[2].vx -= a;
    }
    if (c >= 0) {
        o->pose[3].vx -= c * 2;
    } else {
        o->pose[3].vx -= c;
    }
    o->pose[6].vx += a / 2;
    o->pose[7].vx += c / 2;
    if (y1 >= 0) {
        o->pose[6].vy += y1;
    } else {
        o->pose[6].vy += y1 / 4;
    }
    if (y2 >= 0) {
        o->pose[7].vy += y2;
    } else {
        o->pose[7].vy += y2 / 4;
    }
    if ((s16)(b ^ ee) >= 0) {
        p = b;
        if (b >= 0) {
            p = b * 2;
        }
        q = ee;
        if (ee >= 0) {
            q = ee * 3;
        }
        if (abs(p) > abs(q)) {
            q = p;
        }
    } else if (b >= 0) {
        q = ee + b * 2;
    } else {
        q = b + ee * 3;
    }
    if (q < 0) {
        o->pose[13].vy += q / 8;
    } else {
        o->pose[15].vx -= q * 2;
    }
    nv = q / 2;
    t = b - ee;
    o->pose[0].vx -= nv;
    o->pose[2].vx += t / 4;
    o->pose[3].vx += t / 4;
    u = (a + c) / 4;
    o->pose[0].vz += t;
    o->pose[1].vx -= t / 32 - u;
    o->pose[12].vx -= u;
    o->pose[13].vx -= u;
    o->pose[12].vy -= t / 16;
    o->pose[13].vy += t / 16;
    o->pose[14].vz -= u * 8;
    o->pose[15].vz -= u * 4;
    o->pose[10].vx -= u / 2;
    o->pose[11].vx -= u / 2;
    o->pose[1].vy += q / 32;
    v = q / 8;
    o->pose[1].vz += v;
    o->pose[10].vy -= v;
    o->pose[11].vy -= v;
    o->pose[12].vy -= v;
    o->pose[13].vy -= v;
    o->pose[14].vx += v * 8;
    o->pose[15].vx += v * 8;
    v = o->stunLevel - 0x32;
    if (v >= 0) {
        if (D_800BCDFC_frameCount & 1) {
            o->pose[4].vy += v * 2;
        } else {
            o->pose[4].vy -= v * 2;
        }
    }
    o->pose[5].vx += o->unk34;
    o->pose[5].vy += o->unk36;
    o->pose[5].vz += (o->unk38 >> 3) - (Boxing_Hypot_80111B30(o->unk34, o->unk36) >> 4);
    o->pose[4].vx -= o->unk36 >> 5;
    o->pose[4].vy += o->unk34 >> 5;
    t = o->unk34 / 32;
    o->pose[2].vx += t;
    o->pose[3].vx += t;
    t = o->unk36 / 32;
    o->pose[2].vy -= t;
    o->pose[3].vy -= t;
    t = o->unk38 / 32;
    o->pose[2].vz -= t;
    o->pose[3].vz -= t;
    if (o->pose[2].vx - o->pose[3].vx < 0x20) {
        t = o->pose[2].vx + o->pose[3].vx / 2;
        o->pose[2].vx = t + 0x10;
        o->pose[3].vx = t - 0x10;
    }
}
