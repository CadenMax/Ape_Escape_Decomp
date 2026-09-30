#include "ctx.h"

typedef struct Cam {
    u8 pad0[0x20];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    u8 pad28[4];
    s16 unk2C;
    u8 pad2E[0x34];
    s16 unk62;
    s16 unk64;
    s16 unk66;
    s16 unk68;
    s16 unk6A;
    s16 unk6C;
    s16 unk6E;
} Cam;

extern s16 D_800BCF22_cpuThinkSlot;
extern s16 D_800BCEAA_raceFrame;
extern s16 D_8016F288_cpuThinkOrder[];
extern s16 D_80179D48_racerRivalOrder[];
extern s16 D_8014050A __attribute__((section(".data")));
extern s16 D_8013906C_sinTable[];
extern void func_8010CD7C(Cam *, s32);

void Ski_CpuSteer_8010EA44(Cam *c, s16 racer) {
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
                t = c->unk62 + 0x20;
                c->unk62 = s + t;
                t = c->unk64 - 0x20;
                c->unk64 = t - s;
            } else {
                t = c->unk6A + 0x40;
                c->unk6A = s + t;
                t = c->unk62 + 0x20;
                c->unk62 = t + (s >> 1);
                t = c->unk64 - 0x20;
                c->unk64 = t + (s >> 1);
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
    d = (c->unk62 - c->unk24) / 8;
    if (d >= 0) {
        if (d == 0) {
            c->unk24 = c->unk62;
        } else {
            t = c->unk24 + 8;
            c->unk24 = d + t;
            if (c->unk62 < c->unk24) {
                c->unk24 = c->unk62;
            }
        }
    } else {
        t = c->unk24 - 8;
        c->unk24 = d + t;
        if (c->unk24 < c->unk62) {
            c->unk24 = c->unk62;
        }
    }
    d = (c->unk64 - c->unk26) / 8;
    if (d >= 0) {
        if (d == 0) {
            c->unk26 = c->unk64;
        } else {
            t = c->unk26 + 8;
            c->unk26 = d + t;
            if (c->unk64 < c->unk26) {
                c->unk26 = c->unk64;
            }
        }
    } else {
        t = c->unk26 - 8;
        c->unk26 = d + t;
        if (c->unk26 < c->unk64) {
            c->unk26 = c->unk64;
        }
    }
    c->unk20 = c->unk66;
    c->unk22 = c->unk68;
}
