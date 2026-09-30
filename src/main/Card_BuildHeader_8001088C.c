#include "ctx.h"

typedef struct Block20 {
    s32 d[8];
} Block20;

typedef struct Block80 {
    s32 d[32];
} Block80;

typedef struct CardHeader {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4[16];
    u8 unk44[12];
    u16 unk50;
    u8 unk52;
    u8 unk53;
    u8 unk54;
    u8 unk55;
    u8 unk56;
    u8 unk57;
    s32 unk58;
    s32 unk5C;
    Block20 unk60;
    Block80 unk80;
} CardHeader;

extern CardHeader D_800E1940;
extern s32 D_800A39D8[6];
extern Block20 D_800A6B90;
extern Block80 D_800A6BB0;
extern Block80 D_800A6C30;
extern Block80 D_800E1A40;

s32 Card_BuildHeader_8001088C(void) {
    s32 i;
    u8 *p;

    i = 11;
    p = (u8 *)&D_800E1940 + i;

    D_800E1940.unk0 = 0x53;
    D_800E1940.unk1 = 0x43;
    D_800E1940.unk2 = 0x11;
    D_800E1940.unk3 = 1;
    memcpy(D_800E1940.unk4, D_800A39D8, 0x15);

    do {
        p[0x44] = 0;
        p--;
    } while (--i >= 0);

    D_800E1940.unk50 = 1;
    D_800E1940.unk52 = 0x43;
    D_800E1940.unk53 = 0x52;
    D_800E1940.unk54 = 0x44;
    D_800E1940.unk55 = 0x30;
    D_800E1940.unk56 = 0;
    D_800E1940.unk57 = 0;
    D_800E1940.unk58 = 0;
    D_800E1940.unk5C = 0;
    D_800E1940.unk60 = D_800A6B90;
    D_800E1940.unk80 = D_800A6BB0;
    D_800E1A40 = D_800A6C30;
    return 0;
}
