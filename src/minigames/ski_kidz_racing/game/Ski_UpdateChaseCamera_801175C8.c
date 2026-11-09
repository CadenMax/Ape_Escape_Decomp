// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_801403A8_pad1Held
#define DECLARES_D_801403B0_pad2Held
#define DECLARES_D_8014048C_camMode
#define DECLARES_D_80140368_camPitch
#include "ctx.h"
#include "skiracer.h"
#include "ski.h"
#include "padbuttons.h"
#include "libgte.h"

// Declared as `u16 D_801403A8_pad1Held` (ski.h declares `s32 D_801403A8_pad1Held`): the shipped code in this file needs
// it.
extern u16 D_801403A8_pad1Held;

// Declared as `u16 D_801403B0_pad2Held` (ski.h declares `s32 D_801403B0_pad2Held`): the shipped code in this file needs
// it.
extern u16 D_801403B0_pad2Held;

// Declared as `s16 D_8014048C_camMode[2]` (ski.h declares `s16 D_8014048C_camMode`): the shipped code in this file
// needs it.
extern s16 D_8014048C_camMode[2];

// Declared as `s32 D_80140368_camPitch[2]` (ski.h declares `s32 D_80140368_camPitch`): the shipped code in this file
// needs it.
extern s32 D_80140368_camPitch[2];

// Data other files use too (declared in their headers), defined in the file that owns it.
s32 D_80140358_camX = 0;
s32 D_8014035C_camY = 0;
s32 D_80140360_camZ = 0;
s32 D_801403C8_camHeight = 0;
s32 D_801403CC_camDist = 0;

