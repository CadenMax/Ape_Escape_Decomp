#include "ctx.h"
#include "skiracer.h"

typedef struct {
    s32 x;                              // racer x
    s32 z;                              // racer z
    s32 y;                              // racer y << 2
    s32 unkC;                           // terrain height under the racer (<< 2), bilinear from the height map (Ski_UpdateRacer_80112690)
    s32 unk10;                          // racer ySpring - y (the spring-follower offset)
    u16 heading;                        // racer heading >> 8
    s16 unk16;
    s16 angleSmooth0;                   // racer angleSmooth0 (wrapped to +-0x200)
    s16 angleSmooth1;                   // racer angleSmooth1 (wrapped to +-0x200)
    s16 angleAvg;                       // (angle0 + angle1) / 2
    u16 push0;                          // racer push0 scaled by 1 + (pushBoost & 0x7FFF) / 512 while pushBoost & 0x8000; in split screen, a racer not in first place adds itself >> 4 (boost) or >> 2 (no boost)
    u16 push1;                          // racer push1, scaled the same way
    u8 pad22[2];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    u16 unk30;
} Obj;

typedef struct {
    s16 v[0x2C];
} Pose;

typedef struct {
    u32 tag;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    u32 xy0;
    s16 uv0;
    u16 clut;
    u32 xy1;
    s16 uv1;
    u16 tpage;
    u32 xy2;
    s16 uv2;
    u16 pad2;
    u32 xy3;
    s16 uv3;
    u16 pad3;
} FT4;

typedef struct {
    u32 tag;
    u32 rgb0;
    u32 xy0;
    u16 uv0;
    u16 clut;
    u32 rgb1;
    u32 xy1;
    u16 uv1;
    u16 tpage;
    u32 rgb2;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 rgb3;
    u32 xy3;
    u16 uv3;
    u16 pad3;
} GT4;

extern Pose D_80138678_basePose;
extern s16 D_8013906C_sinTable[];
extern SkiRacer D_80141E30_racers[];
extern MATRIX D_80142C08_viewMatrix;

extern s16 D_8014039E_geomScreen;
extern u32 *D_801403A4_curOt;
extern s16 D_801403E2_raceFrame;
extern u16 D_801403F8_raceFlags;
extern s16 D_80140412_geomOffsetX;
extern s16 D_80140414_geomOffsetY;
extern s16 D_80140460_modelPrimWords;
extern u8 *D_80140464_modelPrimCursor;
extern s32 D_80140468_modelViewX;
extern s32 D_8014046C_modelViewZ;

extern s16 Ski_DrawModel_8010F374(s16, s32, s32, s32, s32, Pose *, u32 *);
extern s32 Ski_GetTerrainHeight_80117324(s16 px, s16 pz);
extern s32 Ski_Atan2_8011DD7C(s32, s32);
extern s32 Ski_Dist2D_8011EDE0(s32, s32);
extern void ClearOTag(u32 *, s32);
extern void AddPrim(u32 *, void *);
extern void AddPrims(u32 *, void *, void *);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern void SetGeomOffset(s32, s32);
extern void SetGeomScreen(s32);

// sine / cosine lookups; COS truncates its angle to s16 first, as the target does
#define SIN(a) D_8013906C_sinTable[(a) & 0x3FF]
#define COS(a) D_8013906C_sinTable[((s16)(a) + 0x100) & 0x3FF]

