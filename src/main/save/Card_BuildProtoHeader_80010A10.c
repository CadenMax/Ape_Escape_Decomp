#include "ctx.h"
#include "card.h"

typedef struct {
    s32 unk0[4];
} Blk10;

extern CardFile D_800E1940_cardFile;
extern Blk10 D_800A39F0_cardProtoTitle;
extern CardClut D_800A6B90_cardIconClut;
extern CardIcon D_800A6BB0_cardIconFrames;

// Builds a 3-block card file header in D_800E1940_cardFile ('S','C', 0x11, 3, title D_800A39F0_cardProtoTitle = SJIS "KIDZ (tentative)", same icon data as Card_BuildHeader). No callers: a leftover from before the final title.
s32 Card_BuildProtoHeader_80010A10(void) {
    D_800E1940_cardFile.hdr.magic[0] = 0x53;
    D_800E1940_cardFile.hdr.magic[1] = 0x43;
    D_800E1940_cardFile.hdr.iconFlag = 0x11;
    *(Blk10 *)D_800E1940_cardFile.hdr.title = D_800A39F0_cardProtoTitle;
    D_800E1940_cardFile.hdr.blocks = 3;
    D_800E1940_cardFile.hdr.clut = D_800A6B90_cardIconClut;
    D_800E1940_cardFile.hdr.icon[0] = D_800A6BB0_cardIconFrames;
    return 0;
}