void Ski_UpdateChaseCamera_801175C8(s16 flag, s16 id) {
    SVECTOR r;
    VECTOR v;
    VECTOR w;
    // never used: reserves its bytes of the frame, which the other locals' stack offsets need; needed for the byte match
    VECTOR unused;
    SVECTOR a;
    // never used: reserves its bytes of the frame, which the other locals' stack offsets need; needed for the byte match
    SVECTOR unused2;
    SVECTOR *pa;
    SkiRacer *p;
    s16 tf;
    s16 k;
    s32 mm;
    s32 px, py, pz;
    s32 ang, cur, d, m;
    s32 cur2, d2;
    s32 t, s;
    s32 tx;

    p = &D_80141E30_racers[D_80179D58_gridOrder[id]];
    pa = &a;
    pa->vz = D_8013906C_sinTable[(p->heading >> 8) & 0x3FF];
    pa->pad = D_8013906C_sinTable[((p->heading >> 8) + 0x100) & 0x3FF];
    tf = 0;

    if (id == 0) {
        mm = D_801403A8_pad1Held;
        mm &= (PAD_L1 | PAD_R1);
    } else {
        mm = D_801403B0_pad2Held;
        mm &= (PAD_L1 | PAD_R1);
    }

    k = 0;

    if (mm == (PAD_L1 | PAD_R1)) {
        if (D_801403F8_raceFlags & SKI_RACE_RACING) {
            pa = &a;
            tx = p->x;
            pa->vy = p->z >> 10;
            pa->vz = D_8013906C_sinTable[(p->heading >> 8) & 0x3FF];
            tf = 1;
            { s16 pd = D_8013906C_sinTable[((p->heading >> 8) + 0x100) & 0x3FF];
            a.vx = (tx >> 10) + 0x400;
            pa->pad = pd; }
        }

        k = 1;
    }

    if (D_8014048C_camMode[id] != k) {
        D_8014048C_camMode[id] = k;
        D_80140368_camPitch[id] = 0x3000;
        D_80140448_camHeading[id] = (0x800 - Ski_Atan2_8011DD7C(pa->vz, pa->pad)) << 6;
    }

    D_8014039E_geomScreen = 0x1E0;
    D_801403C8_camHeight = 0x40;
    D_801403CC_camDist = 0x300;
    px = p->x;
    py = p->y << 2;
    pz = p->z;

    if (flag) {
        ang = p->heading - ((p->angle0 + p->angle1) << 6);
        cur = D_80140448_camHeading[id];
        d = ang - cur;
        m = d & 0x3FFFF;
        if (m & 0x20000) {
            m = -m & 0x3FFFF;
        }

        m >>= 4;

        if (m < 0x10) {
            m = 0x10;
        }

        if (m >= 0x4000) {
            m = 0x4000;
        }

        if (d & 0x20000) {
            D_80140448_camHeading[id] = cur - m;
            if (!((ang - D_80140448_camHeading[id]) & 0x20000)) {
                D_80140448_camHeading[id] = ang;
            }
        } else {
            D_80140448_camHeading[id] = cur + m;
            if ((ang - D_80140448_camHeading[id]) & 0x20000) {
                D_80140448_camHeading[id] = ang;
            }
        }

        r.vx = D_80140368_camPitch[id] >> 8;
        r.vy = (D_80140448_camHeading[id] >> 6) & 0xFFF;
        r.vz = 0;

        if (tf) {
            r.vy ^= 0x800;
        }

        RotMatrix(&r, &D_80142C08_viewMatrix);
        r.vx = 0;
        r.vy = 0;
        r.vz = D_801403CC_camDist;
        ApplyMatrix(&D_80142C08_viewMatrix, &r, &v);
        { s32 q = py - 0x400; t = q - Ski_GetTerrainHeight_80117324((px >> 10) - v.vx, (pz >> 10) - v.vz); }
        if (t < 0) {
            t = 0;
        }

        if (t > 0x3FFFF) {
            t = 0x40000;
        }

        t = (t >> 2) + 0x2200;
        cur2 = D_80140368_camPitch[id];
        d2 = t - cur2;
        if (d2 >= 0) {
            D_80140368_camPitch[id] = cur2 + (0x20 + (d2 >> 3));
            if (t - D_80140368_camPitch[id] < 0) {
                D_80140368_camPitch[id] = t;
            }
        } else {
            D_80140368_camPitch[id] = cur2 + (-0x10 + (d2 >> 4));
            if (t - D_80140368_camPitch[id] >= 0) {
                D_80140368_camPitch[id] = t;
            }
        }
    }

    r.vx = D_80140368_camPitch[id] >> 8;
    r.vy = -(D_80140448_camHeading[id] >> 6);
    r.vz = 0;

    if (tf) {
        r.vy ^= 0x800;
    }

    RotMatrix(&r, &D_80142C08_viewMatrix);
    w.vx = 0x2400;
    w.vz = 0x2000;
    w.vy = 0x2400;
    ScaleMatrix(&D_80142C08_viewMatrix, &w);
    v.vx = px;
    v.vy = py;
    v.vz = pz;
    ApplyMatrixLV(&D_80142C08_viewMatrix, &v, &w);
    D_80142C08_viewMatrix.t[0] = -w.vx / 1024;
    D_80142C08_viewMatrix.t[1] = -w.vy / 1024 + D_801403C8_camHeight * 2;
    D_80142C08_viewMatrix.t[2] = -w.vz / 1024 + D_801403CC_camDist * 2;
    D_80144E40_modelViewTrans.t[0] = -w.vx / 512;
    D_80144E40_modelViewTrans.t[1] = -w.vy / 512 + D_801403C8_camHeight * 4;
    D_80144E40_modelViewTrans.t[2] = -w.vz / 512 + D_801403CC_camDist * 4;
    s = D_8014039E_geomScreen + (0xC00 - D_801403CC_camDist);
    D_80140358_camX = px + D_80142C08_viewMatrix.m[2][0] * s / 8;
    D_8014035C_camY = py + D_80142C08_viewMatrix.m[2][1] * s / 8;
    D_80140360_camZ = pz + D_80142C08_viewMatrix.m[2][2] * s / 8;
}
