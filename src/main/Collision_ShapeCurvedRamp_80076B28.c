#include "ctx.h"

typedef struct StructA {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 padA[0x24 - 0xA];
    s16 unk24;
    s16 unk26;
} StructA;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Pl;

typedef struct StructC {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} StructC;

typedef struct {
    s32 x;
    s32 z;
} XZ;

extern Pl *D_800B2194_collisionPos;
extern s32 Ground_CurvedRampHeight_8004F9A4(StructA *, Pl *, StructC *, XZ *);
extern void Ground_CurvedRampCentre_8004FE68(StructA *, XZ *);
extern s32 func_800303E0(s32);

// // Cylinder sub-shapes 0x46-0x49 (curved ramps): height from Ground_CurvedRampHeight_8004F9A4 around the corner Ground_CurvedRampCentre_8004FE68 gives; pushes off the curved band (radius sizeX ± unk24) or reports its top in out->unkC.
s32 Collision_ShapeCurvedRamp_80076B28(StructA *arg0, StructC *arg1, StructC *arg2) {
    XZ p;
    XZ q;
    s32 h;
    s32 dist;
    s32 r1;
    s32 r2;
    s32 d;
    s32 m;
    s32 t;
    s32 k;
    s32 dx;
    s32 dz;
    s32 nx;
    s32 nz;

    h = Ground_CurvedRampHeight_8004F9A4(arg0, D_800B2194_collisionPos, arg1, &q);
    if (h < 0) {
        return 0;
    }
    h = arg0->unk2 - h;
    if (D_800B2194_collisionPos->y < h + 0x40) {
        return 0;
    }
    Ground_CurvedRampCentre_8004FE68(arg0, &p);
    r1 = arg0->unk6 - arg0->unk24;
    dx = arg0->unk24;
    r2 = dx + arg0->unk6;
    dist = func_800303E0((p.x - D_800B2194_collisionPos->x) * (p.x - D_800B2194_collisionPos->x) + (p.z - D_800B2194_collisionPos->z) * (p.z - D_800B2194_collisionPos->z));
    if (dist == 0) {
        dist = 1;
    }
    if ((r2 - dist < 0 ? dist - r2 : r2 - dist) <= r1) {
        if (arg0->unk26 < arg0->unk8) {
            m = arg0->unk26;
        } else {
            m = arg0->unk8;
        }
        t = D_800B2194_collisionPos->y - arg1->unk8;
        if (t < arg0->unk2 && arg0->unk2 - m < D_800B2194_collisionPos->y) {
            arg2->unkC = arg0->unk2 - t;
            return 1;
        }
        return 0;
    }
    if (dist < r2) {
        k = r2 - r1 - arg1->unk0;
        dx = D_800B2194_collisionPos->x - p.x;
        nx = k * dx / dist;
        dz = D_800B2194_collisionPos->z - p.z;
        nz = k * dz / dist;
        if (nx == dx && nz == dz) {
            if (p.x < D_800B2194_collisionPos->x) {
                nx--;
            } else {
                nx++;
            }
            if (D_800B2194_collisionPos->z > p.z) {
                nz--;
            } else {
                nz++;
            }
        }
    } else {
        k = r2 + r1 + arg1->unk0;
        dx = D_800B2194_collisionPos->x - p.x;
        nx = k * dx / dist;
        dz = D_800B2194_collisionPos->z - p.z;
        nz = k * dz / dist;
        if (nx == dx && nz == dz) {
            if (p.x < D_800B2194_collisionPos->x) {
                nx++;
            } else {
                nx--;
            }
            if (D_800B2194_collisionPos->z > p.z) {
                nz++;
            } else {
                nz--;
            }
        }
    }
    ((s32 *)arg2)[0] = p.x + nx - D_800B2194_collisionPos->x;
    ((s32 *)arg2)[2] = p.z + nz - D_800B2194_collisionPos->z;
    return 1;
}
