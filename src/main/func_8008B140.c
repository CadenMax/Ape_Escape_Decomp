#include "ctx.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVec;

typedef struct {
    s32 *unk0;
    u8 pad4[0x18];
    s32 unk1C;
} Node;

typedef struct {
    u8 pad0[0xE];
    s16 unkE;
    u16 unk10;
    u8 pad12[0x2A - 0x12];
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    u8 pad30[6];
    s16 unk36;
} Thing;

extern Node *D_800B4E24;
extern void func_8002FCE0(SVec *, s32);

s32 func_8008B140(Thing *a) {
    SVec v;
    Node *n;

    n = D_800B4E24;
    if ((*n[a->unkE].unk0 & 0xF) != 3) {
        return -1;
    }
    if ((a->unk10 & 0xF000) == 0x3000) {
        if (a->unk2C != 0) {
            v.vy = (a->unk36 << 12) / a->unk2C;
            if (a->unk2C > 0) {
                v.vy = -v.vy;
            }
            v.vx = 0;
            v.vz = 0;
        } else if (a->unk2A != 0) {
            v.vx = (a->unk36 << 12) / a->unk2A;
            if (a->unk2A > 0) {
                v.vx = -v.vx;
            }
            v.vy = 0;
            v.vz = 0;
        } else if (a->unk2E != 0) {
            v.vz = (a->unk36 << 12) / a->unk2E;
            if (a->unk2E < 0) {
                v.vz = -v.vz;
            }
            v.vx = 0;
            v.vy = 0;
        } else {
            return 0;
        }
        func_8002FCE0(&v, n[a->unkE].unk1C);
        return 1;
    }
    return 0;
}
