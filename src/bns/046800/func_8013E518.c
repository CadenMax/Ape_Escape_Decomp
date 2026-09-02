#include "ctx.h"

typedef struct Entity {
    u8 pad0[0x80];
    s8 unk80;
    u8 pad81[0x13];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    u8 pad9A[0xE];
    s16 unkA8;
} Entity;

extern u16 D_800AE9D0;
extern s16 func_80055DE0(Entity *, s16, s32);
extern void func_80055480(Entity *);

void func_8013E518(Entity *arg0) {
    s32 nx;
    s32 nz;
    s16 vx;

    if (func_80055DE0(arg0, arg0->unkA8, 0x400) != 0) {
        arg0->unk80 = 2;
    }
    D_800AE9D0 = D_800AE9D0 * 5 + 1;
    if (((D_800AE9D0 >> 8) & 0x1F) == 0) {
        nx = arg0->unk94;
        nz = arg0->unk98;
        arg0->unk94 = -nx;
        arg0->unk98 = -nz;
    }
    D_800AE9D0 = D_800AE9D0 * 5 + 1;
    if (((D_800AE9D0 >> 8) & 0x1F) == 0) {
        arg0->unk98 = 0;
        arg0->unk96 = 0;
        arg0->unk94 = 0;
    }
    D_800AE9D0 = D_800AE9D0 * 5 + 1;
    if (((D_800AE9D0 >> 8) & 0x1F) == 0) {
        if (arg0->unkA8 == 0x14) {
            arg0->unkA8 = 0x23;
            arg0->unk94 = (u16)arg0->unk94 * 2;
            arg0->unk98 = (u16)arg0->unk98 * 2;
        } else {
            vx = arg0->unk94;
            arg0->unkA8 = 0x14;
            if ((vx * vx) + (arg0->unk98 * arg0->unk98) >= 0x1A) {
                arg0->unk94 = vx >> 1;
                arg0->unk98 = arg0->unk98 >> 1;
            }
        }
    }
    func_80055480(arg0);
}
