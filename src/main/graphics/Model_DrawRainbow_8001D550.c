#include "ctx.h"
#include "tag24.h"

// CPU-side average of the vertex sz words (the `add`s can only come from asm)

typedef struct {
    u32 sxy;
    s16 sz;
    s16 pad;
} Vert;

typedef struct {
    u8 b0, len, b2, code;
    u32 w1;
    u32 w2;
} Pkt;

typedef struct {
    u8 pad[8];
    Pkt *p;
} Obj;

typedef struct {
    CVECTOR cols[0xF0];
    u16 fogScale;                       // depth-cue scale: copied from D_800EC060_roomGrid.fogScale; the emitters compute ((otz - fogStart) * fogScale) >> 12
    u16 fogStart;                       // depth-cue start: copied from D_800EC060_roomGrid.fogStart; the emitters subtract it from otz (and fogStart * 4 from each SZ)
    u8 pad3C4[4];
    u8 ci[4];
    DVECTOR sxy[4];
    s32 otz;
    s32 opz;
    s32 opz2;
    u8 w0[4];
    u16 idx[4];
    u8 emitFlags;                       // emitter flags byte; Model_EmitFT4 / Model_EmitGT4 test bits 1 / 2 / 4
} Scratch;

extern u8 *D_800EC414_gamePrim;
extern u32 D_800EA120_vertWork[];

typedef union { Scratch *p; u32 i; } SP;

