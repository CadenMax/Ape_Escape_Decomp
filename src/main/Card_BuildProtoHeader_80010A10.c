#include "ctx.h"

typedef struct {
    s32 unk0[4];
} Blk10;

typedef struct {
    s32 unk0[8];
} Blk20;

typedef struct {
    s32 unk0[32];
} Blk80;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    Blk10 unk4;
    u8 unk14[0x4C];
    Blk20 unk60;
    Blk80 unk80;
} StructE1940;

extern StructE1940 D_800E1940_cardFile;
extern Blk10 D_800A39F0_cardProtoTitle;
extern Blk20 D_800A6B90_cardIconClut;
extern Blk80 D_800A6BB0_cardIconFrames;

// Builds a 3-block card file header in D_800E1940_cardFile ('S','C', 0x11, 3, title D_800A39F0_cardProtoTitle = SJIS "KIDZ (tentative)", same icon data as Card_BuildHeader). No callers: a leftover from before the final title.
s32 Card_BuildProtoHeader_80010A10(void) {
    D_800E1940_cardFile.unk0 = 0x53;
    D_800E1940_cardFile.unk1 = 0x43;
    D_800E1940_cardFile.unk2 = 0x11;
    D_800E1940_cardFile.unk4 = D_800A39F0_cardProtoTitle;
    D_800E1940_cardFile.unk3 = 3;
    D_800E1940_cardFile.unk60 = D_800A6B90_cardIconClut;
    D_800E1940_cardFile.unk80 = D_800A6BB0_cardIconFrames;
    return 0;
}
