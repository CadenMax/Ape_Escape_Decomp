#include "ctx.h"
#include "card.h"

typedef struct {
    s32 unk0[4];
} Blk10;

extern CardFile D_800E1940_cardFile;
extern Blk10 D_800A39F0_cardKidzTitle;
extern CardClut D_800A6B90_cardIconClut;
extern CardIcon D_800A6BB0_cardIconFrame1;

// Builds a 3-block card file header in D_800E1940_cardFile ('S','C', 0x11, 3, title D_800A39F0_cardKidzTitle = SJIS "ＫＩＤＺ（仮）", "KIDZ (provisional)", the project codename; same icon data as Card_BuildHeader). No callers. The title is the second save-title string in both the Feb 1999 prototype (after "さるげっちゅ（仮）") and retail (after "Ape Escape"), so this is not the prototype's header.
s32 Card_BuildKidzHeader_80010A10(void) {
    D_800E1940_cardFile.hdr.magic[0] = 0x53;
    D_800E1940_cardFile.hdr.magic[1] = 0x43;
    D_800E1940_cardFile.hdr.iconFlag = 0x11;
    *(Blk10 *)D_800E1940_cardFile.hdr.title = D_800A39F0_cardKidzTitle;
    D_800E1940_cardFile.hdr.blocks = 3;
    D_800E1940_cardFile.hdr.clut = D_800A6B90_cardIconClut;
    D_800E1940_cardFile.hdr.icon[0] = D_800A6BB0_cardIconFrame1;
    return 0;
}
