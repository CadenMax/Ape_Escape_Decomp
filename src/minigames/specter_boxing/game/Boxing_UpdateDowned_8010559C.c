#include "ctx.h"
#include "boxer.h"
#include "libgte.h"
#include "boxing.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern s16 D_8012CD10_basePose4X[];
s16 D_8012CD12_basePose4Y[] = {
    0, 192, 0, 0, 0, 0, 0, -10, 16, -32, 0, 10, 24, -32, 0, -2, 64, -4, 0, 2, 74, -4, 0, -40, 64, -128, 0, 40, 64,
    -128, 0, -24, 28, -88, 0, 24, -28, -88, 0, 0, 0, 256, 0, 256, 0, 256, 0, 0, 0, 0, 0,
};

// Data other files use too (declared in their headers), defined in the file that owns it.
// Ends here: Boxing_UpdateDowned_8010559C reads [0x10] to [0x12] past it, which are D_8012CD10_basePose4X and the
// first two halfwords of D_8012CD12_basePose4Y (separate objects the other code reads by those names).
s16 D_8012CCF0_basePose[] = { -928, 32, 192, 0, 0, -116, 0, 0, 96, -32, 128, 0, -96, -32, 128, 0 };

static __inline__ s16 angdiff(s32 a, s16 b) {
    s16 r;

    b -= a;
    if (b & 0x800) {
        r = b | 0xF000;
    } else {
        r = b & 0xFFF;
    }

    return r;
}