#define s (sp.p)
void Model_DrawRainbow_8001D550(u32 *ot, Vert *v, Obj *obj) {
    SP sp = { (Scratch *)0x1F800000 };
    u8 *prim;
    Pkt *p;
    u32 w0, w1;
    u32 a, b, c;
    s32 x0, x1, x2, x3;
    s32 mn, mx;
    s16 y2; s16 x2t;
    s32 z, za, t;
    u32 o;
    u32 u1;

    prim = D_800EC414_gamePrim;
    p = obj->p;
    for (;;) {
        switch ((p->code & 0xFC) - 0x20) {
        case 0:
        case 4:
        case 16:
        case 20:
            c = p->w1;
            w0 = p->w2;
            a = c & 0xFFFF;
            w1 = c >> 16;
            *(u32 *)&s->idx[0] = c;
            a = v[a].sxy;
            w1 = v[w1].sxy;
            c = w0 & 0xFFFF;
            *(u32 *)&s->idx[2] = w0;
            c = v[c].sxy;
            gte_ldsxy012(a, w1, c);
            *(u32 *)&s->sxy[0] = a;
            *(u32 *)&s->sxy[1] = w1;
            *(u32 *)&s->sxy[2] = c;
            gte_nclip_b();
            z = s->sxy[0].vx;
            mx = s->sxy[1].vx;
            x2t = s->sxy[2].vx;
            x3 = x2t;
            if (mx < z) {
                x0 = x3;
                if (x0 < z) x0 = z;
                if (mx < x3) x3 = mx;
            } else {
                x0 = x3;
                if (x0 < mx) x0 = mx;
                if (z < x3) x3 = z;
            }
            if (x0 < 0 || x3 > 0x180) { p = (Pkt *)((u8 *)p + (p->len << 2)); continue; }
            z = s->sxy[0].vy;
            mx = s->sxy[1].vy;
            y2 = s->sxy[2].vy;
            x3 = y2;
            if (mx < z) {
                x0 = x3;
                if (x0 < z) x0 = z;
                if (mx < x3) x3 = mx;
            } else {
                x0 = x3;
                if (x0 < mx) x0 = mx;
                if (z < x3) x3 = z;
            }
            if (x0 < 0 || x3 > 0x100) { p = (Pkt *)((u8 *)p + (p->len << 2)); continue; }
            gte_stopz(&s->opz);
            t = x0; // dead: keeps x0 canonical over x3 in cse
            // volatile: forces a fresh lhu of idx with a separate sign extension; needed for the byte match
            if (s->opz < 0 || v[(s16)*(volatile u16 *)&s->idx[0]].sz < 0x1B) { p = (Pkt *)((u8 *)p + (p->len << 2)); continue; }
            {
                Vert *q0, *q1, *q2;
                q0 = (Vert *)(s->idx[0] << 3);
                q1 = (Vert *)(s->idx[1] << 3);
                q2 = (Vert *)(s->idx[2] << 3);
                q0 = (Vert *)((u32)q0 + (u32)v);
                q1 = (Vert *)((u32)q1 + (u32)v);
                q2 = (Vert *)((u32)q2 + (u32)v);
                avsz3_cpu(q0, q1, q2, s->otz);
            }
            za = s->otz;
            if (za >= 0) {
                if (za < 0xFC0) {
                    t = za;
                } else {
                    t = 0xFBF;
                }
            } else {
                t = 0;
            }
            s->otz = t;
            o = (u32)ot + (t << 2);
            z = getaddr24(o);
            setaddr24m(o, (u32)prim << 8);
            setaddr24m(prim, z);
            gte_stsxy_mm(12, prim + 0x8);
            gte_stsxy_mm(13, prim + 0x10);
            gte_stsxy_mm(14, prim + 0x18);
            // volatile: forces a fresh lhu of idx with a separate sign extension; needed for the byte match
            *(u32 *)(prim + 0x4) = D_800EA120_vertWork[(s16)*(volatile u16 *)&s->idx[0]];
            *(u32 *)(prim + 0xC) = D_800EA120_vertWork[(s16)*(volatile u16 *)&s->idx[1]];
            t = D_800EA120_vertWork[(s16)*(volatile u16 *)&s->idx[2]];
            prim[3] = 6;
            prim[7] = 0x30;
            *(u32 *)(prim + 0x14) = t;
            prim += 0x1C;
            t = x0; // dead, as above
            p = (Pkt *)((u8 *)p + (p->len << 2));
            continue;
        case 8:
        case 12:
        case 24:
        case 28:
            w0 = p->w1;
            w1 = p->w2;
            a = w0 & 0xFFFF;
            b = w0 >> 16;
            *(u32 *)&s->idx[0] = w0;
            w0 = w1 & 0xFFFF;
            a = v[a].sxy;
            b = v[b].sxy;
            gte_ldsxy01r(a, b);
            *(u32 *)&s->idx[2] = w1;
            w1 = w1 >> 16;
            w0 = v[w0].sxy;
            w1 = v[w1].sxy;
            *(u32 *)&s->sxy[0] = a;
            *(u32 *)&s->sxy[1] = b;
            gte_ldsxy2r(w0);
            *(u32 *)&s->sxy[2] = w0;
            *(u32 *)&s->sxy[3] = w1;
            gte_nclip_b();
            x0 = s->sxy[0].vx;
            //  high half of the (never stored) unaligned word at sxy[0].vy: lh with no HI temp,
            //            so the then-branch reload of sxy[1].vx survives cse
        x1 = *(s32 *)&s->sxy[0].vy >> 16;
            if (x1 < x0) {
                x1 = x0;
                x0 = s->sxy[1].vx;
            }
            x2 = s->sxy[2].vx;
            x3 = *(s32 *)&s->sxy[2].vy >> 16;
            if (x3 < x2) {
                x3 = x2;
                x2 = s->sxy[3].vx;
            }
            mx = x3;
            if (mx < x1) mx = x1;
            mn = x2;
            if (x0 < mn) mn = x0;
            if (mx < 0 || mn > 0x180) { p = (Pkt *)((u8 *)p + (p->len << 2)); continue; }
            gte_stopz_m(&s->opz);
            gte_ldsxy0_m(&s->sxy[3]);
            gte_nclip();
            x0 = s->sxy[0].vy;
            x1 = (s32)(*(u32 *)&s->sxy[1].vy << 16) >> 16;
            if (x1 < x0) {
                x1 = x0;
                x0 = s->sxy[1].vy;
            }
            x2 = s->sxy[2].vy;
            x3 = (s32)(*(u32 *)&s->sxy[3].vy << 16) >> 16;
            if (x3 < x2) {
                x3 = x2;
                x2 = s->sxy[3].vy;
            }
            mx = x3;
            if (mx < x1) mx = x1;
            mn = x2;
            if (x0 < mn) mn = x0;
            if (mx < 0 || mn > 0x100) { p = (Pkt *)((u8 *)p + (p->len << 2)); continue; }
            // volatile: forces a fresh lhu of idx with a separate sign extension; needed for the byte match
            if (v[(s16)*(volatile u16 *)&s->idx[0]].sz < 0x1B) { p = (Pkt *)((u8 *)p + (p->len << 2)); continue; }
            gte_stopz(&s->opz2);
            if (s->opz < 0 && s->opz2 > 0) { p = (Pkt *)((u8 *)p + (p->len << 2)); continue; }
            {
                Vert *q0, *q1, *q2, *q3;
                q0 = (Vert *)(s->idx[0] << 3);
                q1 = (Vert *)(s->idx[1] << 3);
                q0 = (Vert *)((u32)q0 + (u32)v);
                q1 = (Vert *)((u32)q1 + (u32)v);
                avsz2_cpu(q0, q1);
                q2 = (Vert *)(s->idx[2] << 3);
                q3 = (Vert *)(s->idx[3] << 3);
                q2 = (Vert *)((u32)q2 + (u32)v);
                q3 = (Vert *)((u32)q3 + (u32)v);
                avsz4_cpu(q0, q1, q2, q3, s->otz);
            }
            z = s->otz;
            if (z >= 0) {
                if (z < 0xFC0) {
                    t = z;
                } else {
                    t = 0xFBF;
                }
            } else {
                t = 0;
            }
            s->otz = t;
            u1 = (u32)ot + (t << 2);
            w1 = getaddr24(u1);
            setaddr24m(u1, (u32)prim << 8);
            setaddr24m(prim, w1);
            *(u32 *)(prim + 0x8) = *(u32 *)&s->sxy[0];
            gte_stsxy_mm(12, prim + 0x20);
            gte_stsxy_mm(13, prim + 0x10);
            gte_stsxy_mm(14, prim + 0x18);
            // volatile: forces a fresh lhu of idx with a separate sign extension; needed for the byte match
            *(u32 *)(prim + 0x4) = D_800EA120_vertWork[(s16)*(volatile u16 *)&s->idx[0]];
            *(u32 *)(prim + 0xC) = D_800EA120_vertWork[(s16)*(volatile u16 *)&s->idx[1]];
            *(u32 *)(prim + 0x14) = D_800EA120_vertWork[(s16)*(volatile u16 *)&s->idx[2]];
            t = D_800EA120_vertWork[(s16)*(volatile u16 *)&s->idx[3]];
            prim[3] = 8;
            *(u32 *)(prim + 0x1C) = t;
            prim[7] = 0x38;
            prim += 0x24;
            p = (Pkt *)((u8 *)p + (p->len << 2));
            continue;
        default:
            D_800EC414_gamePrim = prim;
            return;
        }
    }
}
