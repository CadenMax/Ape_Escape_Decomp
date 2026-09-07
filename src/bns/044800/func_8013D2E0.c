#include "ctx.h"

typedef struct Entity {
    char pad0[0x80];
    s8 unk80;
    char pad81[0x13];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    char pad9A[0xE];
    s16 unkA8;
} Entity;

extern u16 D_800AE9D0;
extern s16 func_80055DE0(Entity *, s16, s32);
extern void func_80055480(Entity *);

void func_8013D2E0(Entity *arg0) {
    u16 temp;
    u16 vx;
    s32 vz;
    s32 nx;
    s32 nz;

    if (func_80055DE0(arg0, arg0->unkA8, 0x400) != 0) {
        arg0->unk80 = 2;
    }
    temp = (D_800AE9D0 * 5) + 1;
    D_800AE9D0 = temp;
    if (((temp >> 8) & 0x1F) == 0) {
        nx = arg0->unk94;
        nz = arg0->unk98;
        arg0->unk94 = -nx;
        arg0->unk98 = -nz;
    }
    temp = (D_800AE9D0 * 5) + 1;
    D_800AE9D0 = temp;
    if (((temp >> 8) & 0x1F) == 0) {
        arg0->unk98 = 0;
        arg0->unk96 = 0;
        arg0->unk94 = 0;
    }
    temp = (D_800AE9D0 * 5) + 1;
    D_800AE9D0 = temp;
    if (((temp >> 8) & 0x1F) == 0) {
        if (arg0->unkA8 == 0x14) {
            arg0->unkA8 = 0x23;
            arg0->unk94 = (u16)arg0->unk94 << 1;
            arg0->unk98 = (u16)arg0->unk98 << 1;
        } else {
            vx = arg0->unk94;
            vz = arg0->unk98;
            arg0->unkA8 = 0x14;
            if (((s16)vx * (s16)vx) + (vz * vz) >= 0x1A) {
                arg0->unk94 = (s16)vx >> 1;
                arg0->unk98 = (s16)(u16)arg0->unk98 >> 1;
            }
        }
    }
    func_80055480(arg0);
}
