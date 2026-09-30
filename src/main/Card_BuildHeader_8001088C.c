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

extern CardHeader D_800E1940_cardFile;
extern s32 D_800A39D8_cardTitle[6];
extern Block20 D_800A6B90_cardIconClut;
extern Block80 D_800A6BB0_cardIconFrames;
extern Block80 D_800A6C30_cardIconFrame2;
extern Block80 D_800E1A40_cardFileIconFrame2;

s32 Card_BuildHeader_8001088C(void) {
    s32 i;
    u8 *p;

    i = 11;
    p = (u8 *)&D_800E1940_cardFile + i;

    D_800E1940_cardFile.unk0 = 0x53;
    D_800E1940_cardFile.unk1 = 0x43;
    D_800E1940_cardFile.unk2 = 0x11;
    D_800E1940_cardFile.unk3 = 1;
    memcpy(D_800E1940_cardFile.unk4, D_800A39D8_cardTitle, 0x15);

    do {
        p[0x44] = 0;
        p--;
    } while (--i >= 0);

    D_800E1940_cardFile.unk50 = 1;
    D_800E1940_cardFile.unk52 = 0x43;
    D_800E1940_cardFile.unk53 = 0x52;
    D_800E1940_cardFile.unk54 = 0x44;
    D_800E1940_cardFile.unk55 = 0x30;
    D_800E1940_cardFile.unk56 = 0;
    D_800E1940_cardFile.unk57 = 0;
    D_800E1940_cardFile.unk58 = 0;
    D_800E1940_cardFile.unk5C = 0;
    D_800E1940_cardFile.unk60 = D_800A6B90_cardIconClut;
    D_800E1940_cardFile.unk80 = D_800A6BB0_cardIconFrames;
    D_800E1A40_cardFileIconFrame2 = D_800A6C30_cardIconFrame2;
    return 0;
}
