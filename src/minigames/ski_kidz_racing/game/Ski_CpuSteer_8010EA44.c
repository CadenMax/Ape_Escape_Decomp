#include "ctx.h"
#include "skiracer.h"

extern s16 D_8014045A_cpuThinkSlot;
extern s16 D_801403E2_raceFrame;
extern s16 D_8016F288_cpuThinkOrder[];
extern s16 D_80179D48_racerRivalOrder[];
extern s16 D_8014050A_countdown __attribute__((section(".data")));
extern s16 D_8013906C_sinTable[];
extern void Ski_CpuSetTargets_8010CD7C(SkiRacer *, s32);

void Ski_CpuSteer_8010EA44(SkiRacer *c, s16 racer) {
    s16 id;
    s16 v;
    s16 amp;
    s16 s;
    s16 h;
    s16 d;
    s16 t;
    s32 k;

    id = D_8016F288_cpuThinkOrder[D_8014045A_cpuThinkSlot];
    if (id == racer) {
        Ski_CpuSetTargets_8010CD7C(c, D_80179D48_racerRivalOrder[id]);
        v = D_8014050A_countdown;
        if (v >= 60) {
            amp = (v - 60) >> 1;
            k = id * 3;
            if (amp >= 32) {
                amp = 32;
            }
            s = (D_8013906C_sinTable[((s16)(k << 8) + D_801403E2_raceFrame * 12 + amp * 32) & 0x3FF] * amp) / 256;
            if (racer & 1) {
                t = c->unk6A + 0x60;
                c->unk6A = s + t;
                t = c->angleTarget0 + 0x20;
                c->angleTarget0 = s + t;
                t = c->angleTarget1 - 0x20;
                c->angleTarget1 = t - s;
            } else {
                t = c->unk6A + 0x40;
                c->unk6A = s + t;
                t = c->angleTarget0 + 0x20;
                c->angleTarget0 = t + (s >> 1);
                t = c->angleTarget1 - 0x20;
                c->angleTarget1 = t + (s >> 1);
            }
        }
    }
    c->wobblePhase = (c->wobblePhase + c->wobbleStep) & 0xFFF;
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
    d = (c->angleTarget0 - c->angle0) / 8;
    if (d >= 0) {
        if (d == 0) {
            c->angle0 = c->angleTarget0;
        } else {
            t = c->angle0 + 8;
            c->angle0 = d + t;
            if (c->angleTarget0 < c->angle0) {
                c->angle0 = c->angleTarget0;
            }
        }
    } else {
        t = c->angle0 - 8;
        c->angle0 = d + t;
        if (c->angle0 < c->angleTarget0) {
            c->angle0 = c->angleTarget0;
        }
    }
    d = (c->angleTarget1 - c->angle1) / 8;
    if (d >= 0) {
        if (d == 0) {
            c->angle1 = c->angleTarget1;
        } else {
            t = c->angle1 + 8;
            c->angle1 = d + t;
            if (c->angleTarget1 < c->angle1) {
                c->angle1 = c->angleTarget1;
            }
        }
    } else {
        t = c->angle1 - 8;
        c->angle1 = d + t;
        if (c->angle1 < c->angleTarget1) {
            c->angle1 = c->angleTarget1;
        }
    }
    c->push0 = c->cpuPush0;
    c->push1 = c->cpuPush1;
}
