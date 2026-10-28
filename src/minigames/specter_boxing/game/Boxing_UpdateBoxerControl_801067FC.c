// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_8012CCF0_basePose
#include "ctx.h"
#include "boxer.h"
#include "boxing.h"
#include "libc.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
s16 D_80100020_stickHistoryWeights[] = { 13, 12, 11, 10, 9, 8, 6, 3 };

// D_8012CCF0_basePose (an s16 pose, Boxing_UpdateDowned_8010559C) copied whole into the boxer's pose: the bytes copy it as
// 0x22 words, a struct copy of this block
typedef struct {
    s32 w[0x22];
} Blk88;

// Declared as `Blk88 D_8012CCF0_basePose` (boxing.h declares `s16 D_8012CCF0_basePose[]`): the shipped code in this
// file needs it.
extern Blk88 D_8012CCF0_basePose;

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
    s16 p;
    s16 q;
    s16 u;
    s16 v;
    int nv;

    if (D_80135DB8_getUpInputLock != 0) {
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

        d = tgt - o->stickAngle[i];
        if (d & 0x800) {
            d |= 0xF000;
        }

        f = d * mul / 128;
        w = o->stickAngleVel[i] * 7 + f;
        o->stickAngle[i] = tgt;
        o->stickAngleVel[i] = w / 8;
        o->stickSpin[i] += abs(o->stickAngleVel[i]);
        o->stickSpin[i] -= o->stickSpin[i] >> 3;
        i++;
    } while (i < 2);

    o->stickLYHistory[o->stickHistoryIndex] = y1;
    o->stickRYHistory[o->stickHistoryIndex] = y2;
    j = o->stickHistoryIndex;
    i = 1;
    do {
        t = o->stickLYHistory[(u16)(j - i) & 7] * D_80100020_stickHistoryWeights[i] >> 4;
        if (abs(y1) < abs(t)) {
            y1 = t;
        }

        t = o->stickRYHistory[(u16)(j - i) & 7] * D_80100020_stickHistoryWeights[i] >> 4;
        if (abs(y2) < abs(t)) {
            y2 = t;
        }

        // four nested do/while (0): extra loop depth raises i's register priority (a2 vs t0); needed for the byte match
        do { do { do { do { i += 2; } while (0); } while (0); } while (0); } while (0);
    } while (i < 8);

    o->stickHistoryIndex = (o->stickHistoryIndex + 1) & 7;

    if (D_80135D08_gameFlags & 0xDC0) {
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

    o->stickOutLX = x1;
    o->stickOutLY = y1;
    o->stickOutRX = x2;
    o->stickOutRY = y2;
    X = o->stickOutLX * 0xBC;
    Z = o->stickOutLY * 0xBC;
    dx = X - o->leftGloveX;
    dz = Z - o->leftGloveZ;
    dist = Boxing_Hypot_80111B30(dx, dz);
    e = (Boxing_Hypot_80111B30(o->leftGloveX, o->leftGloveZ + 0x4E20) - Boxing_Hypot_80111B30(X, Z + 0x4E20)) >> 8;
    if (e > 0) {
        k = 0x80 - e;
        if (k < 0x20) {
            k = 0x20;
        }

        dist = dist * k / 128;
    }

    o->gloveGapSum += dist >> 12;

    if (dist < 0x1800) {
        {
            s32 u = o->leftGloveVelX * 0x77;
            o->leftGloveVelX = ((dx * 7 + u) << 1) / 256;
        }

        {
            s32 u = o->leftGloveVelZ * 0x77;
            o->leftGloveVelZ = ((dz * 7 + u) << 1) / 256;
        }
    } else {
        {
            s32 u = o->leftGloveVelX * 0x77;
            o->leftGloveVelX = ((dx * 0x15 + u) << 1) / 256;
        }

        {
            s32 w2 = o->leftGloveVelZ * 0x77;
            o->leftGloveVelZ = ((dz * 0x15 + w2) << 1) / 256;
        }
    }

    o->leftGloveX += o->leftGloveVelX * 3 / 10;
    o->leftGloveZ += o->leftGloveVelZ * 3 / 10;
    dist = Boxing_Hypot_80111B30(o->leftGloveX, o->leftGloveZ);
    if (dist > 0x6500) {
        o->leftGloveX -= o->leftGloveX * (dist - 0x6500) / dist;
        o->leftGloveZ -= o->leftGloveZ * (dist - 0x6500) / dist;
    }

    X = o->stickOutRX * 0x94;
    Z = o->stickOutRY * 0x94;
    dx = X - o->rightGloveX;
    dz = Z - o->rightGloveZ;
    dist = Boxing_Hypot_80111B30(dx, dz);
    e = (Boxing_Hypot_80111B30(o->rightGloveX, o->rightGloveZ + 0x4E20) - Boxing_Hypot_80111B30(X, Z + 0x4E20)) >> 8;
    if (e > 0) {
        k = 0x80 - e;
        if (k < 0x20) {
            k = 0x20;
        }

        dist = dist * k / 128;
    }

    o->gloveGapSum += dist >> 12;

    if (dist < 0x1000) {
        o->rightGloveVelX = (o->rightGloveVelX * 0xF8 + dx * 10) / 256;
        {
            s32 w2 = o->rightGloveVelZ * 0xF8;
            o->rightGloveVelZ = (dz * 10 + w2) / 256;
        }
    } else {
        o->rightGloveVelX = (o->rightGloveVelX * 0xF8 + dx * 32) / 256;
        o->rightGloveVelZ = (o->rightGloveVelZ * 0xF8 + dz * 32) / 256;
    }

    o->rightGloveX += o->rightGloveVelX * 3 / 10;
    o->rightGloveZ += o->rightGloveVelZ * 3 / 10;
    dist = Boxing_Hypot_80111B30(o->rightGloveX, o->rightGloveZ);
    if (dist > 0x6500) {
        o->rightGloveX -= o->rightGloveX * (dist - 0x6500) / dist;
        o->rightGloveZ -= o->rightGloveZ * (dist - 0x6500) / dist;
    }

    o->gloveGapSum -= 2;
    if (o->gloveGapSum < 0) {
        o->gloveGapSum = 0;
    }

    if (o->gloveGapSum > 0x6000) {
        o->gloveGapSum = 0x6000;
    }

    t = o->gloveGapSum - 0x1000;
    if (t >= 0) {
        t >>= 8;

        if (t > 0x10) {
            o->gloveGapLevel = t * 2 - 0x10;
        } else {
            o->gloveGapLevel = t;
        }
    } else {
        o->gloveGapLevel = 0;
    }

    o->headSwayVelX -= o->headSwayX / 32;
    o->headSwayVelY -= o->headSwayY / 32;
    o->headSwayVelZ -= o->headSwayZ / 32;
    o->headSwayX += o->headSwayVelX - o->headSwayX / 32;
    o->headSwayY += o->headSwayVelY - o->headSwayY / 32;
    o->headSwayZ += o->headSwayVelZ - o->headSwayZ / 32;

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
        k = ((s16)(0x38 - ((0x4000 - o->health) >> 9)) << 6) / (o->gloveGapLevel + 0x40);
        k = (o->stickSpin[0] + o->stickSpin[1]) * k / 2048 + 0x12;
        if (k < 0x10) {
            k = 0x10;
        }

        o->damageBuildup -= k;
        if (o->damageBuildup < 0) {
            o->downTimer = 0;
            o->damageBuildup = 0;
            D_80135DB8_getUpInputLock = 0x19;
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

    *(Blk88 *)o->pose = D_8012CCF0_basePose;

    if (o->maxHealth < 0x1800) {
        o->phaseStep += (0x100 - o->phaseStep) >> 4;
    } else {
        o->phaseStep += (0x40 - o->phaseStep) >> 4;
    }

    o->pose[16].vz = o->phase += o->phaseStep;
    a = o->leftGloveX / 256;
    b = o->leftGloveZ / 256;
    c = o->rightGloveX / 256;
    ee = o->rightGloveZ / 256;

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

    if ((b ^ ee) >= 0) {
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
        if (D_80135D00_frameCount & 1) {
            o->pose[4].vy += v * 2;
        } else {
            o->pose[4].vy -= v * 2;
        }
    }

    o->pose[5].vx += o->headSwayX;
    o->pose[5].vy += o->headSwayY;
    o->pose[5].vz += (o->headSwayZ >> 3) - (Boxing_Hypot_80111B30(o->headSwayX, o->headSwayY) >> 4);
    o->pose[4].vx -= o->headSwayY >> 5;
    o->pose[4].vy += o->headSwayX >> 5;
    t = o->headSwayX / 32;
    o->pose[2].vx += t;
    o->pose[3].vx += t;
    t = o->headSwayY / 32;
    o->pose[2].vy -= t;
    o->pose[3].vy -= t;
    t = o->headSwayZ / 32;
    o->pose[2].vz -= t;
    o->pose[3].vz -= t;

    if (o->pose[2].vx - o->pose[3].vx < 0x20) {
        t = o->pose[2].vx + o->pose[3].vx / 2;
        o->pose[2].vx = t + 0x10;
        o->pose[3].vx = t - 0x10;
    }
}
