#include "ctx.h"

typedef struct Entity {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x60 - 0x30];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char pad66[0x80 - 0x66];
    u8 unk80;
    char pad81[0xA8 - 0x81];
    s16 unkA8;
    char padAA[0xAE - 0xAA];
    s16 unkAE;
    s16 unkB0;
    s16 unkB2;
} Entity;

extern s32 func_80055390(Entity *, s32);
extern s32 func_80056C78(Entity *, s32, s32, s32);

void func_8013E6E4(Entity *e) {
    SVECTOR sp10;
    s16 v;
    s16 a;

    a = e->unkAE;
    if (a != 0) {
        if (a >= 11) {
            v = e->unkA8 * 2;
        } else {
            v = (e->unkA8 * a / 10) * 2;
        }
        if (e->unkB2 > 0) {
            sp10.vx = (e->unk64 * v) >> 12;
            sp10.vz = (-(e->unk60 * v)) >> 12;
        } else {
            sp10.vx = (-(e->unk64 * v)) >> 12;
            sp10.vz = (e->unk60 * v) >> 12;
        }
        if (func_80055390(e, 0) == 0) {
            e->unk24 += sp10.vx;
            e->unk2C += sp10.vz;
            e->unk28 = (s16) func_80056C78(e, 0, 0, 0);
        }
    } else {
        e->unk80 = 1;
    }
}
