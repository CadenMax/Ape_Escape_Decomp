// Small data the game's code reaches through lui/%lo instead of $gp: every file that uses these objects sees them
// without a size, so the original defined them in a file that does not use them. This file holds only their
// definitions (a data-only unit, docs/build.md).

#include "ctx.h"
#include "ski.h"

// Data other files use too (declared in their headers or their own files), defined in the file that owns it.
u8 D_80139914_fastestLapStr[] = { 19, 70, 65, 83 };
u8 D_80140258_noTimeStr[] = { 45, 45, 45, 46, 45, 45, 45, 0 };
u8 D_80140260_strLapTimeRowFmt[] = "%c%s";
u8 D_80140268_strSpeedFmt[] = "%3d[\\]";
u8 D_80140270_strLapCountFmt[] = "%d/%d";
u8 D_801402A4_pauseStr[] = { 80, 65, 85, 83, 69, 0, 0, 0 };
u8 D_801402AC_player1Str[] = "Player1";
u8 D_801402B4_player2Str[] = "Player2";
u8 D_801402BC_vsStr[] = { 86, 83, 0, 0 };
u8 D_80140324_banner3[] = { 31, 3, 0, 0 };
u8 D_80140328_banner2[] = { 31, 2, 0, 0 };
u8 D_8014032C_banner1[] = { 31, 1, 0, 0 };
u8 D_80140330_bannerGo[] = { 31, 0, 0, 0, 0, 0, 0, 0 };
s16 D_801404D0_courseRanks[3] = { 0 };
s16 D_801404D8_fastestLapHolders[3] = { 0 };
s16 D_801404FC_recordTimeHolders[3] = { 0 };