// Draws racer idx: poses it from D_80138678_basePose and the racer's motion, draws its character model (Ski_DrawModel), sets its loop-sound panAngle/camDist from the model's view position, then adds the terrain-hugging FT4 quads under it
void Ski_DrawRacer_8011028C(Obj *obj, s16 idx, SVECTOR (*hist)[4], u32 *work, s16 slot, Pose *pose) {
    SVECTOR v;
    SVECTOR w;
    s32 sz[2];
    s32 sz2[2];
    s16 dz;
    s16 dx;
    s16 res;
    SVECTOR *cur;
    s32 ang;
    s32 rel;
    SVECTOR *prev;
    s32 t;

    cur = hist[D_801403E2_raceFrame & 7];
    cur[2].pad = 0;
    cur[0].pad = 0;
    {
        s32 z4 = obj->angleAvg * 4;
        dz = z4 - obj->angleSmooth0 * 4;
        dx = z4 - obj->angleSmooth1 * 4;
        ang = (s16)(obj->heading ^ 0x200) << 2;
        rel = ang - z4;
    }

    if (slot == 0) {
        s16 a;
        s16 b;

        *pose = D_80138678_basePose;
        pose->v[5] -= obj->angleAvg * 2;
        pose->v[0x19] = dz;
        pose->v[0x1D] = dx;
        pose->v[0x11] = dz >> 4;
        pose->v[0x15] = dx >> 4;
        a = obj->unk16 - 0x100;
        pose->v[0x12] = -a;
        pose->v[0x20] = (a >> 2) + 0x10;
        pose->v[0x24] = -0x10 - (a >> 2);
        pose->v[0] -= a * 2;
        pose->v[0x16] = a;
        pose->v[4] += a + (a >> 1);
        pose->v[0x10] += a * 2;
        pose->v[0x14] += a * 2;
        pose->v[9] -= a * 2;
        pose->v[0xD] += a * 2;
        pose->v[0xA] -= a;
        pose->v[0xE] += a;
        pose->v[0x21] -= obj->unk10 >> 8;
        pose->v[0x25] -= obj->unk10 >> 8;
        b = obj->unk2A >> 5;
        pose->v[2] += b;
        pose->v[1] -= b;
        pose->v[5] += b;
        pose->v[0x12] += b;
        // pairs listed in swapped order: the scheduler emits them back in the target's order
        pose->v[0x10] -= b >> 1;
        pose->v[0x16] += b;
        pose->v[0x14] += b >> 1;
        pose->v[0x20] -= b >> 3;
        pose->v[0x24] -= b >> 3;
        pose->v[8] -= b + b;
        pose->v[0xC] += b + b;
        pose->v[0xA] += b + b;
        pose->v[0xE] += b + b;
        b = abs(obj->unk2A >> 8);
        pose->v[0x21] -= b;
        pose->v[0x25] -= b;
        pose->v[0x18] -= obj->unk24;
        pose->v[0x1C] -= obj->unk26;
        pose->v[0x1A] += obj->unk28;
        pose->v[0x1E] += obj->unk28;
        pose->v[0x21] += obj->unk28 >> 4;
        pose->v[0x25] -= obj->unk28 >> 4;
        pose->v[0x10] += pose->v[0x21] * 8;
        pose->v[0x14] += pose->v[0x25] * 8;
        pose->v[0x28] = obj->push0 * ((D_801403E2_raceFrame & 3) + 1);
        pose->v[0x29] = obj->push1 * ((D_801403E2_raceFrame & 3) + 1);
        pose->v[0x2A] = obj->unk30;
    }

    ClearOTag(work, 0x40);
    SetGeomScreen(D_8014039E_geomScreen);
    SetGeomOffset(D_80140412_geomOffsetX, D_80140414_geomOffsetY);
    res = Ski_DrawModel_8010F374(D_80141E30_racers[idx].character, obj->x, obj->y, obj->z, rel, pose, work);
    {
        s32 k = -0x1000;

        // loading D_8014046C_modelViewZ first gives the target's load order
        t = D_8014046C_modelViewZ;
        t = Ski_Atan2_8011DD7C(D_80140468_modelViewX, k - abs(t));
        if (t & 0x800) {
            t |= k;
        } else {
            t &= 0xFFF;
        }

        D_80141E30_racers[idx].loopSounds[slot]->panAngle = t;

        if (D_801403F8_raceFlags & 0x200) {
            D_80141E30_racers[idx].loopSounds[slot]->camDist = -1;
        } else {
            D_80141E30_racers[idx].loopSounds[slot]->camDist = Ski_Dist2D_8011EDE0(D_80140468_modelViewX, D_8014046C_modelViewZ);
        }
    }

    if (res == 0) {
        return;
    }

    if (res > 0) {
        s16 d = res - D_8014039E_geomScreen / 2;

        if (d < 0) {
            d = 0;
        } else if (d >= 0x2000) {
            d = 0x1FFF;
        }

        AddPrims(D_801403A4_curOt + (0x41D - (d >> 3)), work, work + 0x3F);
    }

    SetRotMatrix(&D_80142C08_viewMatrix);
    SetTransMatrix(&D_80142C08_viewMatrix);
    SetGeomScreen(D_8014039E_geomScreen);
    SetGeomOffset(D_80140412_geomOffsetX, D_80140414_geomOffsetY);

    if (res < D_8014039E_geomScreen + 0x800) {
        // do/while(0) with breaks: the loop weighting is what gives the target's register choices
        do {
            s16 cx;
            s16 cz;
            s16 hw;
            s32 c;
            s32 s;
            s32 r;
            s32 l;
            s16 x1;
            s16 z1;
            s32 ox;
            s32 oz;
            s32 px;
            s32 pz;
            s16 ax;
            s16 az;
            s16 k;
            s16 c2;
            s16 s2;
            s32 r2;
            s16 bx;
            s16 bz;
            s16 qx;
            s16 qz;

            D_80140460_modelPrimWords += 6;
            if (D_80140460_modelPrimWords > 0x800) {
                break;
            }

            hw = (obj->unkC - obj->y) / 1024;
            cx = obj->x / 1024 + hw / 2;
            cz = hw + obj->z / 1024;
            r = (s16)(obj->unk16 - 0x40);
            {
                s16 a = -(rel >> 2);
                c = D_8013906C_sinTable[(a + 0x100) & 0x3FF];
                s = D_8013906C_sinTable[a & 0x3FF];
            }

            l = (s16)(hw + 0x400);
            ox = (c * r) >> 13;
            oz = (s * r) >> 13;
            px = (c * l) >> 15;
            pz = (s * l) >> 15;
            v.vx = cx + ox;
            v.vz = cz + oz;
            v.vy = Ski_GetTerrainHeight_80117324(v.vx, v.vz) >> 10;
            x1 = cx + 0x10;
            z1 = cz + 0x20;
            gte_ldv0(&v);
            gte_rtps();
            v.vx = cx - ox;
            v.vz = cz - oz;
            gte_stsxy(&((FT4 *)D_80140464_modelPrimCursor)->xy2);
            gte_stsz(&sz[0]);
            v.vy = Ski_GetTerrainHeight_80117324(v.vx, v.vz) >> 10;
            gte_ldv0(&v);
            gte_rtps();
            v.vx = x1 + px;
            v.vz = z1 + pz;
            gte_stsxy(&((FT4 *)D_80140464_modelPrimCursor)->xy3);
            gte_stsz(&sz[1]);
            v.vy = Ski_GetTerrainHeight_80117324(v.vx, v.vz) >> 10;
            gte_ldv0(&v);
            gte_rtps();
            v.vx = x1 - px;
            v.vz = z1 - pz;
            gte_stsxy(&((FT4 *)D_80140464_modelPrimCursor)->xy0);
            v.vy = Ski_GetTerrainHeight_80117324(v.vx, v.vz) >> 10;
            gte_ldv0(&v);
            gte_rtps();
            sz[0] = (((sz[0] + sz[1]) >> 2) - D_8014039E_geomScreen / 2 + 0x20) >> 3;
            if (sz[0] < 0) {
                sz[0] = 0;
            } else if (sz[0] >= 0x400) {
                sz[0] = 0x3FF;
            }

            gte_stsxy(&((FT4 *)D_80140464_modelPrimCursor)->xy1);
            ((FT4 *)D_80140464_modelPrimCursor)->uv0 = 0x8280;
            ((FT4 *)D_80140464_modelPrimCursor)->uv1 = 0x82BF;
            ((FT4 *)D_80140464_modelPrimCursor)->uv2 = 0xBF80;
            ((FT4 *)D_80140464_modelPrimCursor)->uv3 = 0xBFBF;
            ((FT4 *)D_80140464_modelPrimCursor)->tpage = 0x55;
            ((FT4 *)D_80140464_modelPrimCursor)->clut = 0x7825;
            ((FT4 *)D_80140464_modelPrimCursor)->code = 0x2F;
            (D_80140464_modelPrimCursor)[3] = 9;
            AddPrim(D_801403A4_curOt + (0x41D - sz[0]), D_80140464_modelPrimCursor);
            D_80140464_modelPrimCursor += sizeof(FT4);

            if (obj->y == obj->unkC) {
                break;
            }

            D_80140460_modelPrimWords += 0xC;
            if (D_80140460_modelPrimWords > 0x800) {
                break;
            }

            c2 = SIN((rel >> 2) + 0x100);
            r2 = (s16)(obj->unk16 + 0x80);
            ax = (c2 * r2) >> 14;
            c2 >>= 6;
            s2 = COS((rel >> 2) + 0x100);
            az = (s2 * r2) >> 14;
            s2 >>= 6;
            k = (rel + dz) >> 2;
            bx = D_8013906C_sinTable[k & 0x3FF] >> 5;
            bz = D_8013906C_sinTable[(k + 0x100) & 0x3FF] >> 5;
            qx = cx + ax;
            qz = cz + az;
            v.vx = bx + qx;
            v.vz = bz + qz;
            v.vy = Ski_GetTerrainHeight_80117324(v.vx, v.vz) >> 10;
            gte_ldv0(&v);
            gte_rtps();
            v.vx -= c2;
            v.vz -= s2;
            gte_stsxy(&((FT4 *)D_80140464_modelPrimCursor)->xy0);
            gte_stsz(&sz[0]);
            gte_ldv0(&v);
            gte_rtps();
            qx -= bx;
            qz -= bz;
            v.vx = qx;
            v.vz = qz;
            gte_stsxy(&((FT4 *)D_80140464_modelPrimCursor)->xy1);
            v.vy = Ski_GetTerrainHeight_80117324(v.vx, v.vz) >> 10;
            gte_ldv0(&v);
            gte_rtps();
            v.vx -= c2;
            v.vz -= s2;
            gte_stsxy(&((FT4 *)D_80140464_modelPrimCursor)->xy2);
            gte_stsz(&sz[0]);
            gte_ldv0(&v);
            gte_rtps();
            sz[0] = (((sz[0] + sz[1]) >> 2) - D_8014039E_geomScreen / 2 + 0x20) >> 3;
            if (sz[0] < 0) {
                sz[0] = 0;
            } else if (sz[0] >= 0x400) {
                sz[0] = 0x3FF;
            }

            gte_stsxy(&((FT4 *)D_80140464_modelPrimCursor)->xy3);
            ((FT4 *)D_80140464_modelPrimCursor)->uv0 = 0x82C0;
            ((FT4 *)D_80140464_modelPrimCursor)->uv1 = 0x82DF;
            ((FT4 *)D_80140464_modelPrimCursor)->uv2 = 0xBFC0;
            ((FT4 *)D_80140464_modelPrimCursor)->uv3 = 0xBFDF;
            ((FT4 *)D_80140464_modelPrimCursor)->tpage = 0x55;
            ((FT4 *)D_80140464_modelPrimCursor)->clut = 0x7825;
            ((FT4 *)D_80140464_modelPrimCursor)->code = 0x2F;
            (D_80140464_modelPrimCursor)[3] = 9;
            AddPrim(D_801403A4_curOt + (0x41D - sz[0]), D_80140464_modelPrimCursor);
            k = (rel + dx) >> 2;
            bx = D_8013906C_sinTable[k & 0x3FF] >> 5;
            bz = D_8013906C_sinTable[(k + 0x100) & 0x3FF] >> 5;
            qx = cx - ax;
            qz = cz - az;
            D_80140464_modelPrimCursor += sizeof(FT4);
            v.vx = bx + qx;
            v.vz = bz + qz;
            v.vy = Ski_GetTerrainHeight_80117324(v.vx, v.vz) >> 10;
            gte_ldv0(&v);
            gte_rtps();
            v.vx += c2;
            v.vz += s2;
            gte_stsxy(&((FT4 *)D_80140464_modelPrimCursor)->xy0);
            gte_stsz(&sz[0]);
            gte_ldv0(&v);
            gte_rtps();
            qx -= bx;
            qz -= bz;
            v.vx = qx;
            v.vz = qz;
            gte_stsxy(&((FT4 *)D_80140464_modelPrimCursor)->xy1);
            v.vy = Ski_GetTerrainHeight_80117324(v.vx, v.vz) >> 10;
            gte_ldv0(&v);
            gte_rtps();
            v.vx += c2;
            v.vz += s2;
            gte_stsxy(&((FT4 *)D_80140464_modelPrimCursor)->xy2);
            gte_stsz(&sz[0]);
            gte_ldv0(&v);
            gte_rtps();
            sz[0] = (((sz[0] + sz[1]) >> 2) - D_8014039E_geomScreen / 2 + 0x20) >> 3;
            if (sz[0] < 0) {
                sz[0] = 0;
            } else if (sz[0] >= 0x400) {
                sz[0] = 0x3FF;
            }

            gte_stsxy(&((FT4 *)D_80140464_modelPrimCursor)->xy3);
            ((FT4 *)D_80140464_modelPrimCursor)->uv0 = 0x82C0;
            ((FT4 *)D_80140464_modelPrimCursor)->uv1 = 0x82DF;
            ((FT4 *)D_80140464_modelPrimCursor)->uv2 = 0xBFC0;
            ((FT4 *)D_80140464_modelPrimCursor)->uv3 = 0xBFDF;
            ((FT4 *)D_80140464_modelPrimCursor)->tpage = 0x55;
            ((FT4 *)D_80140464_modelPrimCursor)->clut = 0x7825;
            ((FT4 *)D_80140464_modelPrimCursor)->code = 0x2F;
            (D_80140464_modelPrimCursor)[3] = 9;
            AddPrim(D_801403A4_curOt + (0x41D - sz[0]), D_80140464_modelPrimCursor);
            D_80140464_modelPrimCursor += sizeof(FT4);
        } while (0);
    }

    if (res < D_8014039E_geomScreen + 0x800) {
        s16 bx0;
        s16 bz0;
        s16 ox0;
        s16 oz0;
        s16 kb;
        s16 hh;
        s16 len;
        s16 ux;
        s16 uz;
        s16 wx;
        s16 wz;

        prev = hist[(D_801403E2_raceFrame - 4) & 7];
        wx = obj->x / 1024;
        bx0 = wx;
        wz = obj->z / 1024;
        bz0 = wz;
        hh = obj->unk16 >> 1;
        ox0 = (D_8013906C_sinTable[((-rel >> 2) + 0x100) & 0x3FF] * hh) >> 13;
        oz0 = (D_8013906C_sinTable[(-rel >> 2) & 0x3FF] * hh) >> 13;
        len = obj->unk2C;
        if (len != 0) {
            D_80140460_modelPrimWords += 0x24;
            if (D_80140460_modelPrimWords <= 0x800) {
                s32 dx0;
                s32 dz0;
                s16 l4;

                if (len > 0) {
                    len >>= 1;
                }

                if (len > 0x1770) {
                    len = 0x1770;
                }

                if (len < -0x1770) {
                    len = -0x1770;
                }

                kb = (ang >> 2) - obj->angleSmooth0;
                l4 = len - 0x400;
                len = abs(len) >> 7;
                dx0 = -(D_8013906C_sinTable[((-rel >> 2) + 0x100) & 0x3FF] * l4) >> 17;
                dz0 = -(D_8013906C_sinTable[(-rel >> 2) & 0x3FF] * l4) >> 17;
                ux = D_8013906C_sinTable[kb & 0x3FF] >> 5;
                uz = D_8013906C_sinTable[(kb + 0x100) & 0x3FF] >> 5;
                wx += ox0;
                wz += oz0;
                w.vx = wx;
                w.vz = wz;
                w.vy = Ski_GetTerrainHeight_80117324(wx, wz) >> 10;
                gte_ldv0(&w);
                gte_rtps();
                w.vx += dx0;
                w.vz += dz0;
                w.vy -= len;
                gte_stsxy(&((FT4 *)D_80140464_modelPrimCursor)->xy1);
                gte_stsz(&sz2[0]);
                gte_ldv0(&w);
                gte_rtps();
                ux += wx;
                uz += wz;
                w.vx = ux;
                w.vz = uz;
                gte_stsxy(&((FT4 *)D_80140464_modelPrimCursor)->xy0);
                w.vy = Ski_GetTerrainHeight_80117324(w.vx, w.vz) >> 10;
                cur[0] = w;
                gte_ldv0(&w);
                gte_rtps();
                w.vx += dx0;
                w.vz += dz0;
                w.vy -= len;
                gte_stsxy(&((FT4 *)D_80140464_modelPrimCursor)->xy3);
                gte_stsz(&sz2[1]);
                cur[1] = w;
                gte_ldv0(&w);
                gte_rtps();
                sz2[0] = (((sz2[0] + sz2[1]) >> 2) - D_8014039E_geomScreen / 2) >> 3;
                if (sz2[0] < 0) {
                    sz2[0] = 0;
                } else if (sz2[0] >= 0x400) {
                    sz2[0] = 0x3FF;
                }

                gte_stsxy(&((FT4 *)D_80140464_modelPrimCursor)->xy2);
                {
                    s32 t0 = -(D_801403E2_raceFrame * 4) & 0x3F;
                    s32 t1 = (t0 + 0x20) & 0x3F;
                    FT4 *p0 = (FT4 *)D_80140464_modelPrimCursor;
                    ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4) + sizeof(GT4)))->uv0 = p0->uv0 = t0 - 0x7800;
                    ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4) + sizeof(GT4)))->uv1 = p0->uv1 = t0 - 0x5100;
                    ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4) + sizeof(GT4)))->uv2 = p0->uv2 = t0 - 0x77E0;
                    ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4) + sizeof(GT4)))->uv3 = p0->uv3 = t0 - 0x50E0;
                    ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4)))->uv0 = t1 - 0x7800;
                    ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4)))->uv1 = t1 - 0x5100;
                    ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4)))->uv2 = t1 - 0x77E0;
                    ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4)))->uv3 = t1 - 0x50E0;
                    ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4) + sizeof(GT4)))->tpage = ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4)))->tpage = p0->tpage = 0x35;
                    ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4) + sizeof(GT4)))->clut = ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4)))->clut = p0->clut = 0x7826;
                    p0->code = 0x2F;
                }

                (D_80140464_modelPrimCursor)[3] = 9;
                AddPrim(D_801403A4_curOt + (0x41D - sz2[0]), D_80140464_modelPrimCursor);
                cur[0].pad = 1;
                D_80140464_modelPrimCursor += sizeof(FT4);

                if (prev[0].pad != 0) {
                    gte_ldv0(&prev[0]);
                    gte_rtps();
                    ((GT4 *)D_80140464_modelPrimCursor)->xy0 = ((FT4 *)(D_80140464_modelPrimCursor - sizeof(FT4)))->xy2;
                    ((GT4 *)D_80140464_modelPrimCursor)->xy1 = ((FT4 *)(D_80140464_modelPrimCursor - sizeof(FT4)))->xy3;
                    gte_stsxy(&((GT4 *)D_80140464_modelPrimCursor)->xy3);
                    gte_ldv0(&prev[1]);
                    gte_rtps();
                    ((GT4 *)D_80140464_modelPrimCursor)->rgb0 = ((GT4 *)D_80140464_modelPrimCursor)->rgb1 = 0x3E808080;
                    ((GT4 *)D_80140464_modelPrimCursor)->rgb2 = ((GT4 *)D_80140464_modelPrimCursor)->rgb3 = 0x200000;
                    gte_stsxy(&((GT4 *)D_80140464_modelPrimCursor)->xy2);
                    (D_80140464_modelPrimCursor)[3] = 0xC;
                    AddPrim(D_801403A4_curOt + (0x41D - sz2[0]), D_80140464_modelPrimCursor);
                    D_80140464_modelPrimCursor += sizeof(GT4);
                }
            }
        }

        len = obj->unk2E;
        if (len != 0) {
            D_80140460_modelPrimWords += 0x24;
            if (D_80140460_modelPrimWords <= 0x800) {
                s32 dx0;
                s32 dz0;
                s16 l4;

                if (len < 0) {
                    len >>= 1;
                }

                if (len > 0x1770) {
                    len = 0x1770;
                }

                if (len < -0x1770) {
                    len = -0x1770;
                }

                l4 = len + 0x400;
                len = abs(len) >> 7;
                dx0 = -(D_8013906C_sinTable[((-rel >> 2) + 0x100) & 0x3FF] * l4) >> 17;
                dz0 = -(D_8013906C_sinTable[(-rel >> 2) & 0x3FF] * l4) >> 17;
                kb = (ang >> 2) - obj->angleSmooth1;
                ux = D_8013906C_sinTable[kb & 0x3FF] >> 5;
                uz = D_8013906C_sinTable[(kb + 0x100) & 0x3FF] >> 5;
                wx = bx0 - ox0;
                wz = bz0 - oz0;
                w.vx = wx;
                w.vz = wz;
                w.vy = Ski_GetTerrainHeight_80117324(wx, wz) >> 10;
                gte_ldv0(&w);
                gte_rtps();
                w.vx += dx0;
                w.vz += dz0;
                w.vy -= len;
                gte_stsxy(&((FT4 *)D_80140464_modelPrimCursor)->xy1);
                gte_stsz(&sz2[0]);
                gte_ldv0(&w);
                gte_rtps();
                ux += wx;
                uz += wz;
                w.vx = ux;
                w.vz = uz;
                gte_stsxy(&((FT4 *)D_80140464_modelPrimCursor)->xy0);
                w.vy = Ski_GetTerrainHeight_80117324(w.vx, w.vz) >> 10;
                cur[2] = w;
                gte_ldv0(&w);
                gte_rtps();
                w.vx += dx0;
                w.vz += dz0;
                w.vy -= len;
                gte_stsxy(&((FT4 *)D_80140464_modelPrimCursor)->xy3);
                gte_stsz(&sz2[1]);
                cur[3] = w;
                gte_ldv0(&w);
                gte_rtps();
                sz2[0] = (((sz2[0] + sz2[1]) >> 2) - D_8014039E_geomScreen / 2) >> 3;
                if (sz2[0] < 0) {
                    sz2[0] = 0;
                } else if (sz2[0] >= 0x400) {
                    sz2[0] = 0x3FF;
                }

                gte_stsxy(&((FT4 *)D_80140464_modelPrimCursor)->xy2);
                {
                    s32 t0 = -(D_801403E2_raceFrame * 4) & 0x3F;
                    s32 t1 = (t0 + 0x20) & 0x3F;
                    FT4 *p0 = (FT4 *)D_80140464_modelPrimCursor;
                    ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4) + sizeof(GT4)))->uv0 = p0->uv0 = t0 - 0x7800;
                    ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4) + sizeof(GT4)))->uv1 = p0->uv1 = t0 - 0x5100;
                    ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4) + sizeof(GT4)))->uv2 = p0->uv2 = t0 - 0x77E0;
                    ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4) + sizeof(GT4)))->uv3 = p0->uv3 = t0 - 0x50E0;
                    ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4)))->uv0 = t1 - 0x7800;
                    ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4)))->uv1 = t1 - 0x5100;
                    ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4)))->uv2 = t1 - 0x77E0;
                    ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4)))->uv3 = t1 - 0x50E0;
                    ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4) + sizeof(GT4)))->tpage = ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4)))->tpage = p0->tpage = 0x35;
                    ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4) + sizeof(GT4)))->clut = ((GT4 *)(D_80140464_modelPrimCursor + sizeof(FT4)))->clut = p0->clut = 0x7826;
                    p0->code = 0x2F;
                }

                (D_80140464_modelPrimCursor)[3] = 9;
                AddPrim(D_801403A4_curOt + (0x41D - sz2[0]), D_80140464_modelPrimCursor);
                cur[2].pad = 1;
                D_80140464_modelPrimCursor += sizeof(FT4);

                if (prev[2].pad != 0) {
                    gte_ldv0(&prev[2]);
                    gte_rtps();
                    ((GT4 *)D_80140464_modelPrimCursor)->xy0 = ((FT4 *)(D_80140464_modelPrimCursor - sizeof(FT4)))->xy2;
                    ((GT4 *)D_80140464_modelPrimCursor)->xy1 = ((FT4 *)(D_80140464_modelPrimCursor - sizeof(FT4)))->xy3;
                    gte_stsxy(&((GT4 *)D_80140464_modelPrimCursor)->xy3);
                    gte_ldv0(&prev[3]);
                    gte_rtps();
                    ((GT4 *)D_80140464_modelPrimCursor)->rgb0 = ((GT4 *)D_80140464_modelPrimCursor)->rgb1 = 0x3E808080;
                    ((GT4 *)D_80140464_modelPrimCursor)->rgb2 = ((GT4 *)D_80140464_modelPrimCursor)->rgb3 = 0x200000;
                    gte_stsxy(&((GT4 *)D_80140464_modelPrimCursor)->xy2);
                    (D_80140464_modelPrimCursor)[3] = 0xC;
                    AddPrim(D_801403A4_curOt + (0x41D - sz2[0]), D_80140464_modelPrimCursor);
                    D_80140464_modelPrimCursor += sizeof(GT4);
                }
            }
        }
    }
}