void Boxing_UpdateDowned_8010559C(Boxer *o) {
    MATRIX m;
    SVECTOR v;
    SVECTOR r;
    // never used: reserves its bytes of the frame, which the other locals' stack offsets need; needed for the byte match
    SVECTOR pad;
    s16 n;
    s16 s;
    u8 *p;
    u8 *q;
    u8 *q2;
    s16 a;
    s16 b;
    s32 k;
    s16 d;
    s32 t;
    s32 mm;
    s32 u;
    s32 w;
    s32 u2;
    s32 w2;

    if (o->downTimer < 0x1F5) {
        r.vx = 0;
        r.vy = o->facing;
        r.vz = 0;
        RotMatrix(&r, &m);
        ApplyMatrixSV(&m, &o->pose[1], &v);
        n = 0;

        if (o->x + v.vx < -0x154) {
            v.vx = -0x154 - o->x;
            n = 1;
        }

        if (o->x + v.vx > 0x154) {
            v.vx = 0x154 - o->x;
            n++;
        }

        if (o->z + v.vz < -0x154) {
            v.vz = -0x154 - o->z;
            n++;
        }

        if (o->z + v.vz > 0x154) {
            v.vz = 0x154 - o->z;
            n++;
        }

        if (n) {
            r.vx = 0;
            r.vy = -o->facing;
            r.vz = 0;
            RotMatrix(&r, &m);
            ApplyMatrixSV(&m, &v, &o->pose[1]);
        }

        s = o->damageBuildup >> 6;
        if (s > 0x100) {
            s = 0x100;
        }

        if (s < 0x40) {
            s = 0x40;
        }

        o->phaseStep += (s - o->phaseStep) >> 4;
        o->pose[16].vz = o->phase += o->phaseStep;

        if (o->flags & BOXER_FLAG_COUNTED_OUT) {
            k = *(s16 *)o->anim << 7;
            o->animFrame += 0x73;
            if (o->animFrame >= k) {
                if (!(o->flags & BOXER_FLAG_KO_LIE)) {
                    if (o->anim == D_80135D84_anims + ((s32 *)D_80135D84_anims)[4] || o->anim == D_80135D84_anims + ((s32 *)D_80135D84_anims)[5]) {
                        o->anim = D_80135D84_anims + ((s32 *)D_80135D84_anims)[7];
                    } else if (o->anim == D_80135D84_anims + ((s32 *)D_80135D84_anims)[6]) {
                        o->anim = D_80135D84_anims + ((s32 *)D_80135D84_anims)[8];
                    } else {
                        o->anim = D_80135D84_anims + ((s32 *)D_80135D84_anims)[1];
                    }

                    o->animFrame = 0;
                    o->flags |= BOXER_FLAG_KO_LIE;
                } else {
                    if (!(o->flags & BOXER_FLAG_KO_STILL)) {
                        Boxing_PlaySE_80112038(0xC);
                    }

                    o->animFrame = k - 0x80;
                    o->flags |= BOXER_FLAG_KO_STILL;
                }
            }
        } else {
            if (o->knockdownBuildup < 0x4268) {
                q = D_80135D84_anims + ((s32 *)D_80135D84_anims)[4];
            } else {
                q = D_80135D84_anims + ((s32 *)D_80135D84_anims)[5];
            }

            q2 = D_80135D84_anims + ((s32 *)D_80135D84_anims)[6];
            a = *(u16 *)q;
            b = *(u16 *)q2;

            if (D_80135D08_gameFlags & 0xD00) {
                {
                    s32 z = o->damageBuildup;
                    t = (a + b + 8) << 7;
                    if (t < z * 2) {
                        o->damageBuildup = t >> 1;
                    }
                }
            }

            k = o->damageBuildup * 2;
            if (k < (a + b + 8) << 7) {
                if (k < (b + 8) << 7) {
                    o->anim = q2;

                    if (k < 0x400) {
                        o->animFrame = (b << 7) - 1;
                    } else {
                        o->animFrame = ((b + 8) << 7) - (s16)(k + 1);
                    }
                } else {
                    o->anim = q;
                    o->animFrame = ((a + b + 8) << 7) - (s16)(k + 1);
                }
            } else {
                p = D_80135D84_anims + ((s32 *)D_80135D84_anims)[2];
                o->anim = p;
                k = o->downAnimClock + (o->downAnimClock >> 1);
                k %= *(s16 *)p << 7;
                o->animFrame = k;
            }
        }
    } else {
        o->anim = D_80135D84_anims + ((s32 *)D_80135D84_anims)[1];
        s = o->damageBuildup >> 6;
        if (s > 0x100) {
            s = 0x100;
        }

        if (s < 0x40) {
            s = 0x40;
        }

        o->phaseStep += (s - o->phaseStep) >> 4;
        o->pose[16].vz = o->phase += o->phaseStep;
        o->pose[0].vx -= o->pose[0].vx >> 4;
        o->pose[0].vy += angdiff((u16)o->pose[0].vy, o->fallAngle) >> 4;
        o->fallVelX -= o->fallVelX / 32;
        o->fallVelZ -= o->fallVelZ / 32;
        o->fallVelY += 0x14;
        o->pose[1].vx += o->fallVelX / 16;
        o->pose[1].vz += o->fallVelZ / 16;
        o->pose[1].vy += o->fallVelY / 16;
        if (o->pose[1].vy > 0) {
            o->fallVelY = -(o->fallVelY >> 1) + 4;
            if (o->fallVelY > 0) {
                o->fallVelY = 0;
            }

            o->fallVelZ = 0;
            o->fallVelX = 0;
            o->pose[1].vy = 0;
        }

        o->pose23VelY += 0x20;
        o->pose[2].vx += (0x60 - o->pose[2].vx) >> 4;
        o->pose[3].vx += (-0x60 - o->pose[3].vx) >> 4;
        o->pose[2].vz += (0x80 - o->pose[2].vz) >> 4;
        o->pose[3].vz += (0x80 - o->pose[3].vz) >> 4;
        o->pose[2].vy -= (o->pose23VelY - o->fallVelY * 2) / 16;
        o->pose[3].vy -= (o->pose23VelY - o->fallVelY * 2) / 16;
        if (o->pose[2].vy + o->pose[3].vy < -0x1F) {
            o->pose23VelY = -(o->pose23VelY >> 1) + 4;
            if (o->pose23VelY > 0) {
                o->pose23VelY = 0;
            }
        }

        if (o->pose[2].vy < -0x10) {
            o->pose[2].vy = -0x10;
        }

        if (o->pose[3].vy < -0x10) {
            o->pose[3].vy = -0x10;
        }

        s = o->pose23VelY + (D_8012CD10_basePose4X[0] - (o->headSwayY >> 4));
        if (s < o->pose[1].vy * 16) {
            s = o->pose[1].vy * 16;
        }

        o->pose[4].vx = angdiff((u16)o->pose[4].vx, s) >> 3;
        o->pose[4].vy = D_8012CD12_basePose4Y[0] + (o->headSwayX >> 4);
        o->blowPose4Z -= o->blowPose4Z >> 5;
        o->pose[4].vz = angdiff(0, o->blowPose4Z) >> 4;
        s = (s < 0) ? -s : s;
        if (s > 0x80) {
            s = 0x80;
        }

        mm = o->headSwayY * s;
        o->pose[5].vx = D_8012CCF0_basePose[0x10] + o->headSwayX;
        o->pose[5].vy = D_8012CCF0_basePose[0x11] + mm / 128;
        o->pose[5].vz = D_8012CCF0_basePose[0x12] + (o->headSwayZ >> 3) - (Boxing_Hypot_80111B30(o->headSwayX, o->headSwayY) >> 3);
        o->pose8VelZ += 0x10;
        o->pose9VelZ += 0x10;
        o->pose8VelX -= o->pose8VelX / 16;
        o->pose9VelX -= o->pose9VelX / 16;
        o->pose8VelY -= o->pose8VelY / 16;
        o->pose9VelY -= o->pose9VelY / 16;
        o->pose[8].vx += o->pose8VelX / 16;
        o->pose[8].vy += o->pose8VelY / 16;
        o->pose[9].vx += o->pose9VelX / 16;
        o->pose[9].vy += o->pose9VelY / 16;
        o->pose[8].vz -= (o->pose8VelZ - o->pose23VelY / 2) / 16;
        o->pose[9].vz -= (o->pose9VelZ - o->pose23VelY / 2) / 16;
        if (o->pose[8].vz < o->pose[1].vy - 0x10) {
            o->pose[8].vz = o->pose[1].vy - 0x10;
            o->pose8VelZ = -(o->pose8VelZ >> 1) + 4;
            if (o->pose8VelZ > 0) {
                o->pose8VelZ = 0;
            }
        }

        if (o->pose[9].vz < o->pose[1].vy - 0x10) {
            o->pose[9].vz = o->pose[1].vy - 0x10;
            o->pose9VelZ = -(o->pose9VelZ >> 1) + 4;
            if (o->pose9VelZ > 0) {
                o->pose9VelZ = 0;
            }
        }

        d = Boxing_Length3_801109D0(o->pose[8].vx, o->pose[8].vy, o->pose[8].vz);
        if (d > 0x80) {
            o->pose[8].vx = (o->pose[8].vx << 7) / d;
            o->pose[8].vy = (o->pose[8].vy << 7) / d;
            o->pose[8].vz = (o->pose[8].vz << 7) / d;
        }

        d = Boxing_Length3_801109D0(o->pose[9].vx, o->pose[9].vy, o->pose[9].vz);
        if (d > 0x80) {
            o->pose[9].vx = (o->pose[9].vx << 7) / d;
            o->pose[9].vy = (o->pose[9].vy << 7) / d;
            o->pose[9].vz = (o->pose[9].vz << 7) / d;
        }

        o->pose12VelZ += 0x10;
        o->pose13VelZ += 0x10;
        o->pose12VelX -= o->pose12VelX / 16;
        o->pose12VelY -= o->pose12VelY / 16;
        o->pose13VelX -= o->pose13VelX / 16;
        o->pose13VelY -= o->pose13VelY / 16;
        o->pose[12].vz -= (o->pose12VelZ - o->fallVelY) / 16;
        o->pose[13].vz -= (o->pose13VelZ - o->fallVelY) / 16;
        u = o->pose12VelX / 16;
        w = o->pose12VelY / 16;
        o->pose[12].vx -= u;
        o->pose[10].vx -= u;
        o->pose[12].vy -= w;
        o->pose[10].vy -= w;
        u2 = o->pose13VelX / 16;
        w2 = o->pose13VelY / 16;
        o->pose[13].vx -= u2;
        o->pose[11].vx -= u2;
        o->pose[13].vy -= w2;
        o->pose[11].vy -= w2;
        if (o->pose[1].vy - o->pose[12].vz > 0) {
            o->pose12VelZ = -(o->pose12VelZ >> 1) + 4;
            if (o->pose12VelZ > 0) {
                o->pose12VelZ = 0;
            }

            o->pose12VelY = 0;
            o->pose12VelX = 0;
            o->pose[12].vz = o->pose[1].vy;
        }

        if (o->pose[1].vy - o->pose[13].vz > 0) {
            o->pose13VelZ = -(o->pose13VelZ >> 1) + 4;
            if (o->pose13VelZ > 0) {
                o->pose13VelZ = 0;
            }

            o->pose13VelY = 0;
            o->pose13VelX = 0;
            o->pose[13].vz = o->pose[1].vy;
        }

        o->pose[10].vz = o->pose[12].vz + 0x20;
        o->pose[10].vy = o->pose[12].vy;
        o->pose[11].vz = o->pose[13].vz + 0x20;
        o->pose[11].vy = o->pose[13].vy;
        d = Boxing_Length3_801109D0(o->pose[12].vx, o->pose[12].vy, o->pose[12].vz);
        if (d > 0x80) {
            o->pose[12].vx = (o->pose[12].vx << 7) / d;
            o->pose[12].vy = (o->pose[12].vy << 7) / d;
            o->pose[12].vz = (o->pose[12].vz << 7) / d;
            o->pose[10].vx = (o->pose[10].vx << 7) / d;
            o->pose[10].vy = (o->pose[10].vy << 7) / d;
            o->pose[10].vz = (o->pose[10].vz << 7) / d;
        }

        d = Boxing_Length3_801109D0(o->pose[13].vx, o->pose[13].vy, o->pose[13].vz);
        if (d > 0x80) {
            o->pose[13].vx = (o->pose[13].vx << 7) / d;
            o->pose[13].vy = (o->pose[13].vy << 7) / d;
            o->pose[13].vz = (o->pose[13].vz << 7) / d;
            o->pose[11].vx = (o->pose[11].vx << 7) / d;
            o->pose[11].vy = (o->pose[11].vy << 7) / d;
            o->pose[11].vz = (o->pose[11].vz << 7) / d;
        }

        o->pose[14].vx += angdiff((u16)o->pose[14].vx, -0x100) >> 3;
        o->pose[15].vx += angdiff((u16)o->pose[15].vx, -0x100) >> 3;
        o->pose[14].vz += angdiff((u16)o->pose[14].vz, -0x100) >> 3;
        o->pose[15].vz += angdiff((u16)o->pose[15].vz, 0x100) >> 3;
    }
}
