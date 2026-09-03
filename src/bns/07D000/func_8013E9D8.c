#include "ctx.h"

typedef struct Entity {
    /* 0x00 */ u8 pad00[0x24];
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u16 unk26;
    /* 0x28 */ u16 unk28;
    /* 0x2A */ u16 unk2A;
    /* 0x2C */ u16 unk2C;
    /* 0x2E */ u8 pad2E[0x60 - 0x2E];
    /* 0x60 */ s16 unk60;
    /* 0x62 */ s16 unk62;
    /* 0x64 */ s16 unk64;
    /* 0x66 */ u8 pad66[0x96 - 0x66];
    /* 0x96 */ u16 unk96;
} Entity;

extern s32 D_800EC410;
extern void func_8013E97C(SVECTOR *arg0);

void func_8013E9D8(Entity *arg0) {
    SVECTOR sp10;
    s16 a;
    s16 b;
    s32 x;
    s32 z;
    s32 dx;
    s32 dz;

    if (!(D_800EC410 & 1)) {
        a = arg0->unk60;
        b = arg0->unk64;
        x = arg0->unk24 - ((a * 0x23) >> 9);
        z = arg0->unk2C - ((b * 0x23) >> 9);
        dx = (b * 0x41) >> 11;
        dz = ((-a) * 0x41) >> 11;
        sp10.vx = x + dx;
        sp10.vy = (arg0->unk28 + arg0->unk96) - 0x12C;
        sp10.vz = z + dz;
        func_8013E97C(&sp10);
        sp10.vx = x - dx;
        sp10.vy = (arg0->unk28 + arg0->unk96) - 0x12C;
        sp10.vz = z - dz;
        func_8013E97C(&sp10);
    }
}
