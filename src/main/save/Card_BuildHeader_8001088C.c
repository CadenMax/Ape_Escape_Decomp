#include "ctx.h"
#include "card.h"

extern CardFile D_800E1940_cardFile;
extern s32 D_800A39D8_cardTitle[6];
extern CardClut D_800A6B90_cardIconClut;
extern CardIcon D_800A6BB0_cardIconFrames;
extern CardIcon D_800A6C30_cardIconFrame2;
extern CardIcon D_800E1A40_cardFileIconFrame2;

s32 Card_BuildHeader_8001088C(void) {
    s32 i;
    u8 *p;

    i = 11;
    p = (u8 *)&D_800E1940_cardFile + i;

    D_800E1940_cardFile.hdr.magic[0] = 0x53;
    D_800E1940_cardFile.hdr.magic[1] = 0x43;
    D_800E1940_cardFile.hdr.iconFlag = 0x11;
    D_800E1940_cardFile.hdr.blocks = 1;
    memcpy(D_800E1940_cardFile.hdr.title, D_800A39D8_cardTitle, 0x15);

    do {
        p[0x44] = 0;
        p--;
    } while (--i >= 0);

    D_800E1940_cardFile.hdr.mcIconCount = 1;
    D_800E1940_cardFile.hdr.pocketId[0] = 0x43;
    D_800E1940_cardFile.hdr.pocketId[1] = 0x52;
    D_800E1940_cardFile.hdr.pocketId[2] = 0x44;
    D_800E1940_cardFile.hdr.pocketId[3] = 0x30;
    D_800E1940_cardFile.hdr.apIconCount[0] = 0;
    D_800E1940_cardFile.hdr.apIconCount[1] = 0;
    D_800E1940_cardFile.hdr.unk58 = 0;
    D_800E1940_cardFile.hdr.unk5C = 0;
    D_800E1940_cardFile.hdr.clut = D_800A6B90_cardIconClut;
    D_800E1940_cardFile.hdr.icon[0] = D_800A6BB0_cardIconFrames;
    D_800E1A40_cardFileIconFrame2 = D_800A6C30_cardIconFrame2;
    return 0;
}
