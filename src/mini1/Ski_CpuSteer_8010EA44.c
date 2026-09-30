#include "ctx.h"
#include "skiracer.h"

extern s16 D_800BCF22_cpuThinkSlot;
extern s16 D_800BCEAA_raceFrame;
extern s16 D_8016F288_cpuThinkOrder[];
extern s16 D_80179D48_racerRivalOrder[];
extern s16 D_8014050A __attribute__((section(".data")));
extern s16 D_8013906C_sinTable[];
extern void func_8010CD7C(SkiRacer *, s32);

void Ski_CpuSteer_8010EA44(SkiRacer *c, s16 racer) {
    s16 id;
    s16 v;
    s16 amp;
    s16 s;
    s16 h;
    s16 d;
    s16 t;
    s32 k;

    id = D_8016F288_cpuThinkOrder[D_800BCF22_cpuThinkSlot];
    if (id == racer) {
        func_8010CD7C(c, D_80179D48_racerRivalOrder[id]);
        v = D_8014050A;
        if (v >= 60) {
            amp = (v - 60) >> 1;
            k = id * 3;
            if (amp >= 32) {
                amp = 32;
            }
            s = (D_8013906C_sinTable[((s16)(k << 8) + D_800BCEAA_raceFrame * 12 + amp * 32) & 0x3FF] * amp) / 256;
            if (racer & 1) {
                t = c->unk6A + 0x60;
                c->unk6A = s + t;
                t = c->skiAngleTarget0 + 0x20;
                c->skiAngleTarget0 = s + t;
                t = c->skiAngleTarget1 - 0x20;
                c->skiAngleTarget1 = t - s;
            } else {
                t = c->unk6A + 0x40;
                c->unk6A = s + t;
                t = c->skiAngleTarget0 + 0x20;
                c->skiAngleTarget0 = t + (s >> 1);
                t = c->skiAngleTarget1 - 0x20;
                c->skiAngleTarget1 = t + (s >> 1);
            }
        }
    }
    c->unk6C = (c->unk6C + c->unk6E) & 0xFFF;
    if (c->unk2C > c->unk6A) {
        t = c->unk2C - 8;
        c->unk2C = t + (c->unk6A - c->unk2C) / 8;
        if (c->unk2C < c->unk6A) {
            c->unk2C = c->unk6A;
        }
    } else {
        t = c->unk2C + 8;
        c->unk2C = t + (c->unk6A - c->unk2C) / 8;
        if (c->unk2C > c->unk6A) {
            c->unk2C = c->unk6A;
        }
    }
    d = (c->skiAngleTarget0 - c->skiAngle0) / 8;
    if (d >= 0) {
        if (d == 0) {
            c->skiAngle0 = c->skiAngleTarget0;
        } else {
            t = c->skiAngle0 + 8;
            c->skiAngle0 = d + t;
            if (c->skiAngleTarget0 < c->skiAngle0) {
                c->skiAngle0 = c->skiAngleTarget0;
            }
        }
    } else {
        t = c->skiAngle0 - 8;
        c->skiAngle0 = d + t;
        if (c->skiAngle0 < c->skiAngleTarget0) {
            c->skiAngle0 = c->skiAngleTarget0;
        }
    }
    d = (c->skiAngleTarget1 - c->skiAngle1) / 8;
    if (d >= 0) {
        if (d == 0) {
            c->skiAngle1 = c->skiAngleTarget1;
        } else {
            t = c->skiAngle1 + 8;
            c->skiAngle1 = d + t;
            if (c->skiAngleTarget1 < c->skiAngle1) {
                c->skiAngle1 = c->skiAngleTarget1;
            }
        }
    } else {
        t = c->skiAngle1 - 8;
        c->skiAngle1 = d + t;
        if (c->skiAngle1 < c->skiAngleTarget1) {
            c->skiAngle1 = c->skiAngleTarget1;
        }
    }
    c->unk20 = c->unk66;
    c->unk22 = c->unk68;
}
